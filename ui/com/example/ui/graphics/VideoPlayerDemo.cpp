// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a video player, with an open-file button.
//
// There is no platform code here. VideoView plays what the video module can
// read on this platform: VideoIO::readableFormats() says what that is, the
// Open file dialog offers exactly those extensions, and a file it cannot read is
// reported under the picture. Everywhere with a system player that includes
// ordinary MP4 and MOV files, and on Linux, through GStreamer, MKV and WebM too.
//
// Choose a video with the Open file button, or pass its path on the command line.
#include "com/example/ui/graphics/VideoPlayerParts.hpp"
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/video/VideoFormat.hpp"
#include "com/srishticpp/video/VideoIO.hpp"
#include "com/srishticpp/video/VideoSource.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::video;
using com::srishticpp::collection::ArrayList;
using com::srishticpp::concurrent::CompletableFuture;
using com::srishticpp::io::File;

namespace com::example::ui::graphics {

/** @brief A small video player: VideoView with play, scrub, speed and an Open file button. */
class VideoPlayerDemo {
public:
   static void main(const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Video player"_s);
      VideoPlayerParts           parts;

      parts.setShell(shell);
      parts.setView(SafePointer<VideoView>::create());
      parts.setPlay(SafePointer<Button>::create("Pause"_s));
      parts.setScrub(SafePointer<Slider>::create(0.0_sd, 1000.0_sd, 0.0_sd));
      parts.setClock(SafePointer<Label>::create("0:00"_s));
      parts.setSaid(SafePointer<Label>::create("Choose a video with Open file"_s));
      parts.getSaid()->setSecondary(true);
      parts.getView()->setLayoutParameters(parts.getView()->layoutParameters().withGrow(1.0_sd));
      parts.getView()->setOnEnded(Function<void()>([parts]() mutable {
            parts.getPlay()->setText("Play again"_s);
         }));
      parts.getView()->setOnError(Function<void(Throwable)>([parts](Throwable failure) mutable {
            parts.getSaid()->setText("Could not play it: "_s + failure.getMessage());
            parts.getPlay()->setEnabled(false);
            parts.getScrub()->setEnabled(false);
         }));

      SafePointer<Column> body = SafePointer<Column>::create(10.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(SafePointer<Component>(parts.getView()));
      body->addChild(controls(parts));
      body->addChild(SafePointer<Component>(parts.getSaid()));
      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(860.0_sd, 600.0_sd);
      shell->open();
      // Nothing to pause or seek until a film is open.
      parts.getPlay()->setEnabled(false);
      parts.getScrub()->setEnabled(false);
      follow(parts);
      if (args.length() > 0_si) {
         playFile(parts, File(args[0_si]));
      }
   }

private:
   static void playFile(VideoPlayerParts parts, const File& file) {
      parts.getSaid()->setText(file.getName());
      parts.getPlay()->setText("Pause"_s);
      parts.getPlay()->setEnabled(true);
      parts.getScrub()->setEnabled(true);
      parts.getView()->setSource(VideoSource::fromFile(file));
      parts.getView()->play();
   }

   /** @brief Every file extension this platform's video backends read, so the dialog offers nothing it cannot play. */
   static Array<String> readableExtensions() {
      const ArrayList<VideoFormat> formats = VideoIO::readableFormats();
      DynamicArray<String>         kinds;

      for (sint i = 0_si; i < formats.size(); ++i) {
         const ArrayList<String> extensions = formats.get(i).extensions();

         for (sint j = 0_si; j < extensions.size(); ++j) {
            kinds.add(extensions.get(j));
         }
      }
      return(kinds.releaseAsArray());
   }

   /**
    * @brief Asks the system which film to play.
    * @details The dialog completes a future and the UI thread must not wait on it, so a worker waits and hands the
    * answer back to the queue that owns the window.
    */
   static void chooseFile(VideoPlayerParts parts) {
      const Array<String>           kinds   = readableExtensions();
      const Array<FileDialogFilter> filters = Array<FileDialogFilter>::of(FileDialogFilter("Videos"_s, kinds));

      const FileDialogRequest request(FileDialogMode::OPEN_FILE, "Open a video"_s, File(null), String::EMPTY, filters);

      CompletableFuture<FileDialogResult> chosen = FileDialog::show(parts.getShell()->window(), request);
      EventQueue          owner   = EventQueue::current();
      SafePointer<Thread> waiting = Thread::of([parts, chosen, owner]() mutable {
            FileDialogResult result(null);

            try {
               result = chosen.get();
            } catch (const Throwable&) {
               return;   // a dialog that could not complete reads as a cancel
            }
            if (result.isAccepted() && result.files().length() > 0_si) {
               owner.invokeLater(Function<void()>([parts, result]() mutable {
                  playFile(parts, result.files()[0_si]);
               }));
            }
         });

      waiting->start();
      waiting->detach();
   }

   static SafePointer<Component> controls(VideoPlayerParts parts) {
      SafePointer<Row>               row      = SafePointer<Row>::create(10.0_sd);
      SafePointer<CheckBox>          mute     = SafePointer<CheckBox>::create("Mute"_s);
      SafePointer<Slider>            loudness = SafePointer<Slider>::create(0.0_sd, 100.0_sd, 100.0_sd);
      SafePointer<Button>            open     = SafePointer<Button>::create("Open file"_s);
      SafePointer<ComboBox<String> > speed    = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(speedNames())));

      (void)open->addEventListener(EventType::ACTION, onEvent(Function<void()>([parts]() mutable {
            chooseFile(parts);
         })));

      (void)parts.getPlay()->addEventListener(EventType::ACTION, onEvent(Function<void()>([parts]() mutable {
            if (parts.getView()->isPlaying()) {
               parts.getView()->pause();
               parts.getPlay()->setText("Play"_s);
               return;
            }
            if (parts.getView()->duration().toMillis() - parts.getView()->position().toMillis() < 100_sl) {
               parts.getView()->seek(Duration::ofMillis(0_sl));
            }
            parts.getView()->play();
            parts.getPlay()->setText("Pause"_s);
         })));
      parts.getScrub()->setLayoutParameters(parts.getScrub()->layoutParameters().withGrow(1.0_sd));
      (void)parts.getScrub()->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([parts]() mutable {
            // The loop below writes the slider as the film plays, and only a hand on it should seek.
            if (!parts.isFollowing()) {
               const sdouble length = static_cast<sdouble>(parts.getView()->duration().toMillis());

               const slong target = static_cast<slong>(parts.getScrub()->value() / 1000.0_sd * length);

               parts.getView()->seek(Duration::ofMillis(target));
            }
         })));
      speed->setFieldWidth(84.0_sd);
      speed->selectIndex(NORMAL_SPEED);
      (void)speed->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([parts, speed]() mutable {
            parts.getView()->setPlaybackRate(SPEEDS[speed->selectedIndex()]);
         })));
      (void)loudness->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([parts, loudness]() mutable {
            parts.getView()->setVolume(loudness->value() / 100.0_sd);
         })));
      (void)mute->addEventListener(EventType::ACTION, onEvent(Function<void()>([parts, mute]() mutable {
            parts.getView()->setMuted(mute->isSelected());
         })));
      row->addChild(SafePointer<Component>(open));
      row->addChild(SafePointer<Component>(parts.getPlay()));
      row->addChild(SafePointer<Component>(parts.getClock()));
      row->addChild(SafePointer<Component>(parts.getScrub()));
      row->addChild(SafePointer<Component>(speed));
      row->addChild(SafePointer<Component>(mute));
      row->addChild(SafePointer<Component>(loudness));
      return(SafePointer<Component>(row));
   }

   /** @brief Moves the slider and the clock along with the video, ten times a second. */
   static void follow(VideoPlayerParts parts) {
      EventQueue::current().invokeLater(Function<void()>([parts]() mutable {
            const sdouble length = static_cast<sdouble>(parts.getView()->duration().toMillis());

            // The length is known once the file has been opened.
            parts.getClock()->setText(length > 0.0_sd ? clockOf(parts.getView()->position()) + " / "_s +
                                      clockOf(parts.getView()->duration()) : clockOf(parts.getView()->position()));
            if (length > 0.0_sd) {
               parts.setFollowing(true);
               const sdouble played = static_cast<sdouble>(parts.getView()->position().toMillis());

               parts.getScrub()->setValue(played * 1000.0_sd / length);
               parts.setFollowing(false);
            }
            follow(parts);
         }), Duration::ofMillis(100_sl));
   }

private:
   static inline const sdouble SPEEDS[]  = { 0.5_sd, 0.75_sd, 1.0_sd, 1.25_sd, 1.5_sd, 2.0_sd };
   static inline const sint NORMAL_SPEED = 2_si;

   static Array<String> speedNames() {
      return(Array<String>::of("0.5x"_s, "0.75x"_s, "1x"_s, "1.25x"_s, "1.5x"_s, "2x"_s));
   }

   static String twoDigits(slong value) {
      return(String::format("{}{}"_s, value < 10_sl ? "0"_s : String::EMPTY, value));
   }

   /** @brief A time as m:ss, or h:mm:ss from an hour up. */
   static String clockOf(Duration value) {
      const slong seconds = value.toSeconds();
      const slong minutes = seconds / 60_sl;

      if (minutes >= 60_sl) {
         return(String::format("{}:{}:{}"_s, minutes / 60_sl, twoDigits(minutes % 60_sl), twoDigits(seconds % 60_sl)));
      }
      return(String::format("{}:{}"_s, minutes, twoDigits(seconds % 60_sl)));
   }

   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }
};
} // namespace com::example::ui::graphics

SRISHTI_UI_MAIN(com::example::ui::graphics::VideoPlayerDemo)
