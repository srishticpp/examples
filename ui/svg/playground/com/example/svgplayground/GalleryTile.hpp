/*
 * One sample in the gallery: its picture, its name and what it shows; a click opens it.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_GALLERYTILE_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_GALLERYTILE_HPP

#include "com/example/svgplayground/Sample.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/svg/SvgDocument.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::geometry::Constraints;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::svg::SvgDocument;
/// @endcond

/**
 * @brief One sample in the gallery: a card titled with its name, holding its
 *        picture drawn as vectors on the checkered ground. A click anywhere
 *        on it opens the sample.
 *
 * @details The tile is a fixed size, so the gallery's wrapping layout lines
 * tiles up in even rows. It is a UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<GalleryTile> tile = SafePointer<GalleryTile>::create(
 *      sample, SvgDocument::parse(sample.source()),
 *      Function<void()>([]() { System::out.println("chosen"_s); }));
 *   wrap->addChild(SafePointer<Component>(tile));   // a click prints "chosen"
 * @endcode
 *
 * @since SCPP1.0
 */
class GalleryTile final : public Container {
public:

   /**
    * @brief Creates a tile for @p sample, drawing @p document.
    * @param sample The sample the tile stands for.
    * @param document Its document, already parsed.
    * @param chosen Called when the tile is clicked.
    * @par Usage
    * @code
    *   SafePointer<GalleryTile>::create(sample, document, Function<void()>([]() {}));
    * @endcode
    */
   GalleryTile(Sample sample, SvgDocument document, Function<void()> chosen);

   /**
    * @brief Creates the null-state tile.
    * @param value The null marker.
    */
   GalleryTile(snull value);

   /// Destroys the tile.
   ~GalleryTile() override;

   /**
    * @brief Returns whether this is the null-state tile.
    * @return `true` for the tile made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data;
   SafePointer<Data> mData;

   /// Puts the card in place as this one's child, once a handle owns it.
   void attach();
};
} // namespace com::example::svgplayground

#endif
