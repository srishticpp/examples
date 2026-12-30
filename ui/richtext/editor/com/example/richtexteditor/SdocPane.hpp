/*
 * The SrishtiDoc Source page: the XML a Srishti Document (.sdoc) keeps the document in.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_SDOCPANE_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_SDOCPANE_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/richtext/RichTextDocument.hpp"

namespace com::example::richtexteditor {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::richtext;
/// @endcond

/**
 * @brief The SrishtiDoc Source page: the document's own source, the `document.xml`
 *        and `styles.xml` a save to `.sdoc` writes.
 *
 * @details Read through `SrishtiDocumentFormat::documentXmlOf()` and
 * `stylesXmlOf()`, so it is what the file holds -- each picture named by its
 * `media/` path, its bytes kept apart -- and showing it writes nothing. The
 * view is read-only; Copy takes both parts as shown. A UI-thread object.
 *
 * @par Usage
 * @code
 *   SafePointer<SdocPane> source = SafePointer<SdocPane>::create();
 *   source->show(editor->document());
 * @endcode
 *
 * @since SCPP1.0
 */
class SdocPane final : public Container {
public:

   /**
    * @brief Creates the pane, showing nothing until `show()`.
    * @par Usage
    * @code
    *   SafePointer<SdocPane>::create();
    * @endcode
    */
   SdocPane();

   /**
    * @brief Creates the null-state pane.
    * @param value The null marker.
    */
   SdocPane(snull value);

   /// Destroys the pane.
   ~SdocPane() override;

   /**
    * @brief Shows the source a `.sdoc` file of @p document holds.
    * @param document The document.
    * @par Usage
    * @code
    *   source->show(RichTextDocument::fromPlainText("Hi"_s));
    * @endcode
    */
   void show(const RichTextDocument& document);

   /**
    * @brief Returns whether this is the null-state pane.
    * @return `true` for the pane made with `null`.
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
};
} // namespace com::example::richtexteditor

#endif
