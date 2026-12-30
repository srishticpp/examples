/*
 * The document as Markdown, beside it, with what saving as Markdown would leave out.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_MARKDOWNPANE_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_MARKDOWNPANE_HPP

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
 * @brief A live preview of the document as Markdown, under what Markdown
 *        would leave out, with an export that asks before it loses anything.
 *
 * @details The document is authoritative and Markdown is one format it can be
 * written in; the preview shows the conversion and never replaces the
 * document. Markdown has no fonts, sizes, colours, highlights, raised or
 * lowered text, or alignment, so the pane asks `MarkdownFormat::losses()` and
 * names each kind the document holds as a chip, gone when nothing would be
 * lost. Export Markdown writes a file through `MarkdownFormat::write()`, which
 * refuses to lose formatting: when it does, the pane names the losses and asks,
 * and only a yes writes the lossy file with `LossPolicy::ALLOW`. The editor's
 * window can hide the pane. A UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<MarkdownPane> pane = SafePointer<MarkdownPane>::create();
 *   pane->show(editor->document());
 *   pane->lossNotice();   // "Markdown leaves out ..." or ""
 * @endcode
 *
 * @since SCPP1.0
 */
class MarkdownPane final : public Container {
public:

   /**
    * @brief Creates the pane, empty.
    * @par Usage
    * @code
    *   SafePointer<MarkdownPane>::create();
    * @endcode
    */
   MarkdownPane();

   /**
    * @brief Creates the null-state pane.
    * @param value The null marker.
    */
   MarkdownPane(snull value);

   /// Destroys the pane.
   ~MarkdownPane() override;

   /**
    * @brief Shows @p document as Markdown, and what Markdown leaves out of it.
    * @param document The document.
    * @par Usage
    * @code
    *   pane->show(MarkdownFormat().read("# Notes"_s));
    * @endcode
    */
   void show(const RichTextDocument& document);

   /**
    * @brief Returns the notice shown above the Markdown.
    * @return What Markdown leaves out, in one sentence; empty when nothing.
    * @par Usage
    * @code
    *   pane->lossNotice().isEmpty();   // true for plain Markdown
    * @endcode
    */
   String lossNotice() const;

   /**
    * @brief Sets the window the export's dialogs open over.
    * @param owner The window; null-state to let it go.
    * @par Usage
    * @code
    *   pane->setOwner(shell->window());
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
