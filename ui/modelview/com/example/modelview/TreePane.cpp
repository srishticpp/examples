// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/modelview/TreePane.hpp"

#include "com/example/modelview/AddStep.hpp"
#include "com/example/modelview/RemoveStep.hpp"
#include "com/example/modelview/SampleStaff.hpp"
#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/KeyTable.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::modelview {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::layout;

namespace {
const sint COMPANY_ROW = 0_si;

/**
 * Whether @p item is a team of @p staff: a child of the company. Read from where it stands, not from its
 * name, so a team renamed is a team still -- and a person renamed to a team's old name is not one.
 */
sbool isTeam(const SafePointer<DefaultTreeModel<String> >& staff, const String& item) {
   return(staff->contains(item) && !item.equals(staff->root()) && staff->parentOf(item).equals(staff->root()));
}
} // namespace

SafePointer<Component> TreePane::make(EventLog log) {
   const String company = "Company"_s;
   SafePointer<DefaultTreeModel<String> > staff = SafePointer<DefaultTreeModel<String> >::create(company);

   // Each team's name as the sample has it, by the name it has now: its people's mark is the sample's, whatever
   // the team is renamed to. Kept by the commit handler, which an undo and a redo go through too.
   SafePointer<KeyTable<String, String> > sampleName = SafePointer<KeyTable<String, String> >::create();

   for (const String& team : SampleStaff::teams()) {
      staff->add(company, team);
      (void)sampleName->put(team, team);
   }
   for (const Array<String>& row : SampleStaff::rows()) {
      staff->add(row[1_si], row[0_si]);
   }
   SafePointer<FilterTreeModel<String> > shown = FilterTreeModel<String>::of(SafePointer<TreeModel<String> >(staff));
   SafePointer<TreeView<String> >        tree  = SafePointer<TreeView<String> >::create(
      SafePointer<TreeModel<String> >(shown));

   // Every role read from where an item stands -- the root is the company, its children the teams, theirs
   // the people -- so an item keeps its mark whatever it is renamed to, or wherever it is carried.
   tree->setItemIconProvider(Function<icon::Icon(String)>([staff, sampleName](String item) {
         if (item.equals(staff->root())) {
            return(icon::IconRegistry::builtIn(graphics::StandardIcon::MENU));
         }
         if (isTeam(staff, item)) {
            return(SampleStaff::teamIcon());
         }
         const String team = staff->contains(item) ? staff->parentOf(item) : SampleStaff::teamOf(item);
         const String *was = sampleName->getPointer(team);

         return(SampleStaff::personIcon(was != null ? *was : team));
      }));
   tree->setItemTooltipProvider(Function<String(String)>([staff](String item) {
         return(isTeam(staff, item) || item.equals(staff->root()) ? String::EMPTY : SampleStaff::roleOf(item));
      }));
   // A person goes into a team and a team beside another, under the company: the tree itself already refuses
   // putting an item into itself or under itself.
   tree->setReorderable(true);
   tree->setDropValidator(Function<sbool(String, String, sint)>([staff](String item, String parent, sint) {
         return(isTeam(staff, item) ? parent.equals(staff->root()) : isTeam(staff, parent));
      }));
   tree->setItemMoveHandler(Function<sbool(String, String, sint)>(
                               [staff, shown](String item, String parent, sint index) mutable {
         if (!shown->filter().isNull()) {
            return(false); // under a search, a place among the shown is not a place among the teams
         }
         staff->move(item, parent, index);
         return(true);
      }));
   // Any name changes in place -- the company's, a team's, a person's: a double-click on it, F2, or a slow
   // second click. The model's replace() keeps the item where it stands with everything under it, so a team
   // renamed keeps its people and stays open. A name already in the tree is refused: two equal items are one node.
   tree->setEditable(true);
   tree->setItemCommitHandler(Function<sbool(String, String)>([staff, sampleName](String item,
                                                                                  String text) mutable {
         const String name = text.trim();

         if (name.isEmpty() || staff->contains(name)) {
            return(false);
         }
         const String *was = sampleName->getPointer(item);

         if (was != null) {
            const String sample = *was;

            (void)sampleName->remove(item);
            (void)sampleName->put(name, sample);
         }
         staff->replace(item, name);
         return(true);
      }));
   tree->setItemChangeListener(Function<void(String, String, String)>(
                                  [log](String, String before, String after) mutable {
         log.note("Tree"_s, String::format("renamed \"{}\" to \"{}\": where an application saves it"_s, before,
                                           after));
      }));
   // Right-click -- or the Menu key, or Shift+F10 -- for an item's menu: the tree's own commands, then the
   // playground's. A person or a team can be removed, and a team given a new person, each an undo step on the
   // tree's history beside its moves and renames. They change the tree's shape from outside it, so -- as the
   // tree's own documentation says of any such change -- the carries and renames before one are passed over
   // on undo: the places they name may hold other people now.
   const WeakPointer<TreeView<String> >         treeHeld(tree);
   const WeakPointer<DefaultTreeModel<String> > staffHeld(staff);

   tree->setItemMenuProvider(Function<SafePointer<ContextMenu>(Optional<String>)>(
                                [treeHeld, staffHeld](Optional<String> item) {
         SafePointer<ContextMenu>               menu  = SafePointer<ContextMenu>::create();
         SafePointer<TreeView<String> >         view  = treeHeld.lock();
         SafePointer<DefaultTreeModel<String> > model = staffHeld.lock();

         if (!view || !model || !item.isPresent()) {
            return(menu);
         }
         const String chosen = item.get();

         view->addStandardItems(menu, chosen);
         if (isTeam(model, chosen)) {
            menu->addSeparator();
            menu->addItem(SafePointer<MenuItem>::create("Add Person"_s, Command("playground.addPerson"_s,
                                                                                Function<void()>([treeHeld, staffHeld,
                                                                                                  chosen]() {
               SafePointer<TreeView<String> >         tree  = treeHeld.lock();
               SafePointer<DefaultTreeModel<String> > staff = staffHeld.lock();

               if (!tree || !staff) {
                  return;
               }
               String name = "New person"_s;

               for (sint n = 2_si; staff->contains(name); ++n) {
                  name = String::format("New person {}"_s, n);
               }
               staff->add(chosen, name);
               tree->undoStack()->record(SafePointer<undo::UndoCommand>(
                                            SafePointer<AddStep>::create(staffHeld, chosen, name)));
               // Shown, chosen and named straight away, once the menu has closed.
               const Function<void()> rename([treeHeld, chosen, name]() {
                  SafePointer<TreeView<String> > view = treeHeld.lock();

                  // A shut team is opened first: the new person is renamed where they can be seen.
                  for (sint at = 0_si; view && at < view->visibleItemCount(); ++at) {
                     if (view->visibleItemAt(at).item().equals(chosen)) {
                        view->expand(at);
                        break;
                     }
                  }
                  for (sint at = 0_si; view && at < view->visibleItemCount(); ++at) {
                     if (view->visibleItemAt(at).item().equals(name)) {
                        view->selectRow(at);
                        view->startEdit(at);
                        return;
                     }
                  }
               });

               try {
                  EventQueue::current().invokeLater(rename);
               } catch (const IllegalStateException&) {
                  Function<void()> now = rename;   // no queue to wait on: named here

                  now.apply();
               }
            }))));
         }
         // A menu of the application's own can nest: a person is moved to another team from a submenu that
         // lists them, each move one undo step through the tree's move handler, as a carry is.
         if (!isTeam(model, chosen) && !chosen.equals(model->root())) {
            SafePointer<Menu> teams = SafePointer<Menu>::create("Move To"_s);
            const String from       = model->parentOf(chosen);

            for (sint i = 0_si; i < model->childCount(model->root()); ++i) {
               const String team = model->childAt(model->root(), i);

               if (team.equals(from)) {
                  continue;
               }
               teams->addItem(SafePointer<MenuItem>::create(team, Command("playground.moveTo"_s,
                                                                          Function<void()>([treeHeld, staffHeld,
                                                                                            chosen, team]() {
                  SafePointer<TreeView<String> >         tree  = treeHeld.lock();
                  SafePointer<DefaultTreeModel<String> > staff = staffHeld.lock();

                  if (tree && staff && staff->contains(chosen) && staff->contains(team)) {
                     (void)tree->moveItem(chosen, team, staff->childCount(team));
                  }
               }))));
            }
            SafePointer<MenuItem> moveTo = SafePointer<MenuItem>::create("Move To"_s, Command("playground.moveTo"_s,
                                                                                              Function<void()>([]() {
            })));

            moveTo->setSubmenu(teams);
            menu->addSeparator();
            menu->addItem(moveTo);
         }
         if (!chosen.equals(model->root())) {
            menu->addSeparator();
            menu->addItem(SafePointer<MenuItem>::create("Remove"_s, Command("playground.remove"_s,
                                                                            Function<void()>([treeHeld, staffHeld,
                                                                                              chosen]() {
               SafePointer<TreeView<String> >         tree  = treeHeld.lock();
               SafePointer<DefaultTreeModel<String> > staff = staffHeld.lock();

               if (!tree || !staff || !staff->contains(chosen)) {
                  return;
               }
               const String parent = staff->parentOf(chosen);
               sint index          = 0_si;

               while (!staff->childAt(parent, index).equals(chosen)) {
                  ++index;
               }
               // Recorded before it goes: the step keeps the subtree the model is about to forget.
               SafePointer<RemoveStep> step =
                  SafePointer<RemoveStep>::create(staffHeld, treeHeld, chosen, parent, index);

               staff->remove(chosen);
               tree->undoStack()->record(SafePointer<undo::UndoCommand>(step));
            }))));
         }
         return(menu);
      }));
   (void)staff->addModelListener(Function<void(TreeModelEvent<String>)>(
                                    [log](TreeModelEvent<String> change) mutable {
         log.note("Tree"_s, change.toString());
      }));
   // Every team open to begin with.
   for (sint row = tree->visibleItemCount() - 1_si; row > COMPANY_ROW; --row) {
      if (isTeam(staff, tree->visibleItemAt(row).item())) {
         tree->expand(row);
      }
   }
   tree->selectionModel().clearSelection();   // opening a branch picks it; nothing is picked to begin with
   tree->listView()->setFocusedIndex(0_si);   // the keyboard starts at the company

   SafePointer<TextField> search = SafePointer<TextField>::create();
   SafePointer<Button>    undo   = SafePointer<Button>::create("Undo"_s);
   SafePointer<Button>    redo   = SafePointer<Button>::create("Redo"_s);

   search->setPlaceholder("Search people and teams"_s);
   search->setLayoutParameters(search->layoutParameters().withGrow(1.0_sd));
   // The field holds its listener, so the listener holds the field weakly: a strong hold back would keep
   // both, and the model they reach, after the window closes.
   const WeakPointer<TextField> searchHeld(search);

   // The branches open when a search began: a search hides the teams it does not match, and a tree forgets what
   // was open in a branch that left it, so they are opened again when the search is cleared -- the tree comes
   // back as the reader left it. Held by the listener alone; empty while no search is under way.
   SafePointer<KeyTable<String, sbool> > openBefore = SafePointer<KeyTable<String, sbool> >::create();
   SafePointer<Atomic<sbool> >           searching  = SafePointer<Atomic<sbool> >::create(false);
   // What was picked when the search began (none, or the one item): a search may hide it, and it is picked again
   // when it shows.
   SafePointer<DynamicArray<String> >           pickedBefore = SafePointer<DynamicArray<String> >::create();
   const WeakPointer<TreeView<String> >         searched(tree);
   const WeakPointer<DefaultTreeModel<String> > searchedStaff(staff);

   (void)search->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                     [searchHeld, shown, openBefore, searching, pickedBefore, searched,
                                      searchedStaff](SafePointer<Event>) mutable {
         SafePointer<TextField>                 field = searchHeld.lock();
         SafePointer<TreeView<String> >         view  = searched.lock();
         SafePointer<DefaultTreeModel<String> > model = searchedStaff.lock();

         if (!field || !view || !model) {
            return;
         }
         const String wanted = field->text().trim().toLowerCase();

         if (!wanted.isEmpty() && !searching->get()) {
            // Every branch open now, the whole tree walked: a shut team's open sub-branches count too.
            openBefore->clear();
            pickedBefore->clear();
            if (view->selectedItem().isPresent()) {
               pickedBefore->add(view->selectedItem().get());
            }
            DynamicArray<String> pending;

            pending.add(model->root());
            for (sint at = 0_si; at < pending.size(); ++at) {
               if (view->isExpanded(pending[at])) {
                  (void)openBefore->put(pending[at], true);
               }
               for (sint child = 0_si; child < model->childCount(pending[at]); ++child) {
                  pending.add(model->childAt(pending[at], child));
               }
            }
         }
         searching->set(!wanted.isEmpty());
         // Opening or shutting a branch picks it, and a search is not a pick: what is picked now is picked after
         // -- or, hidden by the search, what was picked when it began -- where it shows.
         const Optional<String> picked = view->selectedItem().isPresent() || pickedBefore->isEmpty() ?
                                         view->selectedItem() : Optional<String>::of(pickedBefore.get()[0_si]);

         shown->setFilter(wanted.isEmpty() ? Function<sbool(String)>() :
                          Function<sbool(String)>([wanted](String item) {
            return(item.toLowerCase().contains(wanted));
         }));
         if (wanted.isEmpty()) {
            // Top down, so a branch is shown before the ones inside it are opened -- and one the search opened
            // to show a match is shut again, as the reader had it.
            for (sint row = 0_si; row < view->visibleItemCount(); ++row) {
               const TreeItem<String> item = view->visibleItemAt(row);

               if (item.isLeaf()) {
                  continue;
               }
               if (!item.isExpanded() && openBefore->containsKey(item.item())) {
                  view->expand(row);
               } else if (item.isExpanded() && !openBefore->containsKey(item.item())) {
                  view->collapse(row);
               }
            }
            openBefore->clear();
         } else {
            // Every branch left is one that holds a match: opened, so no match hides inside a team that was shut.
            view->expandAll(0_si);
         }
         view->selectionModel().clearSelection();
         for (sint row = 0_si; picked.isPresent() && row < view->visibleItemCount(); ++row) {
            if (view->visibleItemAt(row).item().equals(picked.get())) {
               view->selectRow(row);
               break;
            }
         }
         if (wanted.isEmpty()) {
            pickedBefore->clear();
         }
      }));
   (void)undo->addEventListener(EventType::ACTION,
                                Function<void(SafePointer<Event>)>([tree](SafePointer<Event>) mutable {
         (void)tree->undoStack()->undo();
      }));
   (void)redo->addEventListener(EventType::ACTION,
                                Function<void(SafePointer<Event>)>([tree](SafePointer<Event>) mutable {
         (void)tree->undoStack()->redo();
      }));
   // Wrapped onto a second line where the pane is narrow -- a phone held upright -- rather than squeezing the
   // field to nothing and cutting the last button off.
   SafePointer<WrapLayout> tools = SafePointer<WrapLayout>::create(8.0_sd, 6.0_sd);

   tools->addChild(SafePointer<Component>(search));
   tools->addChild(SafePointer<Component>(undo));
   tools->addChild(SafePointer<Component>(redo));
   SafePointer<Label> hint = SafePointer<Label>::create(
      "Carry people between teams, or a team beside another. Double-click a name, or press F2, to rename it; "
      "right-click for more."_s);

   hint->setSecondary(true);
   tree->setLayoutParameters(tree->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   // A little room under the tab strip, so the pane's first row does not sit against it.
   tools->setLayoutParameters(tools->layoutParameters().withMargin(Insets(8.0_sd, 0.0_sd, 0.0_sd, 0.0_sd)));
   SafePointer<Column> pane = SafePointer<Column>::create(8.0_sd);

   pane->addChild(SafePointer<Component>(tools));
   pane->addChild(SafePointer<Component>(tree));
   pane->addChild(SafePointer<Component>(hint));
   return(SafePointer<Component>(pane));
}
} // namespace com::example::modelview
