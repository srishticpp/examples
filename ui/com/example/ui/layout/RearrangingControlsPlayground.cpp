// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: controls that rearrange their own parts without letting go of yours.
//
// A dock workspace builds new tab views each time its panels are docked,
// selected or restored, a tool bar area puts its bars back in order, and a
// diff view puts its gutters and panes back at every edit. Each moves what it
// keeps rather than taking it out and adding it back: a panel's field keeps
// the keyboard and a half-typed composition while its tab stays shown, a
// field bound to the model stays bound, and a bar put away stays put away.
// Every parent telling and every focus change goes to the log; Reset puts
// everything back as it started.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::layout {

/** @brief Rearranges a dock, a tool bar area and a diff view while a field holds the keyboard, with a log and reset. */
class RearrangingControlsPlayground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Rearranging controls"_s);

      shell->setSubtitle("A rearrangement moves what it keeps: the keyboard, a composition and bindings stay"_s);

      SafePointer<TextArea> log = SafePointer<TextArea>::create();

      log->setEditable(false);
      SafePointer<DynamicArray<String> > lines = SafePointer<DynamicArray<String> >::create();
      Function<void(String)>             note  = Function<void(String)>([log, lines](String line) mutable {
            lines->add(line);
            while (lines->size() > 14_si) {
               (void)lines->removeAt(0_si);
            }
            StringBuilder text;

            for (sint i = 0_si; i < lines->size(); ++i) {
               text.append(lines.get()[i]).append('\n');
            }
            log->setText(text.toString());
         });

      // The model one field is bound to both ways and the other one way.
      Property<String>       name("Ada"_s);
      SafePointer<TextField> editorField = SafePointer<TextField>::create();
      SafePointer<TextField> notesField  = SafePointer<TextField>::create();

      (void)editorField->textProperty().bindBidirectional(name);
      (void)notesField->textProperty().bind(name);
      editorField->setAccessibleName("Editor field, bound both ways"_s);
      notesField->setAccessibleName("Notes field, bound one way"_s);

      SafePointer<Column>   editor   = panelBody("Type here, then rearrange:"_s, SafePointer<Component>(editorField));
      SafePointer<Column>   notes    = panelBody("Bound one way, so read-only:"_s, SafePointer<Component>(notesField));
      SafePointer<Column>   terminal = panelBody("Terminal"_s, SafePointer<Component>(null));
      SafePointer<DiffView> diff     = SafePointer<DiffView>::create("one\ntwo\nthree\n"_s, "one\n2\nthree\nfour\n"_s);

      diff->setLayoutParameters(diff->layoutParameters().withGrow(1.0_sd));
      terminal->addChild(SafePointer<Component>(diff));

      Array<SafePointer<Component> > watched = Array<SafePointer<Component> >::of(
         SafePointer<Component>(editor), SafePointer<Component>(notes), SafePointer<Component>(terminal));
      const Array<String> labels = Array<String>::of("editor"_s, "notes"_s, "terminal"_s);

      for (sint i = 0_si; i < watched.length(); ++i) {
         const String label = labels[i];

         (void)watched[i]->parentProperty().observe(Function<void(WeakPointer<Container>)>(
                                                       [note, label](WeakPointer<Container> now) mutable {
               note.apply(label + " panel: parent told, "_s + (now.lock() ? "placed"_s : "none"_s));
            }));
      }
      (void)editorField->addEventListener(EventType::FOCUS_GAINED, Function<void(SafePointer<Event>)>(
                                             [note](SafePointer<Event>) mutable {
            note.apply("editor field: focus gained"_s);
         }));
      (void)editorField->addEventListener(EventType::FOCUS_LOST, Function<void(SafePointer<Event>)>(
                                             [note](SafePointer<Event>) mutable {
            note.apply("editor field: FOCUS_LOST"_s);
         }));

      SafePointer<DockWorkspace> dock = SafePointer<DockWorkspace>::create();

      dock->addPanel(DockPanel("editor"_s, "Editor"_s, SafePointer<Component>(editor)));
      dock->addPanel(DockPanel("notes"_s, "Notes"_s, SafePointer<Component>(notes)));
      dock->addPanel(DockPanel("terminal"_s, "Terminal"_s, SafePointer<Component>(terminal)));
      dock->selectPanel("editor"_s);
      const DockLayoutState initial = dock->layoutState();

      // Tool bars around the dock: one along the top, one along the left, put away until shown.
      SafePointer<ToolBarArea> area   = SafePointer<ToolBarArea>::create();
      SafePointer<ToolBar>     top    = toolBar("Top bar"_s);
      SafePointer<ToolBar>     second = toolBar("Second bar"_s);
      SafePointer<ToolBar>     side   = toolBar("Side bar"_s);

      area->setContent(SafePointer<Component>(dock));
      area->addToolBar("top"_s, "Top"_s, top, ToolBarEdge::TOP);
      area->addToolBar("second"_s, "Second"_s, second, ToolBarEdge::TOP);
      area->addToolBar("side"_s, "Side"_s, side, ToolBarEdge::LEFT);
      area->setToolBarShown("side"_s, false);
      area->setLayoutParameters(area->layoutParameters().withGrow(1.0_sd));
      const String initialBars              = area->saveState();
      Array<SafePointer<ToolBar> > bars     = Array<SafePointer<ToolBar> >::of(top, second, side);
      const Array<String>          barNames = Array<String>::of("top bar"_s, "second bar"_s, "side bar"_s);

      for (sint i = 0_si; i < bars.length(); ++i) {
         const String label = barNames[i];

         (void)bars[i]->parentProperty().observe(Function<void(WeakPointer<Container>)>(
                                                    [note, label](WeakPointer<Container> now) mutable {
               note.apply(label + ": parent told, "_s + (now.lock() ? "placed"_s : "none"_s));
            }));
      }

      SafePointer<WrapLayout> actions = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);

      addAction(actions, "Notes to the right"_s, Function<void()>([dock, note]() mutable {
            dock->dockPanel("notes"_s, "root"_s, DockPosition::RIGHT, 0.35_sd);
            note.apply("notes docked to the right"_s);
         }));
      addAction(actions, "Terminal below"_s, Function<void()>([dock, note]() mutable {
            dock->dockPanel("terminal"_s, "root"_s, DockPosition::BOTTOM, 0.4_sd);
            note.apply("terminal docked below"_s);
         }));
      addAction(actions, "All in one group"_s, Function<void()>([dock, note]() mutable {
            dock->dockPanel("notes"_s, "root"_s, DockPosition::CENTER);
            dock->dockPanel("terminal"_s, "root"_s, DockPosition::CENTER);
            dock->selectPanel("editor"_s);
            note.apply("every panel in one group, the editor shown"_s);
         }));
      addAction(actions, "Show notes tab"_s, Function<void()>([dock, note]() mutable {
            dock->selectPanel("notes"_s);
            note.apply("notes selected"_s);
         }));
      addAction(actions, "Second bar first"_s, Function<void()>([area, note]() mutable {
            const sbool first = area->toolBarIds()[0_si].equals("second"_s);

            area->moveToolBar("second"_s, ToolBarEdge::TOP, first ? 1_si : 0_si);
            note.apply(first ? "second bar moved back"_s : "second bar moved first"_s);
         }));
      addAction(actions, "Side bar to the right"_s, Function<void()>([area, note]() mutable {
            const sbool right = area->edgeOf("side"_s) == ToolBarEdge::RIGHT;

            area->moveToolBar("side"_s, right ? ToolBarEdge::LEFT : ToolBarEdge::RIGHT, 0_si);
            note.apply(right ? "side bar moved left (still put away)"_s : "side bar moved right (still put away)"_s);
         }));
      addAction(actions, "Toggle side bar"_s, Function<void()>([area, note]() mutable {
            const sbool shown = area->isToolBarShown("side"_s);

            area->setToolBarShown("side"_s, !shown);
            note.apply(shown ? "side bar put away"_s : "side bar shown"_s);
         }));
      addAction(actions, "Diff: unified / split"_s, Function<void()>([diff, note]() mutable {
            const sbool split = diff->mode() == DiffMode::SIDE_BY_SIDE;

            diff->setMode(split ? DiffMode::UNIFIED : DiffMode::SIDE_BY_SIDE);
            note.apply(split ? "diff unified"_s : "diff side by side"_s);
         }));
      addAction(actions, "Diff: edit"_s, Function<void()>([diff, note]() mutable {
            diff->setModifiedText(diff->modifiedText() + "more\n"_s);
            note.apply("diff edited: rebuilt in place"_s);
         }));
      addAction(actions, "Change model"_s, Function<void()>([name, note]() mutable {
            Property<String> source = name;

            source.set(source.get().equals("Ada"_s) ? "Grace"_s : "Ada"_s);
            note.apply("model set to "_s + source.get());
         }));
      addAction(actions, "Reset"_s, Function<void()>([dock, area, initial, initialBars, diff, name, lines,
                                                      log]() mutable {
            dock->restoreLayout(initial);
            (void)area->restoreState(initialBars);
            diff->setMode(DiffMode::SIDE_BY_SIDE);
            diff->setTexts("one\ntwo\nthree\n"_s, "one\n2\nthree\nfour\n"_s);
            Property<String> source = name;

            source.set("Ada"_s);
            lines->clear();
            log->setText(String::EMPTY);
         }));

      SafePointer<Column> page = SafePointer<Column>::create(12.0_sd);

      page->setLayoutParameters(page->layoutParameters().withMargin(Insets(16.0_sd)));
      page->addChild(explanation("Click the editor field and type, or start a composition, then press the buttons: "
                                 "the field keeps the keyboard while its tab is shown, and the log tells each panel "
                                 "placed once per rearrangement, never 'none'. Show notes tab puts the editor away, "
                                 "and the focus leaves it as a hidden tab's would."_s));
      page->addChild(SafePointer<Component>(actions));
      page->addChild(SafePointer<Component>(area));
      log->setLayoutParameters(log->layoutParameters().withMargin(Insets(0.0_sd)));
      page->addChild(SafePointer<Component>(log));
      shell->setContent(SafePointer<Component>(page));
      shell->setCentredBounds(1100.0_sd, 760.0_sd);
      shell->open();
   }

private:
   /** @brief A button that does @p action without taking the keyboard from the field. */
   static void addAction(SafePointer<WrapLayout> actions, const String& caption, Function<void()> action) {
      SafePointer<Button> button = SafePointer<Button>::create(caption);

      button->setRequestFocusEnabled(false);
      (void)button->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                        [action](SafePointer<Event>) mutable {
            action.apply();
         }));
      actions->addChild(SafePointer<Component>(button));
   }

   /** @brief A panel's content: @p caption over @p field, when there is one. */
   static SafePointer<Column> panelBody(const String& caption, const SafePointer<Component>& field) {
      SafePointer<Column> body = SafePointer<Column>::create(8.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(12.0_sd)));
      body->addChild(SafePointer<Component>(SafePointer<Label>::create(caption)));
      if (field) {
         body->addChild(field);
      }
      return(body);
   }

   /** @brief A bar holding one button named @p caption, which takes no keyboard. */
   static SafePointer<ToolBar> toolBar(const String& caption) {
      SafePointer<ToolBar> bar    = SafePointer<ToolBar>::create();
      SafePointer<Button>  button = SafePointer<Button>::create(caption);

      button->setRequestFocusEnabled(false);
      bar->addItem(SafePointer<Component>(button));
      return(bar);
   }

   static SafePointer<Component> explanation(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      label->setOverflow(Label::Overflow::WRAP);
      return(SafePointer<Component>(label));
   }
};
} // namespace com::example::ui::layout

SRISHTI_UI_MAIN(com::example::ui::layout::RearrangingControlsPlayground)
