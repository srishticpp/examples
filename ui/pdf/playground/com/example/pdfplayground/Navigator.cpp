// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/pdfplayground/Navigator.hpp"

#include "com/example/pdfplayground/BookmarkCell.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/richtext/RichTextLayout.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/pdf/PdfPage.hpp"
#include "com/srishticpp/pdf/PdfPages.hpp"
#include "com/srishticpp/pdf/PdfRectangle.hpp"
#include "com/srishticpp/pdf/navigation/outline/PdfOutline.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::pdfplayground {
using namespace com::srishticpp::pdf;
using namespace com::srishticpp::pdf::navigation::outline;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::layout;

struct Navigator::Data {
   SafePointer<TabView>                           dTabs;
   SafePointer<DefaultListModel<String> >         dPageModel;
   SafePointer<ListView<String> >                 dPages;
   SafePointer<DefaultTreeModel<PdfOutlineItem> > dOutlineModel;
   SafePointer<TreeView<PdfOutlineItem> >         dOutline;
   Function<void(sint)>                           dPageChosen;
   Function<void(PdfOutlineItem)>                 dBookmarkChosen;
   /// Set while the selection is moved from code, so the handlers hear only the reader's choices.
   sbool                                          dSettling     = false;
   sint                                           dBookmarks    = 0_si;
   sdouble                                        dOutlineWidth = 220.0_sd;
};

namespace {

using OutlineRow = TreeItem<PdfOutlineItem>;

/// What the list calls page @p index.
String pageName(const PdfPages& pages, sint index) {
   try {
      const PdfRectangle box = pages.get(index).mediaBox();

      return(String::format("Page {}   {:.0f} × {:.0f} pt"_s, index + 1_si, box.width(), box.height()));
   } catch (const Throwable&) {
      return(String::format("Page {}   (unreadable)"_s, index + 1_si));
   }
}

/// Puts @p items under @p parent, and theirs under them, counting them.
void addAll(DefaultTreeModel<PdfOutlineItem>& model, const PdfOutlineItem& parent, const Array<PdfOutlineItem>& items,
            sint depth, sint& count) {
   for (sint i = 0_si; i < items.length(); ++i) {
      const PdfOutlineItem& item = items[i];

      if (item.isNull() || model.contains(item)) {
         continue;   // a loop in the file's outline; the reader has it once
      }
      model.add(parent, item);
      ++count;
      if (depth < PdfOutline::MAXIMUM_DEPTH) {
         addAll(model, item, item.children(), depth + 1_si, count);
      }
   }
}
} // namespace

Navigator::Navigator() : mData(SafePointer<Data>::create()) {
   mData->dPageModel = SafePointer<DefaultListModel<String> >::create();
   mData->dPages     = SafePointer<ListView<String> >::create(
      SafePointer<ListModel<String> >(mData->dPageModel));
   mData->dOutlineModel = SafePointer<DefaultTreeModel<PdfOutlineItem> >::create(PdfOutlineItem::of("No document"_s));
   const WeakPointer<Data> weak(mData);
   const auto factory = []() {
                           return(SafePointer<ViewportCell<OutlineRow> >(SafePointer<BookmarkCell>::create()));
                        };
   const Function<SafePointer<ViewportCell<OutlineRow> >()> cells(factory);
   mData->dOutline = SafePointer<TreeView<PdfOutlineItem> >::create(
      SafePointer<TreeModel<PdfOutlineItem> >(mData->dOutlineModel), cells, 28.0_sd);
   mData->dOutline->listView()->virtualViewport()->setCellExtentProvider(Function<sdouble(sint)>([weak](sint row) {
         if (auto data = weak.lock()) {
            if (row >= 0_si && row < data->dOutline->visibleItemCount()) {
               const auto item = data->dOutline->visibleItemAt(row);
               return(Math::max(28.0_sd, BookmarkCell::layout(item, data->dOutlineWidth).height() + 8.0_sd));
            }
         }
         return(28.0_sd);
      }));
   mData->dOutline->setItemTextProvider(Function<String(PdfOutlineItem)>([](PdfOutlineItem item) {
         return(item.isNull() ? String::EMPTY : item.title());
      }));
   mData->dOutline->setItemTooltipProvider(Function<String(PdfOutlineItem)>([](PdfOutlineItem item) {
         return(item.isNull() ? String::EMPTY : item.title());
      }));
   mData->dTabs = SafePointer<TabView>::create(Array<Tab>::of(
                                                  Tab("bookmarks"_s, "Bookmarks"_s, mData->dOutline),
                                                  Tab("pages"_s, "Pages"_s, mData->dPages)));
   mData->dTabs->setReorderable(false);
   // Capture disclosure before ListView selects the row on pointer-down.
   const auto disclose = [weak](SafePointer<Event> value) {
                            auto       data    = weak.lock();
                            const auto pointer = Class::tryCast<PointerEvent>(value.getPointer());
                            if (!data || !pointer || pointer->button() != PointerButton::PRIMARY || !value->target()) {
                               return;
                            }
                            auto            rows     = data->dOutline->listView()->virtualViewport();
                            const auto      scroll   = data->dOutline->listView()->scrollView();
                            const auto      inWindow = value->target()->localToWindow(pointer->position());
                            const auto      viewport = scroll->viewportSize();
                            const Rectangle clip(0.0_sd, 0.0_sd, viewport.width(), viewport.height());
                            if (!clip.contains(scroll->windowToLocal(inWindow))) {
                               return;
                            }
                            const auto point = rows->windowToLocal(inWindow);
                            const sint row   = rows->indexAtPosition(point.y());
                            if (row < 0_si || row >= data->dOutline->visibleItemCount() ||
                                point.y() < rows->cellPosition(row) ||
                                point.y() >= rows->cellPosition(row) + rows->cellExtentAt(row)) {
                               return;
                            }
                            const auto    shown  = data->dOutline->visibleItemAt(row);
                            const sdouble indent = 8.0_sd + shown.depth() * 16.0_sd;
                            if (shown.isLeaf() || point.x() < indent || point.x() >= indent + 16.0_sd) {
                               return;
                            }
                            value->consume();
                            value->stopImmediatePropagation();
                            if (value->type() == EventType::POINTER_UP) {
                               data->dSettling = true;
                               data->dOutline->toggle(row);
                               data->dSettling = false;
                            }
                         };
   const Function<void(SafePointer<Event>)> disclosure(disclose);
   (void)mData->dOutline->addEventListener(EventType::POINTER_DOWN, disclosure, true);
   (void)mData->dOutline->addEventListener(EventType::POINTER_UP, disclosure, true);
   (void)mData->dOutline->addEventListener(EventType::POINTER_CLICK, disclosure, true);

   (void)mData->dPages->addEventListener(EventType::SELECTION_CHANGED, Function<void(SafePointer<Event>)>(
                                            [weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (!data || data->dSettling || data->dPageChosen.isNull()) {
            return;
         }
         const sint index = data->dPages->selectionModel().selectedIndex();

         if (index >= 0_si) {
            data->dPageChosen.apply(index);
         }
      }));
   (void)mData->dOutline->addEventListener(EventType::SELECTION_CHANGED, Function<void(SafePointer<Event>)>(
                                              [weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (!data || data->dSettling || data->dBookmarkChosen.isNull()) {
            return;
         }
         const Optional<PdfOutlineItem> chosen = data->dOutline->selectedItem();

         if (chosen.isPresent() && !chosen.get().equals(data->dOutlineModel->root())) {
            data->dBookmarkChosen.apply(chosen.get());
         }
      }));
   // A selected bookmark remains actionable after the reader scrolls elsewhere.
   (void)mData->dOutline->addEventListener(EventType::POINTER_UP, Function<void(SafePointer<Event>)>(
                                              [weak](SafePointer<Event> value) {
         auto data          = weak.lock();
         const auto pointer = Class::tryCast<PointerEvent>(value.getPointer());
         if (!data || pointer == null || pointer->button() != PointerButton::PRIMARY ||
             data->dBookmarkChosen.isNull() || !value->target()) {
            return;
         }
         auto viewport    = data->dOutline->listView()->virtualViewport();
         const auto point = viewport->windowToLocal(value->target()->localToWindow(pointer->position()));
         const sint row   = viewport->indexAtPosition(point.y());
         if (row < 0_si || row >= data->dOutline->visibleItemCount() ||
             row != data->dOutline->selectionModel().selectedIndex() ||
             point.y() < viewport->cellPosition(row) ||
             point.y() >= viewport->cellPosition(row) + viewport->cellExtentAt(row)) {
            return;
         }
         const auto shown     = data->dOutline->visibleItemAt(row);
         const sdouble indent = 8.0_sd + shown.depth() * 16.0_sd;
         if (!shown.isLeaf() && point.x() >= indent && point.x() < indent + 16.0_sd) {
            return;   // disclosure changes the tree, not the document position
         }
         const auto item = shown.item();
         if (!item.equals(data->dOutlineModel->root())) {
            data->dBookmarkChosen.apply(item);
         }
      }), true);
}

Navigator::Navigator(snull) : Container(null), mData(null) {
}

Navigator::~Navigator() = default;

void Navigator::setDocument(const PdfDocument& document, const String& title) {
   mData->dSettling  = true;
   mData->dBookmarks = 0_si;
   // The pages, named one by one: a page a damaged file cannot give is still listed.
   DynamicArray<String> names;
   PdfOutlineItem       root = PdfOutlineItem::of(document.isNull() ? "No document"_s :
                                                  title.isEmpty() ? "Bookmarks"_s : title);
   SafePointer<DefaultTreeModel<PdfOutlineItem> > model = SafePointer<DefaultTreeModel<PdfOutlineItem> >::create(root);

   if (!document.isNull()) {
      const PdfPages pages = document.pages();

      for (sint i = 0_si; i < pages.size(); ++i) {
         names.add(pageName(pages, i));
      }
      try {
         const Optional<PdfOutline> outline = PdfOutline::read(document);

         if (outline.isPresent()) {
            addAll(model.get(), root, outline.get().items(), 0_si, mData->dBookmarks);
         }
      } catch (const Throwable&) {
         // An outline the file cannot give: the tree shows the root alone.
      }
   }
   mData->dPageModel->setAll(names.releaseAsArray());
   mData->dOutlineModel = model;
   mData->dOutline->setModel(SafePointer<TreeModel<PdfOutlineItem> >(model));
   // The root open, and every item the file marks open: the rows grow as they are expanded.
   for (sint row = 0_si; row < mData->dOutline->visibleItemCount(); ++row) {
      const PdfOutlineItem item = mData->dOutline->visibleItemAt(row).item();

      if (row == 0_si || item.isOpen()) {
         mData->dOutline->expand(row);
      }
   }
   // An outline gets the full sidebar; page count must never squeeze it away.
   mData->dTabs->selectTab(mData->dBookmarks > 0_si ? 0_si : 1_si);
   mData->dSettling = false;
}

void Navigator::selectPage(sint index) {
   mData->dSettling = true;
   if (index >= 0_si && index < mData->dPageModel->size()) {
      mData->dPages->selectIndex(index);
      mData->dPages->scrollToIndex(index);
   } else {
      mData->dPages->clearSelection();
   }
   mData->dSettling = false;
}

sint Navigator::bookmarkCount() const {
   return(mData->dBookmarks);
}

void Navigator::setPageChosen(Function<void(sint)> handler) {
   mData->dPageChosen = handler;
}

void Navigator::setBookmarkChosen(Function<void(PdfOutlineItem)> handler) {
   mData->dBookmarkChosen = handler;
}

sbool Navigator::isNull() const {
   return(!mData || Container::isNull());
}

Size Navigator::onMeasure(Constraints constraints) {
   attach();
   return(mData->dTabs->measure(constraints));
}

void Navigator::onArrange(Rectangle localBounds) {
   attach();
   mData->dTabs->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
   const sdouble width = mData->dOutline->listView()->scrollView()->viewportSize().width();
   if (width > 0.0_sd && width != mData->dOutlineWidth) {
      mData->dOutlineWidth = width;
      mData->dOutline->listView()->virtualViewport()->invalidateExtents();
   }
}

void Navigator::attach() {
   // Added at the first layout rather than in the constructor: a container takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dTabs));
   }
}
} // namespace com::example::pdfplayground
