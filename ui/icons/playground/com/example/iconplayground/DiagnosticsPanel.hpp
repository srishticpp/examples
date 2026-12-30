/*
 * Failures, lazy reading, and an SVG file of the reader's own registered under a temporary name.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_DIAGNOSTICSPANEL_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_DIAGNOSTICSPANEL_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"

namespace com::example::iconplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::io;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
/// @endcond

/**
 * @brief What the registry does when things go wrong, and when nothing has
 *        asked yet: a resource the opener does not have, one that is not an
 *        SVG document, a resource registered and not drawn, and an SVG file of
 *        the reader's own registered under a temporary name.
 *
 * @details Each failure draws nothing and is reported -- by its tile's
 * warning and by the inspector -- while every other icon draws as before. The
 * lazily registered icon is described as not read until something draws it.
 * A file is read with `Files::readString()` and parsed with
 * `SvgDocument::parse()`, the same parser every SVG goes through; it is never
 * written. It is registered as `demo.loaded.` and its name, and like every
 * registration the playground makes it is taken back when the window closes.
 * The panel tells its listener after each change it makes. It is a UI-thread
 * object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<DiagnosticsPanel> diagnostics = SafePointer<DiagnosticsPanel>::create(
 *      Function<void()>([]() { System::out.println("the registry changed"_s); }));
 *   diagnostics->setOwner(shell->window());   // the window its file dialog opens over
 * @endcode
 *
 * @since SCPP1.0
 */
class DiagnosticsPanel final : public Container {
public:

   /**
    * @brief Creates the panel, registering nothing until asked.
    * @param changed Called after the panel registers or removes a name.
    * @par Usage
    * @code
    *   SafePointer<DiagnosticsPanel>::create(Function<void()>([]() {}));
    * @endcode
    */
   explicit DiagnosticsPanel(Function<void()> changed);

   /**
    * @brief Creates the null-state panel.
    * @param value The null marker.
    */
   DiagnosticsPanel(snull value);

   /// Destroys the panel.
   ~DiagnosticsPanel() override;

   /**
    * @brief Sets the window the file dialog opens over; null-state as the window closes.
    * @param owner The playground's window.
    * @par Usage
    * @code
    *   diagnostics->setOwner(shell->window());
    * @endcode
    */
   void setOwner(Window owner);

   /**
    * @brief Registers the SVG document in @p file under a temporary name, and says what came of it.
    * @details The file is read, never written. Text that is not an SVG
    *          document, or past the parser's limits, registers nothing and is
    *          reported.
    * @param file The file to read.
    * @par Usage
    * @code
    *   diagnostics->load(File("/tmp/star.svg"_s));   // registered as demo.loaded.star
    * @endcode
    */
   void load(File file);

   /**
    * @brief Says again what the registry holds for the names the panel registers.
    * @par Usage
    * @code
    *   diagnostics->refresh();
    * @endcode
    */
   void refresh();

   /**
    * @brief Returns whether this is the null-state panel.
    * @return `true` for the panel made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data;
   SafePointer<Data> mData;

   /// Puts the content in place as this one's child, once a handle owns it.
   void attach();

   /// Says what the registry holds for the names @p data's panel registers.
   static void describe(SafePointer<Data> data);

   /// Opens the file dialog over @p data's window, and loads what is chosen.
   static void choose(SafePointer<Data> data);

   /// Registers @p file's document for @p data's panel, and says so.
   static void loadInto(SafePointer<Data> data, File file);
};
} // namespace com::example::iconplayground

#endif
