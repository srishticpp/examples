// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: shortcuts, focus and command state -- a menu bar's and a context menu's shortcuts, the focus leaving a
// control that is locked or hidden, controls following their command, and a switch following the theme.
//
// The menu bar is set before the window opens: Ctrl+S saves and Ctrl+K marks before any menu is opened. Save is
// enabled only after "Make a change", and its menu item, tool bar button and button follow at once. Each of the two
// notes has a context menu whose Ctrl+K marks that note: with the focus in a note its own Ctrl+K wins over the menu
// bar's, elsewhere the menu bar's runs. Enter in the first field locks it, and the keys go on to the next field; "Hide
// the page" hides the page holding the focused field and gives the focus back when it is shown. The Dark switch
// follows the title bar's theme menu. "Rename the View menu" toggles the View menu's title between View and Display,
// and the Go menu's title follows the "Go menu title" field: on macOS both are retitled in the system menu bar too.
// The log below says what happened; Reset puts everything back.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::theme;

namespace com::example::ui::controls {

/** @brief Menu bar and context menu shortcuts, focus leaving locked controls, command state and theme following. */
class ShortcutsAndFocusPlayground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Shortcuts and focus playground"_s);
      SafePointer<LogView>       log   = SafePointer<LogView>::create();
      SafePointer<sbool>         dirty = SafePointer<sbool>::create(false);

      log->setMaximumLines(500_si);
      const Command save = Command::ofConditional("save"_s, Function<void()>([log, dirty]() mutable {
            log->append("Save ran"_s);
            dirty.get() = false;
         }), Function<sbool()>([dirty]() {
            return(dirty.get());
         }));
      const Command markAll("mark-all"_s, Function<void()>([log]() mutable {
                                                           log->append("Ctrl+K: the menu bar's Mark ran"_s);
            }));

      // The menu bar, set before the window opens: its shortcuts answer at once.
      SafePointer<MenuBar> bar  = SafePointer<MenuBar>::create();
      SafePointer<Menu>    file = SafePointer<Menu>::create("File"_s);

      file->addItem(SafePointer<MenuItem>::create("Save"_s, save, KeyGesture("Primary+S"_s)));
      file->addItem(SafePointer<MenuItem>::create("Mark"_s, markAll, KeyGesture("Primary+K"_s)));
      bar->addMenu(file);

      // Retitled menus: View by setTitle(), Go by a binding to a field; each item still runs after a rename.
      SafePointer<Menu>      view    = SafePointer<Menu>::create("View"_s);
      SafePointer<Menu>      go      = SafePointer<Menu>::create("Go"_s);
      SafePointer<TextField> goTitle = SafePointer<TextField>::create("Go"_s);
      SafePointer<Button>    rename  = SafePointer<Button>::create("Rename the View menu"_s);

      view->addItem(SafePointer<MenuItem>::create("Zoom in"_s, Command("zoom-in"_s, Function<void()>([log]() mutable {
            log->append("View menu: Zoom in ran"_s);
         }))));
      go->addItem(SafePointer<MenuItem>::create("Back"_s, Command("go-back"_s, Function<void()>([log]() mutable {
            log->append("Go menu: Back ran"_s);
         }))));
      goTitle->setPlaceholder("Go menu title"_s);
      (void)go->titleProperty().bind(goTitle->textProperty(), Function<String(String)>([](String text) {
            return(text.isEmpty() ? "Go"_s : text);
         }));
      rename->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                  [log, view](SafePointer<Event>) mutable {
            view->setTitle(view->title().equals("View"_s) ? "Display"_s : "View"_s);
            log->append("View menu renamed: "_s + view->title());
         }));
      (void)go->titleProperty().observe(Function<void(String)>([log](String title) mutable {
            log->append("Go menu title: "_s + title);
         }));
      bar->addMenu(view);
      bar->addMenu(go);
      shell->setMenuBar(bar);

      // Command state: one command behind a tool bar button, a button and the menu item.
      SafePointer<ToolBar> tools  = SafePointer<ToolBar>::create();
      SafePointer<Button>  saveIt = SafePointer<Button>::create("Save"_s);
      SafePointer<Button>  change = SafePointer<Button>::create("Make a change"_s);

      (void)tools->addCommand(save, "Save"_s);
      saveIt->setCommand(save);
      change->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                  [log, dirty, save](SafePointer<Event>) mutable {
            dirty.get() = true;
            save.notifyCanExecuteChanged();
            log->append("Changed: Save is enabled"_s);
         }));

      // Context menus: each note's Ctrl+K is its own while the focus is in it.
      SafePointer<TextField> noteA = SafePointer<TextField>::create("Note A"_s);
      SafePointer<TextField> noteB = SafePointer<TextField>::create("Note B"_s);

      noteA->setContextMenu(SafePointer<Menu>(markMenu("A"_s, log)));
      noteB->setContextMenu(SafePointer<Menu>(markMenu("B"_s, log)));

      // Focus: Enter locks the first field; the page with the second can be hidden and shown.
      SafePointer<TextField> lockable = SafePointer<TextField>::create(String::EMPTY);
      SafePointer<TextField> next     = SafePointer<TextField>::create(String::EMPTY);
      SafePointer<Column>    page     = SafePointer<Column>::create(4.0_sd);
      SafePointer<TextField> onPage   = SafePointer<TextField>::create(String::EMPTY);
      SafePointer<CheckBox>  hidePage = SafePointer<CheckBox>::create("Hide the page"_s);

      lockable->setPlaceholder("Type, then Enter locks me"_s);
      next->setPlaceholder("The keys come here next"_s);
      onPage->setPlaceholder("A field on a page"_s);
      page->addChild(SafePointer<Component>(onPage));
      lockable->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                    [log, lockable](SafePointer<Event>) mutable {
            lockable->setEnabled(false);
            log->append("Locked the first field"_s);
         }));
      hidePage->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                    [log, page, hidePage](SafePointer<Event>) mutable {
            page->setVisible(!hidePage->isSelected());
            log->append(hidePage->isSelected() ? "Page hidden"_s : "Page shown"_s);
         }));

      // Theme: the switch follows whoever changes the mode, the title bar's menu included.
      SafePointer<Switch>       dark = SafePointer<Switch>::create("Dark"_s);
      const WeakPointer<Switch> held(dark);
      // Held by Reset for the program's life: the switch hears every change while the window is open.
      SafePointer<ListenerRegistration> heard = SafePointer<ListenerRegistration>::create(
         ThemeManager::addThemeChangeListener(Function<void()>([held, log]() mutable {
            SafePointer<Switch> toggle = held.lock();

            if (toggle) {
               toggle->setSelected(ThemeManager::mode() == ThemeMode::DARK);
            }
            log->append(String::format("Theme changed: dark={}"_s, ThemeManager::mode() == ThemeMode::DARK));
         })));

      dark->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([dark](SafePointer<Event>) mutable {
            ThemeManager::setMode(dark->isSelected() ? ThemeMode::DARK : ThemeMode::LIGHT);
         }));

      SafePointer<Button> reset = SafePointer<Button>::create("Reset"_s);

      reset->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                 [ = ](SafePointer<Event>) mutable {
            dirty.get() = false;
            save.notifyCanExecuteChanged();
            lockable->setEnabled(true);
            lockable->setText(String::EMPTY);
            next->setText(String::EMPTY);
            onPage->setText(String::EMPTY);
            hidePage->setSelected(false);
            page->setVisible(true);
            ThemeManager::reset();
            view->setTitle("View"_s);
            goTitle->setText("Go"_s);
            log->clear();
            log->append(heard->isNull() ? "Reset (theme listener lost)"_s : "Reset"_s);
         }));

      SafePointer<Column> controls = SafePointer<Column>::create(8.0_sd);
      SafePointer<Row>    commands = SafePointer<Row>::create(8.0_sd);
      SafePointer<Row>    notes    = SafePointer<Row>::create(8.0_sd);
      SafePointer<Row>    titles   = SafePointer<Row>::create(8.0_sd);

      commands->addChild(SafePointer<Component>(saveIt));
      commands->addChild(SafePointer<Component>(change));
      notes->addChild(SafePointer<Component>(noteA));
      notes->addChild(SafePointer<Component>(noteB));
      controls->addChild(SafePointer<Component>(tools));
      controls->addChild(SafePointer<Component>(commands));
      controls->addChild(SafePointer<Component>(notes));
      controls->addChild(SafePointer<Component>(lockable));
      controls->addChild(SafePointer<Component>(next));
      controls->addChild(SafePointer<Component>(hidePage));
      controls->addChild(SafePointer<Component>(page));
      controls->addChild(SafePointer<Component>(dark));
      titles->addChild(SafePointer<Component>(rename));
      titles->addChild(SafePointer<Component>(goTitle));
      controls->addChild(SafePointer<Component>(titles));
      controls->addChild(SafePointer<Component>(reset));

      SafePointer<SplitLayout> body = SafePointer<SplitLayout>::create(Orientation::VERTICAL, 8.0_sd);

      controls->setLayoutParameters(controls->layoutParameters().withSplitWeight(3.0_sd));
      log->setLayoutParameters(log->layoutParameters().withSplitWeight(1.0_sd));
      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(12.0_sd)));
      body->addChild(SafePointer<Component>(controls));
      body->addChild(SafePointer<Component>(log));
      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(640.0_sd, 640.0_sd);
      log->append("Ready: press Ctrl+S, Ctrl+K, or Make a change"_s);
      (void)shell->open();
   }

private:
   /** A context menu of one item, Mark, run by Ctrl+K and logged as note @p name's. */
   static SafePointer<ContextMenu> markMenu(const String& name, SafePointer<LogView> log) {
      SafePointer<ContextMenu> menu   = SafePointer<ContextMenu>::create();
      const String             marked = "Ctrl+K: note "_s + name + " was marked"_s;
      const Command            mark("mark-"_s + name, Function<void()>([log, marked]() mutable {
                                                                       log->append(marked);
            }));

      menu->addItem(SafePointer<MenuItem>::create("Mark"_s, mark, KeyGesture("Primary+K"_s)));
      return(menu);
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::ShortcutsAndFocusPlayground)
