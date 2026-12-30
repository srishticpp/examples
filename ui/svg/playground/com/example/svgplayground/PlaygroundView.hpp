/*
 * The playground's whole content: sample tabs, the two panes, the controls and the gallery.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_PLAYGROUNDVIEW_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_PLAYGROUNDVIEW_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::geometry::Constraints;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
/// @endcond

/**
 * @brief The playground's whole content: a tab for each sample and one for
 *        the gallery, the vector and bitmap panes, the rendering controls,
 *        and the panel that says what the shown document is.
 *
 * @details One set of panes and controls serves every sample: choosing a tab
 * gives the panes that sample's document, rasterises the bitmap again at the
 * chosen resolution, names the resolutions for the new size and describes
 * the document, while the sizing and the zoom stay as they were. The Gallery
 * tab shows every sample as a tile instead; a click on one opens it.
 *
 * "Open SVG..." reads a file into a tab of its own, placed before the
 * gallery and replaced by the next file opened; a file that is no SVG, or is
 * past the package's limits, is said in the header and changes nothing.
 * "Export PNG..." writes the bitmap the right pane shows, rasterised at the
 * chosen multiple with its alpha -- never the checkered ground. The panel's
 * Measure button times parsing and rasterising on the spot, and reads each
 * pane's last repaint from the `PaintClock` around its picture. The dialogs
 * open over the window `setOwner()` named.
 *
 * The view owns all of this: its state lives as long as the view does, and
 * the listeners inside reach it weakly, so nothing it holds holds it back.
 * It is a UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("SVG Playground"_s);
 *   shell->setContent(SafePointer<Component>(SafePointer<PlaygroundView>::create()));
 *   shell->open();   // the Landscape sample, at Fit
 * @endcode
 *
 * @since SCPP1.0
 */
class PlaygroundView final : public Container {
public:

   /**
    * @brief Creates the view, showing the first sample.
    * @par Usage
    * @code
    *   SafePointer<PlaygroundView> view = SafePointer<PlaygroundView>::create();
    *   view->showSample(4_si);   // the Text sample
    * @endcode
    */
   PlaygroundView();

   /**
    * @brief Creates the null-state view.
    * @param value The null marker.
    */
   PlaygroundView(snull value);

   /// Destroys the view.
   ~PlaygroundView() override;

   /**
    * @brief Shows sample @p index in the two panes.
    * @param index Its place in `SampleLibrary::all()`.
    * @throws IndexOutOfBoundsException if @p index names no sample.
    * @par Usage
    * @code
    *   view->showSample(1_si);   // Shapes: panes, controls and panel follow
    * @endcode
    */
   void showSample(sint index);

   /**
    * @brief Names the window the file dialogs open over.
    * @param owner The opened window holding this view; `Window(null)` lets it
    *        go, which its close handler does, since the window holds the view
    *        and the two would otherwise keep each other alive.
    * @par Usage
    * @code
    *   shell->open();
    *   view->setOwner(shell->window());   // "Open SVG..." and "Export PNG..." open over it
    * @endcode
    */
   void setOwner(Window owner);

   /**
    * @brief Reads @p file into the opened-document tab and shows it, as the
    *        "Open SVG..." button does once a file is chosen.
    * @param file The SVG file; one that cannot be read is said in the header.
    * @par Usage
    * @code
    *   view->open(File("drawing.svg"_s));   // a "drawing.svg" tab before the gallery
    * @endcode
    */
   void open(File file);

   /**
    * @brief Shows the gallery of every sample in place of the panes.
    * @par Usage
    * @code
    *   view->showGallery();   // a tile per sample; a click opens it
    * @endcode
    */
   void showGallery();

   /**
    * @brief Returns whether this is the null-state view.
    * @return `true` for the view made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data;
   SafePointer<Data> mData;

   /// Builds the content and wires it, once a handle owns the view.
   void attach();

   /// Says again how the bitmap is drawn, after any change of choice.
   static void describe(SafePointer<Data> data);

   /// Shows sample @p index, through the data alone: what a listener can reach.
   static void show(SafePointer<Data> data, sint index);

   /// Shows sample @p index, or, when it cannot be rasterised at any
   /// multiple, says why and leaves the one shown -- what a tab or tile does.
   static void showOrSay(SafePointer<Data> data, sint index);

   /// Shows the gallery, through the data alone.
   static void gallery(SafePointer<Data> data);

   /// Times parsing and rasterising now, reads the panes' last repaints, and shows the figures.
   static void measure(SafePointer<Data> data);

   /// Asks for an SVG file over the window, and loads the one chosen.
   static void openFile(SafePointer<Data> data);

   /// Reads @p file into the opened-document tab, or says why it could not.
   static void load(SafePointer<Data> data, File file);

   /// Asks where to write the bitmap as PNG, and writes it there.
   static void exportFile(SafePointer<Data> data);

   /// Writes the shown document's bitmap to @p file as PNG, or says why it could not.
   static void save(SafePointer<Data> data, File file);
};
} // namespace com::example::svgplayground

#endif
