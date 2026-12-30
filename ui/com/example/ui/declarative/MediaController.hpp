// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: MediaController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the declarative playground's media and graphics views page.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_MEDIACONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_MEDIACONTROLLER_HPP

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/ui/control/VideoView.hpp"
#include "com/srishticpp/ui/control/VirtualKey.hpp"
#include "com/srishticpp/ui/map/GeoPoint.hpp"
#include "com/srishticpp/ui/map/MapMarker.hpp"
#include "com/srishticpp/ui/map/TileKey.hpp"
#include "com/srishticpp/ui/particles/ParticleView.hpp"
#include "com/srishticpp/ui/scene3d/SceneNode.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::VideoView;
using com::srishticpp::ui::control::VirtualKey;
using com::srishticpp::ui::map::GeoPoint;
using com::srishticpp::ui::map::MapMarker;
using com::srishticpp::ui::map::TileKey;
using com::srishticpp::ui::particles::ParticleView;
using com::srishticpp::ui::scene3d::SceneNode;
/// @endcond

/**
 * What the media page binds to: the map's centre and zoom, the diagram's selected node, the keyboard's layout and
 * shift; the views it plays and pauses; and the handlers the views call. Tiles are drawn here; nothing is fetched.
 */
class MediaController : public PlaygroundBench {
public:
   MediaController();

   /// Closes the log's observers of the sources.
   ~MediaController() override;

   /// The map's centre, both ways.
   Property<GeoPoint> centerProperty();

   /// The map's zoom level, both ways.
   Property<sdouble> zoomProperty();

   /// The diagram's selected node, both ways.
   Property<String> nodeProperty();

   /// The keyboard's layout, both ways.
   Property<sint> layoutProperty();

   /// The keyboard's shift, both ways.
   Property<sbool> shiftProperty();

   /// The video view the page plays.
   SafePointer<VideoView> video() const;

   /// Injection point of the video view.
   void setVideo(SafePointer<VideoView> value);

   /// Whether the Lottie animation plays, both ways: the page's toggle and the view's own end of a play.
   Property<sbool> animatingProperty();

   /// Where the Lottie animation stands, both ways: the slider under it seeks it and follows it.
   Property<sdouble> positionProperty();

   /// The particle view the page plays and pauses.
   SafePointer<ParticleView> particles() const;

   /// Injection point of the particle view.
   void setParticles(SafePointer<ParticleView> value);

   /// The map's tiles: drawn here, chequered in a colour for each level. Called on the map's loading thread.
   Array<subyte> loadTile(TileKey key);

   /// A marker was chosen.
   void markerChosen(MapMarker marker);

   /// A node of the 3D scene was pressed.
   void nodePicked(SceneNode node);

   /// A key of the keyboard: logged, and left to the keyboard.
   sbool keyPressed(VirtualKey key, String text);

   /// The video ended.
   void videoEnded();

   /// The video could not be played.
   void videoFailed(Throwable failure);

   /// Plays the video.
   void playVideo();

   /// Starts or stops the animations.
   void togglePlaying();

   /// Flies the map to another city.
   void flyAway();

protected:
   void resetValues() override;

   /// What Reset puts back that no source holds: the graphics items the reader moved, the 3D view's camera, the video's
   /// place and the particles, each as the page opened with it.
   void record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) override;

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_MEDIACONTROLLER_HPP
