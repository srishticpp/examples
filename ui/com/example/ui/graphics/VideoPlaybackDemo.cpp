// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: showing video, frame by frame, in a window.
//
// VideoView (see VideoViewDemo) is the control for this. Here is what it does
// by hand, for an application that wants the frames itself: a video is pixels
// that change, and the framework has both halves. com::srishticpp::video decodes a clip
// into VideoFrames; VideoFrame::toImage() hands over the pixels; an ImageView
// shows them. What an application supplies is the part in between -- a thread
// that decodes ahead of the picture, and the pacing that decides when each
// frame is shown.
//
// The clip is written here at startup so the example needs no assets. Pass a
// path to play a file instead: the video module reads its own SRV container
// and uncompressed RGB24 AVI today, so an MP4 will be refused rather than
// silently shown as nothing.
#include "com/example/ui/graphics/Player.hpp"
#include "com/example/ui/graphics/Playback.hpp"
#include "com/srishticpp/concurrent/ReentrantLock.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/video/FrameRate.hpp"
#include "com/srishticpp/video/TimeBase.hpp"
#include "com/srishticpp/video/VideoCodec.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"
#include "com/srishticpp/video/VideoFrame.hpp"
#include "com/srishticpp/video/VideoPixelFormat.hpp"
#include "com/srishticpp/video/VideoIO.hpp"
#include "com/srishticpp/video/VideoReader.hpp"
#include "com/srishticpp/video/VideoSource.hpp"
#include "com/srishticpp/video/VideoTime.hpp"
#include "com/srishticpp/video/VideoTrack.hpp"
#include "com/srishticpp/video/VideoWriterBuilder.hpp"

using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::video;

namespace com::example::ui::graphics {

/** @brief Plays a video by reading its frames on a thread of its own and showing each in an ImageView. */
class VideoPlaybackDemo {
public:
   static void main(const Array<String>& args) {
      const sbool  supplied = args.length() > 0_si;
      const String path     = supplied ? args[0_si] : writeClip();
      // The clip written here has a length this example knows; a file's length
      // is whatever its container says, and SRV says nothing, so the scrub bar
      // is offered only where there is something to scrub against.
      const slong known = supplied ? 0_sl : CLIP_FRAMES * 1000_sl / CLIP_FPS;

      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Video"_s);

      shell->setSubtitle("Frames decoded off the window's thread, shown on it"_s);

      Player   screen;
      Playback state;

      screen.setPicture(SafePointer<ImageView>::create());
      screen.setPosition(note("0:00.0"_s));
      screen.setScrub(SafePointer<Slider>::create(0.0_sd, 1000.0_sd, 0.0_sd));
      screen.setPlay(SafePointer<Button>::create("Pause"_s));
      screen.setLoop(SafePointer<Switch>::create("Loop"_s));
      screen.setNotice(SafePointer<Banner>::create(String::EMPTY,
                                                   MessageType::INFORMATION));
      screen.getLoop()->setSelected(true);
      screen.getPicture()->setScaleMode(ImageView::ScaleMode::FIT);
      screen.getPicture()->setLayoutParameters(
         screen.getPicture()->layoutParameters().withGrow(1.0_sd));
      screen.getNotice()->setVisible(false);

      SafePointer<Column> body = SafePointer<Column>::create(10.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(SafePointer<Component>(screen.getNotice()));
      body->addChild(SafePointer<Component>(note(
                                               "The clip is written at startup and read back frame by frame. "
                                               "Pass a path to play a file: SRV or uncompressed RGB24 AVI."_s)));
      body->addChild(SafePointer<Component>(screen.getPicture()));
      body->addChild(controls(screen, state));
      shell->setContent(SafePointer<Component>(body));
      shell->setStatusText("Decoding runs on a worker; every frame is handed to "
                           "the window's thread to be shown"_s);
      shell->setCentredBounds(820.0_sd, 640.0_sd);
      screen.setDurationMillis(known);
      screen.getScrub()->setEnabled(known > 0_sl);
      shell->open();
      start(shell, screen, state, path);
   }

private:
   /** @brief Play, scrub, and loop. */
   static SafePointer<Component> controls(Player screen,
                                          Playback state) {
      SafePointer<Row> row = SafePointer<Row>::create(10.0_sd);

      auto onPlay = Function<void(SafePointer<Event>)>([screen, state](SafePointer<Event>) mutable {
            auto guard = state.lock();

            state.setPlaying(!state.isPlaying());
            screen.getPlay()->setText(String(state.isPlaying() ? "Pause" : "Play"));
         });

      (void)screen.getPlay()->addEventListener(EventType::ACTION, onPlay);
      row->addChild(SafePointer<Component>(screen.getPlay()));
      row->addChild(SafePointer<Component>(screen.getPosition()));

      screen.getScrub()->setLayoutParameters(
         screen.getScrub()->layoutParameters().withGrow(1.0_sd));
      auto onScrub = Function<void(SafePointer<Event>)>([screen, state](SafePointer<Event>) mutable {
            // Only a hand on the slider seeks: the picture writes the slider as
            // it plays, and answering that would seek to where it already is.
            if (screen.isFollowing() || screen.getDurationMillis() <= 0_sl) {
               return;
            }
            const slong wanted = static_cast<slong>(screen.getScrub()->value() /
                                                    1000.0_sd *
                                                    static_cast<sdouble>(
                                                       screen.getDurationMillis()));
            auto guard = state.lock();

            state.setSeeking(true);
            state.setSeekTo(Duration::ofMillis(wanted));
         });

      (void)screen.getScrub()->addEventListener(EventType::VALUE_CHANGED, onScrub);
      row->addChild(SafePointer<Component>(screen.getScrub()));

      auto onLoop = Function<void(SafePointer<Event>)>([screen, state](SafePointer<Event>) mutable {
            auto guard = state.lock();

            state.setLooping(screen.getLoop()->isSelected());
         });

      (void)screen.getLoop()->addEventListener(EventType::ACTION, onLoop);
      row->addChild(SafePointer<Component>(screen.getLoop()));
      return(SafePointer<Component>(row));
   }

   /** @brief Opens the clip and starts the thread that decodes it. */
   static void start(SafePointer<SrishtiWindow> shell, Player screen,
                     Playback state, String path) {
      EventQueue owner = EventQueue::current();

      // Closing the window stops the decoder: a thread reading a file for a
      // window that has gone is work nobody is waiting for.
      shell->setCloseRequestHandler(Function<sbool()>([state]() mutable {
            auto guard = state.lock();

            state.setClosing(true);
            return(true);
         }));

      SafePointer<Thread> worker = Thread::of([owner, screen, state, path]() mutable {
            VideoReader reader(null);

            try {
               reader = VideoIO::open(path);
            } catch (const Throwable& failure) {
               const String said = failure.getMessage();

               owner.invokeLater(Function<void()>([screen, said]() mutable {
                  screen.getNotice()->setMessage("That file could not be read: "_s + said);
                  screen.getNotice()->setKind(MessageType::ERROR);
                  screen.getNotice()->setVisible(true);
               }));
               return;
            }
            slong intervalMillis         = 1000_sl / CLIP_FPS;
            slong durationMillis         = 0_sl;
            ArrayList<VideoTrack> tracks = reader.videoTracks();

            if (!tracks.isEmpty()) {
               const VideoTrack track = tracks.get(0_si);
               const sdouble fps      = track.frameRate().framesPerSecond();

               if (fps > 0.1_sd) {
                  intervalMillis = static_cast<slong>(1000.0_sd / fps);
               }
               // How long the clip runs, which is what the scrub bar measures.
               // A track that does not know its own length leaves the bar at
               // rest rather than pretending to a position.
               if (track.frameCount().isPresent() && fps > 0.1_sd) {
                  durationMillis = static_cast<slong>(
                     static_cast<sdouble>(track.frameCount().get()) * 1000.0_sd / fps);
               } else {
                  durationMillis = reader.metadata().duration().toMillis();
               }
            }
            owner.invokeLater(Function<void()>([screen, durationMillis]() mutable {
               // Only where the container knew: a length the caller already
               // supplied is better than a zero read back from a container that
               // does not record one.
               if (durationMillis > 0_sl) {
                  screen.setDurationMillis(durationMillis);
                  screen.getScrub()->setEnabled(true);
               } else if (screen.getDurationMillis() <= 0_sl) {
                  screen.getNotice()->setMessage(
                     "This container does not record how long the clip is, so there "
                     "is nothing to scrub against -- the position still counts up."_s);
                  screen.getNotice()->setKind(MessageType::INFORMATION);
                  screen.getNotice()->setVisible(true);
               }
            }));
            while (true) {
               sbool closing   = false;
               sbool playing   = true;
               sbool looping   = true;
               sbool seeking   = false;
               Duration seekTo = Duration::ofMillis(0_sl);

               {
                  auto guard = state.lock();

                  closing = state.isClosing();
                  playing = state.isPlaying();
                  looping = state.isLooping();
                  seeking = state.isSeeking();
                  seekTo  = state.getSeekTo();
                  state.setSeeking(false);
               }
               if (closing) {
                  break;
               }
               if (seeking) {
                  try {
                     reader.seek(seekTo);
                  } catch (const Throwable&) {
                     // A container that cannot seek keeps playing where it was.
                  }
               }
               // Paused, the loop rests -- except for the one frame a seek asks
               // for: dragging the bar while paused should show where it was
               // dragged to, not keep the frame that was already there.
               if (!playing && !seeking) {
                  Thread::sleep(40_sl);
                  continue;
               }
               Optional<VideoFrame> frame;

               try {
                  frame = reader.readVideoFrame();
               } catch (const Throwable&) {
                  break;
               }
               if (!frame.isPresent()) {
                  if (!looping) {
                     auto guard = state.lock();

                     state.setPlaying(false);
                     continue;
                  }
                  try {
                     reader.seek(Duration::ofMillis(0_sl));
                     continue;
                  } catch (const Throwable&) {
                     break;
                  }
               }
               const com::srishticpp::ui::graphics::Image picture = pictureOf(frame.get());
               const slong shownAt = frame.get().presentationTime().toDuration().toMillis();

               // The picture is made here, off the window's thread, and only the
               // handing over happens on it: a frame converted on the UI thread
               // is a frame the window spends its time on instead of drawing.
               owner.invokeLater(Function<void()>([screen, picture, shownAt]() mutable {
                  screen.getPicture()->setImage(picture);
                  screen.getPosition()->setText(clockOf(shownAt));
                  if (screen.getDurationMillis() > 0_sl) {
                     screen.setFollowing(true);
                     screen.getScrub()->setValue(static_cast<sdouble>(shownAt) * 1000.0_sd /
                                                 static_cast<sdouble>(screen.getDurationMillis()));
                     screen.setFollowing(false);
                  }
               }));
               if (playing) {
                  Thread::sleep(intervalMillis);
               }
            }
            try {
               reader.close();
            } catch (const Throwable&) {
            }
         });

      worker->start();
      worker->detach();
   }

private:
   /** @brief How many frames the written clip carries, and how fast. */
   static inline const sint CLIP_WIDTH   = 480_si;
   static inline const sint CLIP_HEIGHT  = 270_si;
   static inline const slong CLIP_FRAMES = 120_sl;
   static inline const slong CLIP_FPS    = 24_sl;

   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   /** @brief mm:ss.mmm, which is what a position wants to be read as. */
   static String clockOf(slong millis) {
      const slong seconds = millis / 1000_sl;

      return(String::format(
                "{}:{}{}.{}"_s,
                seconds / 60_sl, (seconds % 60_sl < 10_sl ? "0"_s : String::EMPTY), seconds % 60_sl,
                (millis % 1000_sl) / 100_sl));
   }

   /**
    * @brief The frame's pixels as a picture the canvas can draw.
    *
    * @details A decoded RGB24 frame converts to an image of three bytes per
    * pixel; a bitmap is four. The fourth byte is opacity, and a video frame is
    * opaque, so the copy is a widening rather than a conversion.
    */
   static com::srishticpp::ui::graphics::Image pictureOf(const VideoFrame& frame) {
      const com::srishticpp::image::Image decoded = frame.toImage();
      const Array<subyte> source   = decoded.pixels();
      const sint          width    = decoded.width();
      const sint          height   = decoded.height();
      const sbool         hasAlpha =
         decoded.pixelFormat() == com::srishticpp::image::PixelFormat::RGBA8;
      DynamicArray<subyte> pixelsBuffer(width * height * 4_si);

      for (sint i = 0_si; i < width * height; ++i) {
         const sint from = i * (hasAlpha ? 4_si : 3_si);

         pixelsBuffer.add(source[from]);
         pixelsBuffer.add(source[from + 1_si]);
         pixelsBuffer.add(source[from + 2_si]);
         pixelsBuffer.add(hasAlpha ? source[from + 3_si] : static_cast<subyte>(255));
      }
      return(com::srishticpp::ui::graphics::Image(Bitmap(width, height, Bitmap::PixelFormat::RGBA8,
                                                         pixelsBuffer.releaseAsArray())));
   }

   /** @brief Writes the clip this example plays when it was given no file. */
   static String writeClip() {
      const String path = com::srishticpp::io::File::createTempFile(
         "srishti-video-demo"_s, ".srv"_s).getPath();
      VideoWriter writer = VideoWriterBuilder::forPath(path)
                           .container(VideoContainer::SRV)
                           .videoCodec(VideoCodec::RAW)
                           .resolution(CLIP_WIDTH, CLIP_HEIGHT)
                           .frameRate(FrameRate::fps24())
                           .overwrite(true)
                           .build();

      for (slong i = 0_sl; i < CLIP_FRAMES; ++i) {
         DynamicArray<subyte> pixelsBuffer(CLIP_WIDTH * CLIP_HEIGHT * 3_si);
         // A bar sweeping across a gradient: something whose motion is obvious
         // at a glance, and whose position says which frame is on the screen.
         const sint bar = static_cast<sint>((i * CLIP_WIDTH) / CLIP_FRAMES);

         for (sint y = 0_si; y < CLIP_HEIGHT; ++y) {
            for (sint x = 0_si; x < CLIP_WIDTH; ++x) {
               const sbool on = x >= bar && x < bar + 24_si;

               pixelsBuffer.add(static_cast<subyte>(on ? 255_si : x * 255_si / CLIP_WIDTH));
               pixelsBuffer.add(static_cast<subyte>(on ? 220_si : y * 255_si / CLIP_HEIGHT));
               pixelsBuffer.add(static_cast<subyte>(on ? 40_si : 200_si - x * 120_si /
                                                    CLIP_WIDTH));
            }
         }
         Array<subyte> pixels = pixelsBuffer.releaseAsArray();
         writer.writeVideoFrame(VideoFrame::Builder()
                                .size(CLIP_WIDTH, CLIP_HEIGHT)
                                .pixelFormat(VideoPixelFormat::RGB24)
                                .sharePlane(0_si, pixels, CLIP_WIDTH * 3_si)
                                .presentationTime(VideoTime(i, TimeBase(1_sl, CLIP_FPS)))
                                .keyFrame(true)
                                .build());
      }
      writer.finish();
      writer.close();
      return(path);
   }
};
} // namespace com::example::ui::graphics

SRISHTI_UI_MAIN(com::example::ui::graphics::VideoPlaybackDemo)
