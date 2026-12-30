// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/richtexteditor/EditorView.hpp"

#include "com/example/richtexteditor/HtmlPane.hpp"
#include "com/example/richtexteditor/MarkdownPane.hpp"
#include "com/example/richtexteditor/OutlineDrawer.hpp"
#include "com/example/richtexteditor/OutlineScrim.hpp"
#include "com/example/richtexteditor/RibbonPanel.hpp"
#include "com/example/richtexteditor/SdocPane.hpp"
#include "com/example/richtexteditor/StyleReport.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::richtexteditor {
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::theme;

namespace {
/// Narrower than this -- a phone held upright -- the outline is a drawer over the document, not a panel beside it.
constexpr sdouble NARROW_WIDTH = 600.0_sd;
} // namespace

struct EditorView::Data {
   SafePointer<RichTextEditor>      dEditor;
   SafePointer<RichTextToolbar>     dRibbon{ null };
   SafePointer<ScrollView>          dDocument;
   /// The document's page: the outline of its headings, when shown, beside the document.
   SafePointer<Row>                 dDocumentPage;
   /// The page under the tabs: the document's page, and over it on a narrow window the outline as a drawer.
   SafePointer<Stack>               dDocumentArea;
   SafePointer<OutlineDrawer>       dDrawer;
   SafePointer<OutlineScrim>        dScrim{ null };
   /// Whether the view was last measured narrower than NARROW_WIDTH, where the outline is a drawer.
   sbool                            dNarrow = false;
   SafePointer<RichTextOutlineView> dOutline;
   SafePointer<CheckBox>            dOutlineShown;
   /// Pages, as the document prints, or one column.
   SafePointer<CheckBox>            dPageLayout;
   SafePointer<MarkdownPane>        dMarkdown;
   SafePointer<SdocPane>            dSdoc;
   SafePointer<HtmlPane>            dHtml;
   SafePointer<Column>              dColumn;
   SafePointer<TabView>             dTabs;
   /// The tabs' panels, each kept to a share of the view's height.
   Array<SafePointer<RibbonPanel> > dPanels;
   SafePointer<Label>               dStatistics;
   SafePointer<Label>               dPosition;
   SafePointer<Label>               dWords;
   /// The counts' next update, made once typing pauses rather than at every keystroke: counting the words of a
   /// long document takes longer than a keystroke may.
   ScheduledTask                    dCounting{ null };
   /// Which change the counts in progress are of: a count finished after a newer change is not shown.
   sint                             dCountGeneration = 0_si;
   /// The page under the tabs now: the document's scroll view or one of the two views of it.
   SafePointer<Component>           dPage{ null };
   Window                           dOwner{ null };
};

const String EditorView::HOME_TAB("home");
namespace {
/// How long the document stays unchanged before its counts are taken again.
constexpr slong COUNT_PAUSE_MILLIS = 300_sl;
} // namespace

const String EditorView::VIEW_TAB("view");
const String EditorView::SDOC_TAB("sdoc");
const String EditorView::MARKDOWN_TAB("markdown");
const String EditorView::HTML_TAB("html");

namespace {
/// A tab's panel: @p text, secondary, at the top of it as the Home tab's controls are.
SafePointer<RibbonPanel> notePanel(const String& text, const String& more) {
   SafePointer<Label> note = SafePointer<Label>::create(text);

   note->setSecondary(true);
   note->setTooltip(more);
   note->setLayoutParameters(note->layoutParameters().withAlignment(LayoutParameters::Alignment::START,
                                                                    LayoutParameters::Alignment::START));
   return(SafePointer<RibbonPanel>::create(SafePointer<Component>(note)));
}

/// @p page, made to take the room under the tabs.
template<typename T>
SafePointer<T> growing(SafePointer<T> page) {
   page->setLayoutParameters(page->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   return(page);
}
} // namespace

EditorView::EditorView(RichTextDocument document) : mData(SafePointer<Data>::create()) {
   document.requireNonNull("document");
   mData->dEditor = SafePointer<RichTextEditor>::create(document);
   // A document editor: Tab in a list steps its items in a level, as a word processor's does.
   mData->dEditor->setTabIndentsLists(true);
   mData->dDocument = growing(SafePointer<ScrollView>::create(SafePointer<Component>(mData->dEditor)));
   mData->dDocument->setHorizontalPolicy(ScrollBarPolicy::NEVER);
   // The framework's document outline, following the editor and going to a heading when one is chosen.
   mData->dOutline = SafePointer<RichTextOutlineView>::create();
   mData->dOutline->setEditor(mData->dEditor);
   mData->dDocumentPage = growing(SafePointer<Row>::create(8.0_sd));
   mData->dDocumentPage->addChild(SafePointer<Component>(mData->dDocument));
   mData->dDocumentArea = growing(SafePointer<Stack>::create());
   mData->dDocumentArea->addChild(SafePointer<Component>(mData->dDocumentPage));
   mData->dDrawer = SafePointer<OutlineDrawer>::create();
   mData->dDrawer->setLayoutParameters(mData->dDrawer->layoutParameters().withAlignment(
                                          LayoutParameters::Alignment::START, LayoutParameters::Alignment::STRETCH));
   mData->dMarkdown = growing(SafePointer<MarkdownPane>::create());
   mData->dSdoc     = growing(SafePointer<SdocPane>::create());
   mData->dHtml     = growing(SafePointer<HtmlPane>::create());
   mData->dPosition = SafePointer<Label>::create(String::EMPTY);
   mData->dWords    = SafePointer<Label>::create(String::EMPTY);
   const WeakPointer<Data> weak(mData);

   // A tap beside the drawer closes it, as unticking Show outline does.
   mData->dScrim = SafePointer<OutlineScrim>::create(Function<void()>([weak]() {
         if (SafePointer<Data> data = weak.lock()) {
            data->dOutlineShown->setSelected(false); // its change takes the outline away
            placeOutline(data.get());
         }
      }));

   // The framework's formatting toolbar with every item: it acts on the editor
   // through its public operations and shows what the selection holds.
   mData->dRibbon = SafePointer<RichTextToolbar>::create(RichTextToolbarPreset::FULL);
   mData->dRibbon->setEditor(mData->dEditor);
   // Every item in sight, over a second row only where the window is too narrow for one.
   mData->dRibbon->setWrapping(true);
   // The counts follow the document and nothing else: a caret that moves
   // changes none of them, and counting a long document is not free.
   (void)mData->dEditor->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                             [weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            follow(data.get());
            // Counted once the changes pause: the previous request, if it has not run, is dropped.
            if (!data->dCounting.isNull()) {
               (void)data->dCounting.cancel();
            }
            data->dCounting = EventQueue::current().schedule(Function<void()>([weak]() {
               if (SafePointer<Data> held = weak.lock()) {
                  held->dCounting = ScheduledTask(null);
                  countAside(weak);
               }
            }), Duration::ofMillis(COUNT_PAUSE_MILLIS));
         }
      }));
   (void)mData->dEditor->addEventListener(EventType::SELECTION_CHANGED, Function<void(SafePointer<Event>)>(
                                             [weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            follow(data.get());
            // A heading chosen in the drawer: the drawer has done its work, and closes to show the document
            // there. Nothing else moves the caret while it is open -- the dimmed document takes no touch.
            if (data->dNarrow && data->dOutlineShown->isSelected()) {
               data->dOutlineShown->setSelected(false);
               placeOutline(data.get());
            }
         }
      }));

   // View: the document counted.
   mData->dStatistics = SafePointer<Label>::create(String::EMPTY);
   mData->dStatistics->setSecondary(true);
   mData->dStatistics->setLayoutParameters(   // centred on the row's checkboxes
      mData->dStatistics->layoutParameters().withAlignment(LayoutParameters::Alignment::START,
                                                           LayoutParameters::Alignment::CENTER));
   // Each tab's page on a panel under the strip, every panel as tall as the
   // tallest, so changing tab does not move what is under them.
   SafePointer<RibbonPanel> homePanel = SafePointer<RibbonPanel>::create(SafePointer<Component>(mData->dRibbon));
   // View reads the document and does not change it: the editor is read-only
   // while this tab is chosen, and Home edits it again. One row, as compact
   // as Home's: the two choices, the counts, and a word on what the tab is.
   SafePointer<Label> reading = SafePointer<Label>::create("Read-only: Home edits"_s);
   // Wrapping onto a second line where a phone has no room for the counts and the note beside the choices.
   SafePointer<WrapLayout> viewColumn = SafePointer<WrapLayout>::create(18.0_sd, 6.0_sd);

   reading->setSecondary(true);
   reading->setTooltip("Reading view: select and copy the document; Home edits it."_s);

   mData->dOutlineShown = SafePointer<CheckBox>::create("Show outline"_s);
   (void)mData->dOutlineShown->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                                   [weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            placeOutline(data.get());
         }
      }));
   viewColumn->addChild(SafePointer<Component>(mData->dOutlineShown));
   mData->dPageLayout = SafePointer<CheckBox>::create("Page layout"_s);
   (void)mData->dPageLayout->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                                 [weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            showPages(data.get(), data->dPageLayout->isSelected());
         }
      }));
   viewColumn->addChild(SafePointer<Component>(mData->dPageLayout));
   viewColumn->addChild(SafePointer<Component>(mData->dStatistics));
   viewColumn->addChild(SafePointer<Component>(reading));
   viewColumn->setLayoutParameters(viewColumn->layoutParameters().withAlignment(
                                      LayoutParameters::Alignment::START, LayoutParameters::Alignment::START));
   SafePointer<RibbonPanel> viewPanel = SafePointer<RibbonPanel>::create(SafePointer<Component>(viewColumn));
   // A line each, so every panel is one row tall: the longer word on what the tab shows is its tooltip.
   SafePointer<RibbonPanel> sdocPanel = notePanel(
      "The document's own source: the XML of its .sdoc file."_s,
      "The document's own source: the XML a Srishti Document (.sdoc) keeps it in, every part of it, its pictures "
      "kept beside it. The document itself is unchanged."_s);
   SafePointer<RibbonPanel> markdownPanel = notePanel(
      "The document as Markdown, and what Markdown cannot hold."_s,
      "The document as Markdown, as Export Markdown saves it, and the formatting Markdown cannot hold. "
      "The document itself is unchanged."_s);
   SafePointer<RibbonPanel> htmlPanel = notePanel(
      "The document as HTML, as Copy puts it on the clipboard."_s,
      "The document as HTML: what Copy puts on the clipboard for Google Docs, Word, a mail program or a "
      "browser. The document itself is unchanged."_s);
   const Array<SafePointer<RibbonPanel> > panels = Array<SafePointer<RibbonPanel> >::of(
      homePanel, viewPanel, sdocPanel, markdownPanel, htmlPanel);

   mData->dPanels = panels;

   for (sint i = 0_si; i < panels.length(); ++i) {
      SafePointer<RibbonPanel> panel = panels[i];

      for (sint k = 0_si; k < panels.length(); ++k) {
         if (k != i) {
            panel->matchHeightOf(panels[k]);
         }
      }
   }
   mData->dTabs = SafePointer<TabView>::create(Array<Tab>::of(
                                                  Tab(HOME_TAB, "Home"_s, SafePointer<Component>(homePanel)),
                                                  Tab(VIEW_TAB, "View"_s, SafePointer<Component>(viewPanel)),
                                                  Tab(SDOC_TAB, "SrishtiDoc Source"_s,
                                                      SafePointer<Component>(sdocPanel)),
                                                  Tab(MARKDOWN_TAB, "Markdown Source"_s,
                                                      SafePointer<Component>(markdownPanel)),
                                                  Tab(HTML_TAB, "HTML Source"_s, SafePointer<Component>(htmlPanel))));
   (void)mData->dTabs->addEventListener(EventType::SELECTION_CHANGED, Function<void(SafePointer<Event>)>(
                                           [weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            showPage(data.get(), data->dTabs->selectedIndex());
         }
      }));

   mData->dColumn = SafePointer<Column>::create(12.0_sd);
   mData->dColumn->addChild(SafePointer<Component>(mData->dTabs));
   showPage(mData.get(), 0_si);   // Home, over the document
   follow(mData.get());
   count(mData.get());
}

EditorView::EditorView(snull) : Container(null), mData(null) {
}

EditorView::~EditorView() = default;

SafePointer<RichTextEditor> EditorView::editor() const {
   return(mData->dEditor);
}

void EditorView::showTab(const String& id) {
   const Array<String> ids = Array<String>::of(HOME_TAB, VIEW_TAB, SDOC_TAB, MARKDOWN_TAB, HTML_TAB);

   for (sint i = 0_si; i < ids.length(); ++i) {
      if (ids[i].equals(id)) {
         mData->dTabs->selectTab(i);
         showPage(mData.get(), i);   // whether or not the tab strip tells of a tab already chosen
         return;
      }
   }
}

void EditorView::showPage(Data& data, sint index) {
   // Home and View over the document -- View reading it only -- and each
   // source of it written now, from the document as it is.
   SafePointer<Component> page(SafePointer<Component>(data.dDocumentArea));

   data.dEditor->setEditable(index != 1_si);

   if (index == 2_si) {
      data.dSdoc->show(data.dEditor->document());
      page = SafePointer<Component>(data.dSdoc);
   } else if (index == 3_si) {
      data.dMarkdown->show(data.dEditor->document());
      page = SafePointer<Component>(data.dMarkdown);
   } else if (index == 4_si) {
      data.dHtml->show(data.dEditor->document());
      page = SafePointer<Component>(data.dHtml);
   }
   if (data.dPage.getPointer() == page.getPointer()) {
      return;
   }
   if (data.dPage) {
      (void)data.dColumn->removeChild(data.dPage);
   }
   data.dPage = page;
   data.dColumn->addChild(page);
}

void EditorView::setOutlineShown(sbool value) {
   if (mData->dOutlineShown->isSelected() != value) {
      mData->dOutlineShown->setSelected(value);   // its change shows or hides the outline
   }
   placeOutline(mData.get());
}

sbool EditorView::isOutlineShown() const {
   return(mData->dOutlineShown->isSelected());
}

void EditorView::setPageLayout(sbool value) {
   if (mData->dPageLayout->isSelected() != value) {
      mData->dPageLayout->setSelected(value);   // its change sets the editor's view
   }
   showPages(mData.get(), value);
}

sbool EditorView::isPageLayout() const {
   return(mData->dPageLayout->isSelected());
}

void EditorView::placeOutline(Data& data) {
   const sbool            shown    = data.dOutlineShown->isSelected();
   const sbool            beside   = shown && !data.dNarrow;
   const sbool            over     = shown && data.dNarrow;
   const sbool            isBeside = data.dDocumentPage->childCount() > 1_si;
   const sbool            isOver   = data.dDrawer->childCount() > 0_si;
   SafePointer<Component> outline(SafePointer<Component>(data.dOutline));

   // The drawer is put over the document before the outline goes into it, and taken away only after the outline
   // has left it: the outline moves between the two with moveChild(), never through "no parent", so a heading
   // chosen in it keeps the keyboard when the window narrows or widens. Both are in one tree, the document area.
   if (over && !isOver) {
      data.dDocumentArea->addChild(SafePointer<Component>(data.dScrim));
      data.dDocumentArea->addChild(SafePointer<Component>(data.dDrawer));
   }
   if (beside && !isBeside) {
      if (isOver) {
         data.dDocumentPage->moveChild(outline, 0_si);   // from the drawer, back beside the document
      } else {
         data.dDocumentPage->addChild(0_si, outline);
      }
   }
   if (over && !isOver) {
      if (isBeside) {
         data.dDrawer->moveChild(outline, 0_si);         // from beside the document, into the drawer
      } else {
         data.dDrawer->addChild(outline);
      }
   }
   // Hidden: the outline leaves wherever it was.
   if (!shown && outline->parent()) {
      (void)outline->parent()->removeChild(outline);
   }
   if (isOver && !over) {
      (void)data.dDocumentArea->removeChild(SafePointer<Component>(data.dDrawer));
      (void)data.dDocumentArea->removeChild(SafePointer<Component>(data.dScrim));
   }
}

void EditorView::showPages(Data& data, sbool pages) {
   data.dEditor->setPageView(pages);
   // Pages a pinch zooms past the view's width scroll across; a column wraps at the view's width and never does.
   data.dDocument->setHorizontalPolicy(pages ? ScrollBarPolicy::AS_NEEDED : ScrollBarPolicy::NEVER);
   follow(data);
}

SafePointer<Label> EditorView::positionStatus() const {
   return(mData->dPosition);
}

SafePointer<Label> EditorView::wordStatus() const {
   return(mData->dWords);
}

void EditorView::setOwner(Window owner) {
   mData->dOwner = owner;
   mData->dMarkdown->setOwner(owner);
   mData->dHtml->setOwner(owner);
}

void EditorView::focusDocument() {
   if (!mData->dOwner.isNull()) {
      (void)mData->dOwner.focusManager().requestFocus(SafePointer<Component>(mData->dEditor));
   }
}

sbool EditorView::isNull() const {
   return(!mData || Container::isNull());
}

Size EditorView::onMeasure(Constraints constraints) {
   attach();
   // A phone held upright, or a window made that narrow: the outline moves over the document, and back beside it.
   const sbool narrow = constraints.hasBoundedWidth() && constraints.maximumWidth() < NARROW_WIDTH;

   if (narrow != mData->dNarrow) {
      mData->dNarrow = narrow;
      placeOutline(mData.get());
   }
   return(mData->dColumn->measure(constraints));
}

void EditorView::onArrange(Rectangle localBounds) {
   attach();
   // The height the view is given, not one it was measured against: told two,
   // the panels would be laid out again at every frame. Only while a keyboard
   // stands over the window: without one a phone has room for the whole
   // ribbon, and the panels keep every row of their controls.
   const sbool keyboardUp = !mData->dOwner.isNull() && mData->dOwner.keyboardInsets().bottom() > 0.0_sd;

   fitPanels(mData.get(), keyboardUp ? localBounds.height() : -1.0_sd);
   (void)mData->dColumn->measure(Constraints::tight(localBounds.size()));
   mData->dColumn->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void EditorView::fitPanels(Data& data, sdouble height) {
   for (sint i = 0_si; i < data.dPanels.length(); ++i) {
      data.dPanels[i]->fitWithin(height);
   }
}

void EditorView::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dColumn));
   }
}

void EditorView::follow(Data& data) {
   const RichTextDocument document = data.dEditor->document();
   const String           mixed    = StyleReport::mixed(data.dEditor->selectionStyle());
   const String           position = StyleReport::position(document, data.dEditor->selectionRange());

   // In page layout, the page the caret is on among the pages there are, as a word processor says it: the
   // paragraph and character are a continuous view's, where there are no pages to place the caret by.
   const String placed = data.dEditor->isPageView() ?
                         String::format("Page {} of {}"_s, data.dEditor->currentPage(), data.dEditor->pageCount()) :
                         position;

   data.dRibbon->synchronize();
   data.dPosition->setText(mixed.isEmpty() ? placed : String::format("{}  |  {}"_s, placed, mixed));
}

void EditorView::countAside(WeakPointer<Data> weak) {
   SafePointer<Data> data = weak.lock();

   if (!data) {
      return;
   }
   // The document is a value no edit changes, so another thread may read it; the labels are set back on this
   // one, and only for the change still current.
   const RichTextDocument document   = data->dEditor->document();
   const sint             generation = ++data->dCountGeneration;
   EventQueue             queue      = EventQueue::current();
   SafePointer<Thread>    counter    = Thread::of([weak, document, generation, queue]() mutable {
         const String words      = StyleReport::words(document);
         const String statistics = StyleReport::statistics(document, words);

         try {
            queue.invokeLater(Function<void()>([weak, generation, words, statistics]() {
               SafePointer<Data> held = weak.lock();

               if (held && held->dCountGeneration == generation) {
                  held->dWords->setText(words);
                  held->dStatistics->setText(statistics);
               }
            }));
         } catch (const IllegalStateException&) {
            // The application is closing: there is nothing left to show the counts on.
         }
      });

   counter->setDaemon(true);   // a count still running at exit is not worth waiting for
   counter->start();
   counter->detach();
}

void EditorView::count(Data& data) {
   const RichTextDocument document = data.dEditor->document();
   // Counted once for both labels: a long document's words take a while to find.
   const String words = StyleReport::words(document);

   data.dWords->setText(words);
   data.dStatistics->setText(StyleReport::statistics(document, words));
}
} // namespace com::example::richtexteditor
