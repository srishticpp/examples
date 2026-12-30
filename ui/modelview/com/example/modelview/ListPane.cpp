// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/modelview/ListPane.hpp"

#include "com/example/modelview/SampleStaff.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::modelview {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace {
/** Whether @p rows holds @p row. */
sbool holds(const Array<sint>& rows, sint row) {
   for (const sint at : rows) {
      if (at == row) {
         return(true);
      }
   }
   return(false);
}

/**
 * Moves @p rows of @p names, in their order, in front of the first name at or after @p before that is not
 * among them -- what a list's move handler is asked for -- one name at a time through `DefaultListModel::move`.
 */
void moveBlock(SafePointer<DefaultListModel<String> > names, const Array<sint>& rows, sint before) {
   sint anchor = before;

   while (anchor < names->size() && holds(rows, anchor)) {
      ++anchor;
   }
   DynamicArray<String> wanted;
   DynamicArray<String> carried;

   for (sint i = 0_si; i < names->size(); ++i) {
      if (holds(rows, i)) {
         carried.add(names->get(i));
      }
   }
   for (sint i = 0_si; i < names->size(); ++i) {
      if (i == anchor) {
         wanted.addAll(carried);
      }
      if (!holds(rows, i)) {
         wanted.add(names->get(i));
      }
   }
   if (anchor >= names->size()) {
      wanted.addAll(carried);
   }
   for (sint i = 0_si; i < wanted.size(); ++i) {
      const sint at = names->indexOf(wanted[i]);

      if (at != i) {
         names->move(at, 1_si, i);
      }
   }
}
} // namespace

SafePointer<Component> ListPane::make(EventLog log) {
   DynamicArray<String> people;

   for (const Array<String>& row : SampleStaff::rows()) {
      people.add(row[0_si]);
   }
   SafePointer<DefaultListModel<String> > names = SafePointer<DefaultListModel<String> >::create(
      people.releaseAsArray());
   SafePointer<SortFilterListModel<String> > shown = SortFilterListModel<String>::of(
      SafePointer<ListModel<String> >(names));
   SafePointer<ListView<String> > list = SafePointer<ListView<String> >::create(
      SafePointer<ListModel<String> >(shown));

   list->setSelectionMode(SelectionMode::MULTIPLE);
   list->setItemIconProvider(Function<icon::Icon(String)>([](String name) {
         return(SampleStaff::personIcon(SampleStaff::teamOf(name)));
      }));
   list->setItemTooltipProvider(Function<String(String)>([](String name) {
         return(String::format("{}, {}"_s, SampleStaff::roleOf(name), SampleStaff::teamOf(name)));
      }));
   // Carried only while the list shows the names as they are: under a filter or a sort, a place in the list is
   // not a place among the names.
   list->setReorderable(true);
   list->setItemMoveHandler(Function<sbool(Array<sint>, sint)>([names, shown](Array<sint> rows, sint before) mutable {
         if (!shown->filter().isNull() || !shown->comparator().isNull()) {
            return(false);
         }
         moveBlock(names, rows, before);
         return(true);
      }));
   (void)names->addModelListener(Function<void(ListModelEvent<String>)>(
                                    [log](ListModelEvent<String> change) mutable {
         log.note("List"_s, change.toString());
      }));

   SafePointer<TextField> filter = SafePointer<TextField>::create();
   SafePointer<CheckBox>  sorted = SafePointer<CheckBox>::create("Sort by name"_s);
   SafePointer<Button>    undo   = SafePointer<Button>::create("Undo move"_s);
   SafePointer<Button>    redo   = SafePointer<Button>::create("Redo move"_s);

   filter->setPlaceholder("Filter names"_s);
   filter->setLayoutParameters(filter->layoutParameters().withGrow(1.0_sd));
   // Each control's listener holds the control weakly: the control holds the listener, and a strong hold
   // back would keep both, and the models they reach, after the window closes.
   const WeakPointer<TextField> filterHeld(filter);
   const WeakPointer<CheckBox>  sortedHeld(sorted);

   (void)filter->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                     [filterHeld, shown](SafePointer<Event>) mutable {
         SafePointer<TextField> field = filterHeld.lock();

         if (!field) {
            return;
         }
         const String wanted = field->text().trim().toLowerCase();

         shown->setFilter(wanted.isEmpty() ? Function<sbool(String)>() :
                          Function<sbool(String)>([wanted](String name) {
            return(name.toLowerCase().contains(wanted));
         }));
      }));
   (void)sorted->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                     [sortedHeld, shown](SafePointer<Event>) mutable {
         SafePointer<CheckBox> box = sortedHeld.lock();

         if (!box) {
            return;
         }
         shown->setComparator(box->isSelected() ? Function<sint(String, String)>([](String left, String right) {
            return(left.compareToIgnoreCase(right));
         }) : Function<sint(String, String)>());
      }));
   (void)undo->addEventListener(EventType::ACTION,
                                Function<void(SafePointer<Event>)>([list](SafePointer<Event>) mutable {
         (void)list->undoStack()->undo();
      }));
   (void)redo->addEventListener(EventType::ACTION,
                                Function<void(SafePointer<Event>)>([list](SafePointer<Event>) mutable {
         (void)list->undoStack()->redo();
      }));

   // Wrapped onto a second line where the pane is narrow -- a phone held upright -- rather than squeezing the
   // field to nothing and cutting the last button off.
   SafePointer<WrapLayout> tools = SafePointer<WrapLayout>::create(8.0_sd, 6.0_sd);

   tools->addChild(SafePointer<Component>(filter));
   tools->addChild(SafePointer<Component>(sorted));
   tools->addChild(SafePointer<Component>(undo));
   tools->addChild(SafePointer<Component>(redo));
   SafePointer<Label> hint = SafePointer<Label>::create(
      "Carry names with the pointer, or Primary+Alt and an arrow, while nothing filters or sorts them."_s);

   hint->setSecondary(true);
   list->setLayoutParameters(list->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   // A little room under the tab strip, so the pane's first row does not sit against it.
   tools->setLayoutParameters(tools->layoutParameters().withMargin(Insets(8.0_sd, 0.0_sd, 0.0_sd, 0.0_sd)));
   SafePointer<Column> pane = SafePointer<Column>::create(8.0_sd);

   pane->addChild(SafePointer<Component>(tools));
   pane->addChild(SafePointer<Component>(list));
   pane->addChild(SafePointer<Component>(hint));
   return(SafePointer<Component>(pane));
}
} // namespace com::example::modelview
