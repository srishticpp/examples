// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: MediaController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the declarative playground's media and graphics views page.
 */
#include "com/example/ui/declarative/MediaController.hpp"
#include "com/example/ui/declarative/MediaPage.hpp"
#include "com/srishticpp/image/Color.hpp"
#include "com/srishticpp/image/Image.hpp"
#include "com/srishticpp/image/ImageFormat.hpp"
#include "com/srishticpp/image/ImageIO.hpp"
#include "com/srishticpp/image/PixelFormat.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/PropertyBinding.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/particles/ParticleSystem.hpp"
#include "com/srishticpp/ui/scene/GraphicsItem.hpp"
#include "com/srishticpp/ui/scene/GraphicsScene.hpp"
#include "com/srishticpp/ui/scene/GraphicsView.hpp"
#include "com/srishticpp/ui/scene3d/SceneView3D.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::lang::Class;
using com::srishticpp::time::Duration;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::particles::ParticleSystem;
using com::srishticpp::ui::scene::GraphicsItem;
using com::srishticpp::ui::scene::GraphicsView;
using com::srishticpp::ui::scene3d::SceneView3D;
using com::srishticpp::ui::scene3d::Vector3;

namespace {
const GeoPoint FIRST_CENTER(17.385_sd, 78.4867_sd);
const sdouble  FIRST_ZOOM = 4.0_sd;
} // namespace

struct MediaController::Data {
   Property<GeoPoint>            dCenter { FIRST_CENTER };
   Property<sdouble>             dZoom { FIRST_ZOOM };
   Property<String>              dNode { "review"_s };
   Property<sint>                dLayout { 0_si };
   Property<sbool>               dShift { false };
   Property<sbool>               dAnimating { true };
   Property<sdouble>             dPosition { 0.0_sd };
   sbool                         dPlaying = true;
   WeakPointer<VideoView>        dVideo;
   WeakPointer<ParticleView>     dParticles;
   /// The log's observers of the sources, which reach this controller: closed when it goes.
   DynamicArray<PropertyBinding> dObservers;
};

MediaController::MediaController() : PlaygroundBench(MediaPage::styleSheet()), mData(SafePointer<Data>::create()) {
   // A change the reader makes reaches the log through the bound source, which has it before the view's event.
   mData->dObservers.add(mData->dCenter.observe(Function<void(GeoPoint)>([this](GeoPoint value) {
         append(String::format("Centre: {:.3f} {:.3f}"_s, value.latitude(), value.longitude()));
      })));
   mData->dObservers.add(mData->dZoom.observe(Function<void(sdouble)>([this](sdouble value) {
         append(String::format("Zoom: {:.2f}"_s, value));
      })));
   mData->dObservers.add(mData->dNode.observe(Function<void(String)>([this](String value) {
         append("Diagram node: "_s + (value.isEmpty() ? "none"_s : value));
      })));
   mData->dObservers.add(mData->dLayout.observe(Function<void(sint)>([this](sint value) {
         append(String::format("Keyboard layout: {}"_s, value));
      })));
   mData->dObservers.add(mData->dAnimating.observe(Function<void(sbool)>([this](sbool value) {
         append(value ? "Lottie: playing"_s : "Lottie: still"_s);
      })));
   mData->dObservers.add(mData->dShift.observe(Function<void(sbool)>([this](sbool value) {
         append(value ? "Shift: on"_s : "Shift: off"_s);
      })));
}

MediaController::~MediaController() {
   for (sint i = 0_si; i < mData->dObservers.size(); ++i) {
      mData->dObservers[i].unbind();
   }
}

Property<GeoPoint> MediaController::centerProperty() {
   return(mData->dCenter);
}

Property<sdouble> MediaController::zoomProperty() {
   return(mData->dZoom);
}

Property<String> MediaController::nodeProperty() {
   return(mData->dNode);
}

Property<sint> MediaController::layoutProperty() {
   return(mData->dLayout);
}

Property<sbool> MediaController::shiftProperty() {
   return(mData->dShift);
}

SafePointer<VideoView> MediaController::video() const {
   return(mData->dVideo.lock());
}

void MediaController::setVideo(SafePointer<VideoView> value) {
   mData->dVideo = WeakPointer<VideoView>(value);
}

Property<sbool> MediaController::animatingProperty() {
   return(mData->dAnimating);
}

Property<sdouble> MediaController::positionProperty() {
   return(mData->dPosition);
}

SafePointer<ParticleView> MediaController::particles() const {
   return(mData->dParticles.lock());
}

void MediaController::setParticles(SafePointer<ParticleView> value) {
   mData->dParticles = WeakPointer<ParticleView>(value);
}

Array<subyte> MediaController::loadTile(TileKey key) {
   // Called off the UI thread: it draws a tile and touches nothing of the page's.
   namespace image = com::srishticpp::image;
   const sbool   dark = (key.x() + key.y()) % 2_si == 0_si;
   const sdouble hue  = static_cast<sdouble>((key.level() * 47_si) % 360_si) / 360.0_sd;
   const sdouble low  = dark ? 0.40_sd : 0.60_sd;

   return(image::ImageIO::encode(image::Image::filled(256_si, 256_si, image::PixelFormat::RGBA8,
                                                      image::Color::of(low + 0.3_sd * hue, low + 0.2_sd,
                                                                       low + 0.3_sd * (1.0_sd - hue))),
                                 image::ImageFormat::Png));
}

void MediaController::markerChosen(MapMarker marker) {
   append("Marker: "_s + marker.label());
}

void MediaController::nodePicked(SceneNode node) {
   append("3D node: "_s + (node.isNull() ? "none"_s : node.name()));
}

sbool MediaController::keyPressed(VirtualKey key, String text) {
   (void)key;
   append("Key: "_s + (text.isEmpty() ? "(action)"_s : text));
   return(false);
}

void MediaController::videoEnded() {
   append("Video ended"_s);
}

void MediaController::videoFailed(Throwable failure) {
   append("Video failed: "_s + failure.getMessage());
}

void MediaController::playVideo() {
   SafePointer<VideoView> view = mData->dVideo.lock();

   if (view) {
      append("Video: play"_s);
      view->play();
   }
}

void MediaController::togglePlaying() {
   mData->dPlaying = !mData->dPlaying;
   SafePointer<ParticleView> sparks = mData->dParticles.lock();

   // The animation plays through its binding: the view follows the property the document bound both ways.
   mData->dAnimating.set(mData->dPlaying);
   if (sparks) {
      sparks->setPlaying(mData->dPlaying);
   }
   append(mData->dPlaying ? "Animations: play"_s : "Animations: pause"_s);
}

void MediaController::flyAway() {
   mData->dCenter.set(GeoPoint(48.8566_sd, 2.3522_sd));
   mData->dZoom.set(6.0_sd);
}

void MediaController::resetValues() {
   mData->dCenter.set(FIRST_CENTER);
   mData->dZoom.set(FIRST_ZOOM);
   mData->dNode.set("review"_s);
   mData->dLayout.set(0_si);
   mData->dShift.set(false);
   // The animation's place, and so the slider under it: the two share it through this source.
   mData->dPosition.set(0.0_sd);
   if (!mData->dPlaying) {
      togglePlaying();
   }
}

void MediaController::record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) {
   SafePointer<GraphicsView> drawing = Class::tryCast<GraphicsView>(component);

   if (drawing) {
      // Each item where the page opened with it: the reader drags the movable ones.
      for (const SafePointer<GraphicsItem>& item : drawing->scene().items()) {
         SafePointer<GraphicsItem> moved = item;
         const Point at = item->position();

         out.add(Function<void()>([moved, at]() mutable {
               moved->setPosition(at);
            }));
      }
      return;
   }
   SafePointer<SceneView3D> solid = Class::tryCast<SceneView3D>(component);

   if (solid) {
      const sdouble yaw      = solid->yaw();
      const sdouble pitch    = solid->pitch();
      const sdouble distance = solid->distance();
      const Vector3 target   = solid->target();

      out.add(Function<void()>([solid, yaw, pitch, distance, target]() mutable {
            solid->setCamera(yaw, pitch, distance);
            solid->setTarget(target);
         }));
      return;
   }
   SafePointer<VideoView> clip = Class::tryCast<VideoView>(component);

   if (clip) {
      // Stopped at its start, as the page opened with it.
      out.add(Function<void()>([clip]() mutable {
            clip->pause();
            clip->seek(Duration::ofMillis(0_sl));
         }));
      return;
   }
   SafePointer<ParticleView> sparks = Class::tryCast<ParticleView>(component);

   if (sparks) {
      const sbool playing = sparks->isPlaying();

      // The particles started over, and the playing state as the page opened.
      out.add(Function<void()>([sparks, playing]() mutable {
            ParticleSystem system = sparks->system();

            system.clear();
            sparks->setPlaying(playing);
         }));
   }
}
} // namespace com::example::ui::declarative
