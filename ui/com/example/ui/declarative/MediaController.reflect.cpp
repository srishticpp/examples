// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: MediaController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Registers the media page's controller for markup.
 */
#include "com/example/ui/declarative/MediaController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::ui::declarative::MediaController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_METHOD(centerProperty,
      SA_UiBindable()
   ),
   SR_METHOD(zoomProperty,
      SA_UiBindable()
   ),
   SR_METHOD(nodeProperty,
      SA_UiBindable()
   ),
   SR_METHOD(layoutProperty,
      SA_UiBindable()
   ),
   SR_METHOD(shiftProperty,
      SA_UiBindable()
   ),
   SR_METHOD(animatingProperty,
      SA_UiBindable()
   ),
   SR_METHOD(positionProperty,
      SA_UiBindable()
   ),
   SR_PROPERTY(video, setVideo,
      SA_UiInject(required)
   ),
   SR_PROPERTY(particles, setParticles,
      SA_UiInject(required)
   ),
   SR_METHOD(loadTile,
      SA_UiHandler()
   ),
   SR_METHOD(markerChosen,
      SA_UiHandler()
   ),
   SR_METHOD(nodePicked,
      SA_UiHandler()
   ),
   SR_METHOD(keyPressed,
      SA_UiHandler()
   ),
   SR_METHOD(videoEnded,
      SA_UiHandler()
   ),
   SR_METHOD(videoFailed,
      SA_UiHandler()
   ),
   SR_METHOD(playVideo,
      SA_UiHandler()
   ),
   SR_METHOD(togglePlaying,
      SA_UiHandler()
   ),
   SR_METHOD(flyAway,
      SA_UiHandler()
   )
);
