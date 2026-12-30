// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: playing a video with the VideoView control.
//
// The control decodes on a thread of its own, letterboxes the picture and
// keeps it in time. It has no buttons of its own, so the row under the picture
// is what an application builds from play(), pause(), seek() and position().
//
// The clip and its little tune are written at startup so the example needs no
// assets. Pass a path to play a file instead: what can be played is what the
// video module can decode on this platform.
#include "com/example/ui/graphics/VideoViewParts.hpp"
#include "com/srishticpp/audio/Audio.hpp"
#include "com/srishticpp/audio/AudioChannelLayout.hpp"
#include "com/srishticpp/audio/AudioCodec.hpp"
#include "com/srishticpp/audio/AudioSampleFormat.hpp"
#include "com/srishticpp/audio/AudioStreamFormat.hpp"
#include "com/srishticpp/io/ByteArrayOutputStream.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/video/FrameRate.hpp"
#include "com/srishticpp/video/TimeBase.hpp"
#include "com/srishticpp/video/TimedAudioFrame.hpp"
#include "com/srishticpp/video/VideoCodec.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"
#include "com/srishticpp/video/VideoFrame.hpp"
#include "com/srishticpp/video/VideoPixelFormat.hpp"
#include "com/srishticpp/video/VideoSource.hpp"
#include "com/srishticpp/video/VideoTime.hpp"
#include "com/srishticpp/video/VideoWriter.hpp"
#include "com/srishticpp/video/VideoWriterBuilder.hpp"

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::video;
using com::srishticpp::audio::Audio;
using com::srishticpp::audio::AudioChannelLayout;
using com::srishticpp::audio::AudioCodec;
using com::srishticpp::audio::AudioSampleFormat;
using com::srishticpp::audio::AudioStreamFormat;

namespace com::example::ui::graphics {

/** @brief Plays a generated clip in a VideoView, with the controls an application builds around it. */
class VideoViewDemo {
public:
   static void main(const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("VideoView"_s);
      VideoViewParts             parts;

      shell->setSubtitle("Play, pause, seek and mute"_s);
      parts.setView(SafePointer<VideoView>::create());
      parts.setPlay(SafePointer<Button>::create("Play"_s));
      parts.setScrub(SafePointer<Slider>::create(0.0_sd, 1000.0_sd, 0.0_sd));
      parts.setPosition(SafePointer<Label>::create("0.0s"_s));
      parts.setSaid(SafePointer<Label>::create("Playing"_s));
      parts.getSaid()->setSecondary(true);
      parts.getView()->setLayoutParameters(parts.getView()->layoutParameters().withGrow(1.0_sd));
      parts.getView()->setOnEnded(Function<void()>([parts]() mutable {
            parts.getPlay()->setText("Play again"_s);
            parts.getSaid()->setText("The video ended"_s);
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
      shell->setCentredBounds(760.0_sd, 560.0_sd);
      shell->open();
      parts.getView()->setSource(args.length() > 0_si ? VideoSource::fromPath(args[0_si])
                                                   : VideoSource::fromBytes(writeClip()));
      parts.getView()->play();
      parts.getPlay()->setText("Pause"_s);
      follow(parts);
   }

private:
   /** @brief The row an application builds, since the control has no buttons of its own. */
   static SafePointer<Component> controls(VideoViewParts parts) {
      SafePointer<Row>      row  = SafePointer<Row>::create(10.0_sd);
      SafePointer<CheckBox> mute = SafePointer<CheckBox>::create("Mute"_s);

      (void)parts.getPlay()->addEventListener(EventType::ACTION, onEvent(Function<void()>([parts]() mutable {
            if (parts.getView()->isPlaying()) {
               parts.getView()->pause();
               parts.getPlay()->setText("Play"_s);
               parts.getSaid()->setText("Paused"_s);
               return;
            }
            // At the end there is nothing left to play, so go back to the start first.
            if (parts.getView()->duration().toMillis() - parts.getView()->position().toMillis() < 100_sl) {
               parts.getView()->seek(Duration::ofMillis(0_sl));
            }
            parts.getView()->play();
            parts.getPlay()->setText("Pause"_s);
            parts.getSaid()->setText("Playing"_s);
         })));
      parts.getScrub()->setLayoutParameters(parts.getScrub()->layoutParameters().withGrow(1.0_sd));
      (void)parts.getScrub()->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([parts]() mutable {
            // The loop below writes the slider as the video plays, and only a hand on it should seek.
            if (!parts.isFollowing()) {
               const sdouble length = static_cast<sdouble>(parts.getView()->duration().toMillis());

               const slong target = static_cast<slong>(parts.getScrub()->value() / 1000.0_sd * length);

               parts.getView()->seek(Duration::ofMillis(target));
            }
         })));
      (void)mute->addEventListener(EventType::ACTION, onEvent(Function<void()>([parts, mute]() mutable {
            parts.getView()->setMuted(mute->isSelected());
         })));
      row->addChild(SafePointer<Component>(parts.getPlay()));
      row->addChild(SafePointer<Component>(parts.getPosition()));
      row->addChild(SafePointer<Component>(parts.getScrub()));
      row->addChild(SafePointer<Component>(mute));
      return(SafePointer<Component>(row));
   }

   /** @brief Moves the slider and the clock along with the picture, ten times a second. */
   static void follow(VideoViewParts parts) {
      EventQueue::current().invokeLater(Function<void()>([parts]() mutable {
            const sdouble length = static_cast<sdouble>(parts.getView()->duration().toMillis());

            parts.getPosition()->setText(clockOf(parts.getView()->position()));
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
   static inline const sint CLIP_WIDTH   = 320_si;
   static inline const sint CLIP_HEIGHT  = 180_si;
   static inline const sint CLIP_FRAMES  = 144_si;
   static inline const slong CLIP_FPS    = 24_sl;
   static inline const sint SOUND_RATE   = 44100_si;
   static inline const sint SOUND_BLOCK  = 4410_si;    // a tenth of a second
   static inline const sint SOUND_BLOCKS = 60_si;      // as long as the picture

   /** @brief One block of a plucked tune: three notes a second, each fading before the next. */
   static TimedAudioFrame soundBlock(sint block) {
      DynamicArray<sfloat> samples(SOUND_BLOCK);

      for (sint i = 0_si; i < SOUND_BLOCK; ++i) {
         const sdouble time  = static_cast<sdouble>(block * SOUND_BLOCK + i) / static_cast<sdouble>(SOUND_RATE);
         const sdouble beat  = time * 3.0_sd;
         const sint    step  = (static_cast<sint>(Math::floor(beat)) * 7_si) % 12_si;
         const sdouble pitch = 220.0_sd * Math::pow(2.0_sd, static_cast<sdouble>(step) / 12.0_sd);
         const sdouble fade  = Math::exp(-3.0_sd * (beat - Math::floor(beat)));

         samples.add(static_cast<sfloat>(0.3_sd * fade * Math::sin(2.0_sd * Math::PI * pitch * time)));
      }
      return(TimedAudioFrame(Audio::of(SOUND_RATE, AudioChannelLayout::mono(),
                                       Array<Array<sfloat> >::of(samples.releaseAsArray())),
                             VideoTime(static_cast<slong>(block * SOUND_BLOCK),
                                       TimeBase(1_sl, static_cast<slong>(SOUND_RATE)))));
   }

   /** @brief A bar sweeping across a gradient, so the motion and the position can be read at a glance. */
   static Array<subyte> writeClip() {
      ByteArrayOutputStream out;
      VideoWriter           writer = VideoWriterBuilder::forStream(out).container(VideoContainer::AVI)
                                     .videoCodec(VideoCodec::RAW).resolution(CLIP_WIDTH, CLIP_HEIGHT)
                                     .frameRate(FrameRate::fps24()).audioCodec(AudioCodec::PCM)
                                     .audioFormat(AudioStreamFormat(SOUND_RATE, AudioSampleFormat::FLOAT32,
                                                                    AudioChannelLayout::mono())).build();

      for (sint i = 0_si; i < CLIP_FRAMES; ++i) {
         DynamicArray<subyte> pixels(CLIP_WIDTH * CLIP_HEIGHT * 3_si);
         const sint           bar = i * CLIP_WIDTH / CLIP_FRAMES;

         for (sint y = 0_si; y < CLIP_HEIGHT; ++y) {
            for (sint x = 0_si; x < CLIP_WIDTH; ++x) {
               const sbool on = x >= bar && x < bar + 16_si;

               pixels.add(static_cast<subyte>(on ? 255_si : x * 255_si / CLIP_WIDTH));
               pixels.add(static_cast<subyte>(on ? 220_si : y * 255_si / CLIP_HEIGHT));
               pixels.add(static_cast<subyte>(on ? 40_si : 200_si - x * 120_si / CLIP_WIDTH));
            }
         }
         writer.writeVideoFrame(VideoFrame::Builder().size(CLIP_WIDTH, CLIP_HEIGHT).pixelFormat(VideoPixelFormat::RGB24)
                                .presentationTime(VideoTime(static_cast<slong>(i), TimeBase(1_sl, CLIP_FPS)))
                                .plane(0_si, pixels.releaseAsArray(), CLIP_WIDTH * 3_si).build());
      }
      for (sint block = 0_si; block < SOUND_BLOCKS; ++block) {
         writer.writeAudioFrame(soundBlock(block));
      }
      writer.finish();
      writer.close();
      return(out.toByteArray());
   }

   static String clockOf(Duration value) {
      const slong tenths = value.toMillis() / 100_sl;

      return(String::format("{}.{}s"_s, tenths / 10_sl, tenths % 10_sl));
   }

   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }
};
} // namespace com::example::ui::graphics

SRISHTI_UI_MAIN(com::example::ui::graphics::VideoViewDemo)
