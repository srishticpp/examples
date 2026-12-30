/*
 * The playground's whole window content: the tabs over the navigator and the page or its reports.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PDFPLAYGROUND_PLAYGROUNDVIEW_HPP
#define COM_EXAMPLE_PDFPLAYGROUND_PLAYGROUNDVIEW_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/pdf/PdfDocument.hpp"
#include "com/srishticpp/pdf/navigation/outline/PdfOutlineItem.hpp"
#include "com/srishticpp/pdf/text/PdfTextPage.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"

namespace com::example::pdfplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;
using com::srishticpp::pdf::PdfDocument;
using com::srishticpp::pdf::navigation::outline::PdfOutlineItem;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::geometry::Constraints;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
/// @endcond

/**
 * @brief The playground's window content: six tabs over one working area,
 *        with the document's pages and bookmarks beside it.
 *
 * @details The `PdfDocument` is the model; everything else is read from it
 * for the page chosen. Page draws the page from its extracted words and its
 * annotations, with a zoom and switches for what is drawn. Text shows the
 * page's text as `PdfDocumentTextExtractor` groups it, Content Stream its
 * operations one to a line, Objects the dictionaries behind it, Annotations
 * its annotations and the document's form fields, and Document the file's
 * own facts and the page's. Each report is written when its tab or page is
 * chosen, from the document as it is; a page's text is extracted once and
 * kept. Choosing a page in the navigator, a bookmark, or Next and Previous
 * shows that page in whichever tab is open. Page is the tab it opens on. A
 * UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<PlaygroundView> view = SafePointer<PlaygroundView>::create();
 *   view->setDocument(PdfDocument::load(bytes), "guide.pdf"_s, bytes.length());
 *   view->showTab(PlaygroundView::CONTENT_TAB);   // the first page's operations
 * @endcode
 *
 * @since SCPP1.0
 */
class PlaygroundView final : public Container {
public:

   /// The Page tab's id: the page drawn from its words and annotations.
   static const String PAGE_TAB;

   /// The Text tab's id: the page's extracted text.
   static const String TEXT_TAB;

   /// The Content Stream tab's id: the page's operations.
   static const String CONTENT_TAB;

   /// The Objects tab's id: the dictionaries behind the page.
   static const String OBJECTS_TAB;

   /// The Annotations tab's id: the page's annotations and the form's fields.
   static const String ANNOTATIONS_TAB;

   /// The Document tab's id: the file's facts and the page's.
   static const String DOCUMENT_TAB;

   /**
    * @brief Creates the view, showing no document.
    * @par Usage
    * @code
    *   SafePointer<PlaygroundView> view = SafePointer<PlaygroundView>::create();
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

   /** Commits visible form input before an explicit save.
    * @par Usage
    * @code
    * view->commitFormFields();   // the next save includes pending input
    * @endcode
    */
   void commitFormFields();

   /** Hands encoded bytes to the page viewer, which parses them on a worker and draws when ready.
    * @param bytes The file.
    * @param password Its password, or empty.
    * @param finished Runs on the UI thread once the viewer has the pages, or has said it cannot.
    * @par Usage
    * @code
    * view->loadPages(bytes, String::EMPTY, Function<void()>([]() {
    *    // the pages are showing: time to read what the tabs need
    * }));
    * @endcode
    */
   void loadPages(Array<subyte> bytes, String password, Function<void()> finished);

   /** Writes the document as it stands to @p file, and records that it was saved.
    * @param file Where.
    * @return How many bytes were written.
    * @par Usage
    * @code
    * view->saveTo(File("copy.pdf"_s));
    * @endcode
    */
   slong saveTo(File file);

   /**
    * @brief Shows @p document from its first page, in the tab that is open.
    * @param document The document; null-state empties the view.
    * @param origin Where it came from, for the Document tab: a path, or words.
    * @param source Bytes for the page viewer; null-state when `loadPages()` already gave it them.
    * @param byteCount How many bytes the file is.
    * @par Usage
    * @code
    *   view->setDocument(PdfDocument::load(bytes), file.getAbsolutePath(), bytes.length());
    * @endcode
    */
   void setDocument(PdfDocument document, String origin, slong byteCount,
                    Array<subyte> source = Array<subyte>(null));

   /**
    * @brief The document shown.
    * @return The document; null-state when none is open.
    * @par Usage
    * @code
    *   view->document().pages().size();
    * @endcode
    */
   PdfDocument document() const;

   /**
    * @brief The document as it stands, read again now if an edit has left `document()` behind.
    * @return The document; null-state when none is open.
    * @par Usage
    * @code
    *   view->currentDocument().findInfo();   // says what the last edit wrote
    * @endcode
    */
   PdfDocument currentDocument();

   /**
    * @brief The page shown, from 0.
    * @return The index; -1 with no document.
    */
   sint pageIndex() const;

   /**
    * @brief How many pages the document has.
    * @return The count; 0 with no document.
    */
   sint pageCount() const;

   /**
    * @brief Shows page @p index in the open tab and selects it in the navigator.
    * @param index The page, from 0; one the document has not is ignored.
    * @par Usage
    * @code
    *   view->showPage(2_si);
    * @endcode
    */
   void showPage(sint index);

   /**
    * @brief Shows the page after the one shown, if there is one.
    * @par Usage
    * @code
    *   view->nextPage();   // from the last page, nothing changes
    * @endcode
    */
   void nextPage();

   /**
    * @brief Shows the page before the one shown, if there is one.
    * @par Usage
    * @code
    *   view->previousPage();   // from the first page, nothing changes
    * @endcode
    */
   void previousPage();

   /**
    * @brief Shows the page a bookmark points at.
    * @param bookmark The bookmark; one with no page destination is reported in the notice and changes nothing.
    * @par Usage
    * @code
    *   view->goTo(PdfOutline::read(document).get().items()[0_si]);
    * @endcode
    */
   void goTo(const PdfOutlineItem& bookmark);

   /**
    * @brief Chooses the tab @p id names, and shows the page's view under it.
    * @param id One of the tab ids; any other is ignored.
    * @par Usage
    * @code
    *   view->showTab(PlaygroundView::OBJECTS_TAB);
    * @endcode
    */
   void showTab(const String& id);

   /**
    * @brief Draws the page a quarter larger, up to the pane's largest zoom.
    * @par Usage
    * @code
    *   view->zoomIn();   // 100% becomes 125%
    * @endcode
    */
   void zoomIn();

   /**
    * @brief Draws the page a fifth smaller, down to the pane's smallest zoom.
    * @par Usage
    * @code
    *   view->zoomOut();   // 125% becomes 100%
    * @endcode
    */
   void zoomOut();

   /**
    * @brief Draws the page as wide as the room beside the navigator.
    * @details Nothing changes before the view is laid out, since the room is not known.
    * @par Usage
    * @code
    *   view->fitWidth();
    * @endcode
    */
   void fitWidth();

   /**
    * @brief Whether the document was edited since it was shown or last saved.
    * @return `true` after an edit, until `markSaved()` or a new document.
    */
   sbool isModified() const;

   /**
    * @brief Records that the document was written out as it is.
    * @par Usage
    * @code
    *   Files::write(file, bytes);
    *   view->markSaved();
    *   view->isModified();   // false
    * @endcode
    */
   void markSaved();

   /**
    * @brief Turns the page shown by quarter turns, clockwise for a positive count.
    * @param quarterTurns How many; negative turns anticlockwise. Nothing with no document.
    * @par Usage
    * @code
    *   view->rotatePage(1_si);   // the page's /Rotate grows by 90
    * @endcode
    */
   void rotatePage(sint quarterTurns);

   /**
    * @brief Removes the page shown and shows the one now at its index, or the last.
    * @throws IllegalStateException if it is the document's only page.
    * @par Usage
    * @code
    *   view->removePage();
    * @endcode
    */
   void removePage();

   /**
    * @brief Adds a sticky note to the page shown, where the reader last clicked.
    * @details With no click on this page yet, the note goes near the page's
    *          top left corner. The Page tab draws it at once, selected.
    * @param text The note's contents.
    * @par Usage
    * @code
    *   view->addNote("Check this figure"_s);
    * @endcode
    */
   void addNote(const String& text);

   /**
    * @brief The annotation selected on the Page tab, among the page's.
    * @return Its index in `PdfPage::annotations()`; -1 for none.
    */
   sint selectedAnnotation() const;

   /**
    * @brief Removes the annotation selected on the Page tab; nothing when none is.
    * @par Usage
    * @code
    *   if (view->selectedAnnotation() >= 0_si) {
    *      view->removeSelectedAnnotation();
    *   }
    * @endcode
    */
   void removeSelectedAnnotation();

   /**
    * @brief Writes the document's title, author, subject and keywords.
    * @details An empty value removes the entry. The navigator's root takes the new title.
    * @param title    The title.
    * @param author   The author.
    * @param subject  The subject.
    * @param keywords The keywords, as one string.
    * @par Usage
    * @code
    *   view->setInformation("Revised"_s, "A. Reader"_s, String::EMPTY, String::EMPTY);
    * @endcode
    */
   void setInformation(const String& title, const String& author, const String& subject,
                       const String& keywords);

   /**
    * @brief Returns the status line's account of the page: its number and size.
    * @return A label the window puts in its status line.
    * @par Usage
    * @code
    *   shell->addStatusItem(SafePointer<Component>(view->pageStatus()));
    * @endcode
    */
   SafePointer<Label> pageStatus() const;

   /**
    * @brief Returns the view's notice: what last could not be read, if anything.
    * @return A label the window puts at the trailing end of its status line.
    */
   SafePointer<Label> notice() const;

   /**
    * @brief Sets the window the view belongs to, let go when it asks to close.
    * @param owner The window; null-state to let it go.
    * @par Usage
    * @code
    *   view->setOwner(shell->window());
    * @endcode
    */
   void setOwner(Window owner);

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
   /// Reads the viewer's bytes again off the UI thread, then shows what the tabs and navigator describe.
   static void readAgain(const WeakPointer<Data>& weak);

   SafePointer<Data> mData;

   /// Puts the content in place as this one's child, once a handle owns it.
   void attach();

   /// Writes the open tab's view of the page shown, from the document as it is.
   static void refresh(Data& data);

   /// Reads the navigator's pages and bookmarks again and forgets the extracted text, for a new or edited document.
   static void reload(Data& data);

   /// Puts @p component in the working area, in place of what was there.
   static void show(Data& data, SafePointer<com::srishticpp::ui::Component> component);

   /// Takes the zoom from the slider to the pane and the label.
   static void applyZoom(Data& data);

   /// The page's text, extracted the first time it is asked for; empty when the page refuses, the notice saying so.
   static com::srishticpp::pdf::text::PdfTextPage textOf(Data& data, sint index);

   static void showPage(Data& data, sint index);
   static void goTo(Data& data, const PdfOutlineItem& bookmark);
   static void fitWidth(Data& data);
};
} // namespace com::example::pdfplayground

#endif
