/*
 * The HTML Source page: the HTML a copy of the document carries to other programs.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_HTMLPANE_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_HTMLPANE_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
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
 * @brief The HTML Source page: what a copy of the whole document puts on the
 *        clipboard for Google Docs, Word, a mail program or a browser.
 *
 * @details Read through `RichTextEditor::clipboardHtmlOf()`, so it is the
 * markup a paste elsewhere reads -- a formula as a picture holding its LaTeX
 * and MathML, a checklist's box as a character -- and showing it copies
 * nothing. An embedded picture's base64 is shortened in the view, as the
 * Markdown page shortens it; Copy and Export take the HTML whole, Export as a
 * page a browser opens with its pictures inside it. A UI-thread object.
 *
 * @par Usage
 * @code
 *   SafePointer<HtmlPane> html = SafePointer<HtmlPane>::create();
 *   html->show(editor->document());
 * @endcode
 *
 * @since SCPP1.0
 */
class HtmlPane final : public Container {
public:

   /**
    * @brief Creates the pane, showing nothing until `show()`.
    * @par Usage
    * @code
    *   SafePointer<HtmlPane>::create();
    * @endcode
    */
   HtmlPane();

   /**
    * @brief Creates the null-state pane.
    * @param value The null marker.
    */
   HtmlPane(snull value);

   /// Destroys the pane.
   ~HtmlPane() override;

   /**
    * @brief Shows the HTML a copy of @p document carries.
    * @param document The document.
    * @par Usage
    * @code
    *   html->show(RichTextDocument::fromPlainText("Hi"_s));
    * @endcode
    */
   void show(const RichTextDocument& document);

   /**
    * @brief Sets the window the export dialog opens over.
    * @param owner The window; null-state to let it go.
    * @par Usage
    * @code
    *   html->setOwner(shell->window());
    * @endcode
    */
   void setOwner(Window owner);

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
