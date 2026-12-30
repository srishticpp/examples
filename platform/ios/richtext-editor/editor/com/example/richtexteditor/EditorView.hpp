/*
 * The editor's whole window content: the ribbon over the document, the Markdown pane beside it.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_EDITORVIEW_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_EDITORVIEW_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/richtext/RichTextDocument.hpp"
#include "com/srishticpp/ui/richtext/RichTextEditor.hpp"

namespace com::example::richtexteditor {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::richtext;
/// @endcond

/**
 * @brief The editor's window content: the Home, View, SrishtiDoc Source, Markdown
 *        Source and HTML Source tabs over one working area, and the status
 *        line's words.
 *
 * @details The `RichTextEditor` holds the document; everything else follows
 * it. Home shows the document to edit under the formatting ribbon, and View
 * the same document read-only, to select and copy. SrishtiDoc Source shows the XML a
 * Srishti Document keeps the document in -- its own source, every part of it
 * -- Markdown Source the document's Markdown, with what Markdown cannot hold,
 * and HTML Source the HTML a copy carries to other programs: each is written
 * afresh when its tab is chosen, and none edits the document. A change to the
 * document or the selection sets the ribbon and the status line again, and
 * after each ribbon action the focus goes back to the document, so typing
 * carries on where it was. Home is the tab it opens on. A UI-thread object, as
 * every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<EditorView> view = SafePointer<EditorView>::create(SampleDocument::create());
 *   view->showTab(EditorView::MARKDOWN_TAB);   // the document as Markdown
 * @endcode
 *
 * @since SCPP1.0
 */
class EditorView final : public Container {
public:

   /**
    * @brief Creates the view, editing @p document.
    * @param document The document it opens with.
    * @par Usage
    * @code
    *   SafePointer<EditorView>::create(MarkdownFormat().read("# Notes"_s));
    * @endcode
    */
   explicit EditorView(RichTextDocument document);

   /**
    * @brief Creates the null-state view.
    * @param value The null marker.
    */
   EditorView(snull value);

   /// Destroys the view.
   ~EditorView() override;

   /**
    * @brief Returns the editor the view is built around.
    * @return The editor.
    * @par Usage
    * @code
    *   view->editor()->toggleBold();
    * @endcode
    */
   SafePointer<RichTextEditor> editor() const;

   /// The Home tab's id: the formatting ribbon over the document.
   static const String HOME_TAB;

   /// The View tab's id: the document counted, over the document.
   static const String VIEW_TAB;

   /// The SrishtiDoc Source tab's id: the document's own source, as a .sdoc file holds it.
   static const String SDOC_TAB;

   /// The Markdown Source tab's id: the document as Markdown.
   static const String MARKDOWN_TAB;

   /// The HTML Source tab's id: the HTML a copy carries.
   static const String HTML_TAB;

   /**
    * @brief Chooses the tab @p id names, and shows its page under it.
    * @param id One of `HOME_TAB`, `VIEW_TAB`, `SDOC_TAB`, `MARKDOWN_TAB` and `HTML_TAB`; any other is ignored.
    * @par Usage
    * @code
    *   view->showTab(EditorView::HTML_TAB);
    * @endcode
    */
   void showTab(const String& id);

   /**
    * @brief Shows or hides the document outline beside the document: its
    *        headings, to see its shape and go to any part of it.
    * @param value `true` to show it.
    * @par Usage
    * @code
    *   view->setOutlineShown(true);
    * @endcode
    */
   void setOutlineShown(sbool value);

   /**
    * @brief Whether the document outline is shown.
    * @return `true` while it is beside the document.
    * @par Usage
    * @code
    *   view->isOutlineShown();   // false until shown
    * @endcode
    */
   sbool isOutlineShown() const;

   /**
    * @brief Shows the document as pages, as it prints, or as one column the window's width.
    * @param value `true` for pages.
    * @par Usage
    * @code
    *   view->setPageLayout(true);
    * @endcode
    */
   void setPageLayout(sbool value);

   /**
    * @brief Whether the document is shown as pages.
    * @return `true` in page layout.
    * @par Usage
    * @code
    *   view->isPageLayout();   // false until chosen
    * @endcode
    */
   sbool isPageLayout() const;

   /**
    * @brief Returns the status line's account of the caret and selection.
    * @return A label the window puts in its status line.
    * @par Usage
    * @code
    *   shell->addStatusItem(SafePointer<Component>(view->positionStatus()));
    * @endcode
    */
   SafePointer<Label> positionStatus() const;

   /**
    * @brief Returns the status line's word count.
    * @return A label the window puts at the trailing end of its status line.
    * @par Usage
    * @code
    *   shell->addTrailingStatusItem(SafePointer<Component>(view->wordStatus()));
    * @endcode
    */
   SafePointer<Label> wordStatus() const;

   /**
    * @brief Sets the window the colour dialogs open over and the focus returns within.
    * @param owner The window; null-state to let it go.
    * @par Usage
    * @code
    *   view->setOwner(shell->window());
    * @endcode
    */
   void setOwner(Window owner);

   /**
    * @brief Puts the focus in the document.
    * @par Usage
    * @code
    *   view->focusDocument();
    * @endcode
    */
   void focusDocument();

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

   /// Puts the content in place as this one's child, once a handle owns it.
   void attach();

   /// Sets the ribbon and the caret's place on the status line from the editor.
   static void follow(Data& data);

   /// Counts the document's words, paragraphs and characters again, for the status line and View.
   static void count(Data& data);

   /// As count(), on a thread of its own, the labels set back on the UI thread unless the document changed
   /// again meanwhile: a long document's words take longer to count than the window may stand still.
   static void countAside(WeakPointer<Data> weak);

   /// Puts the page for the tab at @p index under the tabs: the document, or a view of it written now.
   static void showPage(Data& data, sint index);

   /// Keeps the tabs' panels to a share of a view @p height tall, so a short view leaves the document room.
   static void fitPanels(Data& data, sdouble height);

   /// Puts the outline where Show outline and the view's width say: beside the document, over it as a drawer on a
   /// narrow view, or nowhere.
   static void placeOutline(Data& data);

   /// Shows the document as pages, or as one column: the editor's view, and how its scroll view scrolls across.
   static void showPages(Data& data, sbool pages);
};
} // namespace com::example::richtexteditor

#endif
