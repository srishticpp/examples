// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: playing video and sound formats the framework has never heard of.
//
// An application adds a format by implementing a provider: it says what it
// offers, recognizes its files from their first bytes, and hands back decoded
// frames and samples. Once registered, VideoView, VideoIO, AudioIO and
// AudioPlayer read that format with no other change.
//
// The two formats here are invented. A real provider would call the decoder
// the application ships -- FFmpeg, Media Foundation, anything -- at the point
// where this one computes its pictures and tones.
#include "com/example/ui/graphics/ToneProvider.hpp"
#include "com/example/ui/graphics/ToneMedia.hpp"
#include "com/example/ui/graphics/RingsProvider.hpp"
#include "com/example/ui/graphics/RingsMedia.hpp"
#include "com/srishticpp/audio/AudioChannelLayout.hpp"
#include "com/srishticpp/audio/AudioCodec.hpp"
#include "com/srishticpp/audio/AudioIO.hpp"
#include "com/srishticpp/audio/AudioPlayer.hpp"
#include "com/srishticpp/audio/AudioSampleFormat.hpp"
#include "com/srishticpp/audio/AudioStreamFormat.hpp"
#include "com/srishticpp/io/ByteArrayInputStream.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/video/FrameRate.hpp"
#include "com/srishticpp/video/TimeBase.hpp"
#include "com/srishticpp/video/TimedAudioFrame.hpp"
#include "com/srishticpp/video/VideoCodec.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"
#include "com/srishticpp/video/VideoFormat.hpp"
#include "com/srishticpp/video/VideoFrame.hpp"
#include "com/srishticpp/video/VideoIO.hpp"
#include "com/srishticpp/video/VideoMetadata.hpp"
#include "com/srishticpp/video/VideoPixelFormat.hpp"
#include "com/srishticpp/video/VideoSource.hpp"
#include "com/srishticpp/video/VideoTime.hpp"
#include "com/srishticpp/video/spi/VideoMediaProvider.hpp"

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::video;
using namespace com::srishticpp::video::spi;
using com::srishticpp::audio::Audio;
using com::srishticpp::audio::AudioChannelLayout;
using com::srishticpp::audio::AudioCodec;
using com::srishticpp::audio::AudioCodecCapabilities;
using com::srishticpp::audio::AudioFileFormat;
using com::srishticpp::audio::AudioInfo;
using com::srishticpp::audio::AudioIO;
using com::srishticpp::audio::AudioPlayer;
using com::srishticpp::audio::AudioSampleFormat;
using com::srishticpp::audio::AudioStreamFormat;
using com::srishticpp::audio::spi::AudioMedia;
using com::srishticpp::audio::spi::AudioMediaProvider;
using com::srishticpp::collection::ArrayList;

namespace com::example::ui::graphics {

/** @brief Registers two invented media formats and plays them through the ordinary video and audio APIs. */
class CustomMediaFormatDemo {
public:
   static void main(sunused const Array<String>& args) {
      VideoIO::registerMediaProvider(SafePointer<VideoMediaProvider>(SafePointer<RingsProvider>::create()));
      AudioIO::registerMediaProvider(SafePointer<AudioMediaProvider>(SafePointer<ToneProvider>::create()));

      SafePointer<SrishtiWindow> shell  = SafePointer<SrishtiWindow>::create("Custom media formats"_s);
      SafePointer<VideoView>     view   = SafePointer<VideoView>::create();
      SafePointer<Button>        replay = SafePointer<Button>::create("Play the video again"_s);
      SafePointer<Button>        tone   = SafePointer<Button>::create("Play the sound file"_s);
      SafePointer<AudioPlayer>   player = SafePointer<AudioPlayer>::create();
      SafePointer<Row>           row    = SafePointer<Row>::create(10.0_sd);
      SafePointer<Column>        body   = SafePointer<Column>::create(10.0_sd);
      SafePointer<Label>         said   = SafePointer<Label>::create(readableText());

      said->setSecondary(true);
      view->setLayoutParameters(view->layoutParameters().withGrow(1.0_sd));
      (void)replay->addEventListener(EventType::ACTION, onEvent(Function<void()>([view]() mutable {
            view->seek(Duration::ofMillis(0_sl));
            view->play();
         })));
      (void)tone->addEventListener(EventType::ACTION, onEvent(Function<void()>([player]() mutable {
            // These bytes are the whole file; AudioIO finds the provider by the first four.
            ByteArrayInputStream file("TONE"_s.getBytes());

            player->stop();
            player->setAudio(AudioIO::read(file));
            player->play();
         })));
      row->addChild(SafePointer<Component>(replay));
      row->addChild(SafePointer<Component>(tone));
      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(SafePointer<Component>(view));
      body->addChild(SafePointer<Component>(row));
      body->addChild(SafePointer<Component>(said));
      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(700.0_sd, 520.0_sd);
      shell->open();
      // Likewise the whole of a ".rings" video: the provider draws the rest.
      view->setSource(VideoSource::fromBytes("RINGS"_s.getBytes()));
      view->play();
   }

private:
   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }

   /// What VideoIO now reports it can read, the application's format first.
   static String readableText() {
      StringBuilder text("Readable video: "_s);
      const auto    formats = VideoIO::readableFormats();

      for (sint i = 0_si; i < formats.size(); ++i) {
         text.append(i == 0_si ? String::EMPTY : ", "_s);
         text.append(formats.get(i).extensions().isEmpty() ? formats.get(i).container().name()
                                                           : formats.get(i).extensions().get(0_si));
      }
      return(text.toString());
   }
};
} // namespace com::example::ui::graphics

SRISHTI_UI_MAIN(com::example::ui::graphics::CustomMediaFormatDemo)
