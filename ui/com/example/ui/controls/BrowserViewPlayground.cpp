// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a playground for BrowserView, the real web engine in a framework window.
//
// The left of the window is the page -- the top, on a phone held upright -- and the
// right is one control for each thing a native page has to get right inside a
// window the framework draws:
//
//   Pages      Navigation, a page that exercises the engine, an address that fails.
//   Script     JavaScript run in the page, its value written to the log.
//   Overlap    A framework menu opened over the page, and a real dialog.
//   Focus      The keyboard moved between the page and the framework, both ways.
//   Tabs       "Page" holds the view; "Other tab" must hide it; "In a scroll pane"
//              holds a second view taller than its pane, which must clip and scroll.
//
// Resize the window to test placement. The state of the view and everything it
// reports are shown live, so an engine that is missing or fails says so here.
#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/example/ui/controls/FixedBox.hpp"
#include "com/example/ui/controls/PageAndSide.hpp"
#include "com/example/ui/controls/Playground.hpp"

using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief A playground for BrowserView, the real web engine in a framework window. */
class BrowserViewPlayground {
public:
   static void main(const Array<String>& args) {
      // main() owns the playground for as long as the application runs: every action reaches it weakly, so held
      // only by the setup function it would be gone the moment setup returned, and no button would do anything.
      SafePointer<Playground> app = SafePointer<Playground>::create();

      // A browser view keeps its pages' cookies and sign-ins for the application, under the application's own
      // identifier; one with none refuses to start.
      Application::setId("com.srishticpp.examples.browserviewplayground"_s);
      // Said before run(): Linux chooses its window backend then, and a page can be shown only on X11.
      Application::setBrowserViewExpected(true);
      Application::run(args, Function<void()>([app]() mutable {
            app->setShell(SafePointer<SrishtiWindow>::create("BrowserView playground"_s));
            app->setView(SafePointer<BrowserView>::create());

            SafePointer<Column> body = SafePointer<Column>::create(8.0_sd);

            body->setLayoutParameters(body->layoutParameters().withMargin(Insets(8.0_sd)));
            body->addChild(toolbar(app));
            SafePointer<Component> main = PageAndSide::of(tabs(app), side(app));

            main->setLayoutParameters(main->layoutParameters().withGrow(1.0_sd));
            body->addChild(main);
            app->getShell()->setContent(SafePointer<Component>(body));
            app->getShell()->setCentredBounds(1280.0_sd, 820.0_sd);
            // Weak: the playground holds the view, which holds its action; a strong capture would keep all three for good.
            const WeakPointer<Playground> weakApp(app);

            app->getView()->setChangeAction(Function<void()>([weakApp]() {
               SafePointer<Playground> live = weakApp.lock();

               if (live) {
                  live->refresh();
               }
            }));
            app->refresh();
            app->getShell()->open();
            app->getView()->load("https://example.com/"_s);
         }));
   }

private:
   /** @brief The page that exercises the engine: fields, buttons, an alert, and a block taller than the view. */
   static String testPage() {
      return(
         "<!doctype html><title>Playground test page</title>"
         "<style>body{font:15px sans-serif;margin:24px;line-height:1.5}"
         "input,textarea{display:block;margin:8px 0;font:15px sans-serif;width:320px}"
         "button{margin:4px 8px 4px 0;font:15px sans-serif}"
         ".tall{height:1400px;margin-top:24px;padding:12px;"
         "background:linear-gradient(#2d7dd2,#97cc04)}</style>"
         "<h1 id=heading>Test page</h1>"
         "<p>Typing below tests the keyboard; Tab past the last field tests leaving the page.</p>"
         "<input placeholder='Type here'><textarea rows=3 placeholder='Or here'></textarea>"
         "<button onclick=\"document.title='Title changed '+Date.now()\">Change title</button>"
         "<button onclick=\"location.hash='#'+Date.now()\">Add a history entry</button>"
         "<button onclick=\"window.open('https://example.com/')\">window.open</button>"
         "<button onclick=\"alert('An alert from the page')\">Alert</button>"
         "<div class=tall>Scroll the page: this block is taller than the view.</div>"_s);
   }

   /** @brief A page of four coloured quarters, for the view inside a scroll pane. */
   static String scrollPage() {
      return(
         "<!doctype html><title>Tall page</title>"
         "<style>html,body{margin:0;height:100%;font:22px sans-serif;color:#fff}"
         "div{height:25%;padding:16px;box-sizing:border-box}</style>"
         "<div style=background:#c0392b>Top of the view</div>"
         "<div style=background:#8e44ad>Second quarter</div>"
         "<div style=background:#2980b9>Third quarter</div>"
         "<div style=background:#27ae60>Bottom of the view</div>"_s);
   }

   /** @brief The script the Script box starts with. */
   static String sampleScript() {
      return("JSON.stringify({title: document.title, width: innerWidth, "
             "height: innerHeight, focused: document.hasFocus()})"_s);
   }

   static SafePointer<Button> button(const String& text, Function<void()> action) {
      SafePointer<Button> made = SafePointer<Button>::create(text);

      (void)made->addEventListener(EventType::ACTION,
                                   Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
      return(made);
   }

   static SafePointer<Label> heading(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setLayoutParameters(label->layoutParameters().withMargin(Insets(10.0_sd, 0.0_sd, 2.0_sd, 0.0_sd)));
      return(label);
   }

   /**
    * @brief An action on the playground that holds it weakly. The controls running these are the playground's own,
    *        and a control holds its listeners, so a strong capture would keep the playground and its page for good.
    */
   static Function<void()> withApp(SafePointer<Playground> app, Function<void(SafePointer<Playground>)> act) {
      const WeakPointer<Playground> weak(app);

      return(Function<void()>([weak, act]() mutable {
            SafePointer<Playground> live = weak.lock();

            if (live) {
               act.apply(live);
            }
         }));
   }

   static SafePointer<Component> toolbar(SafePointer<Playground> app) {
      // The buttons wrap and the address has a line of its own, so all of it fits a phone's width.
      SafePointer<WrapLayout> bar     = SafePointer<WrapLayout>::create(6.0_sd, 6.0_sd);
      SafePointer<Row>        address = SafePointer<Row>::create(6.0_sd);
      SafePointer<Column>     lines   = SafePointer<Column>::create(6.0_sd);

      auto onBack = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->getView()->goBack();
         });

      app->setBack(button("Back"_s, withApp(app, onBack)));
      auto onForward = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->getView()->goForward();
         });

      app->setForward(button("Forward"_s, withApp(app, onForward)));
      app->setAddress(SafePointer<TextField>::create("https://example.com/"_s));
      app->getAddress()->setLayoutParameters(app->getAddress()->layoutParameters().withGrow(1.0_sd));
      auto onGo = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->go();
         });
      const Function<void()> go = withApp(app, onGo);

      (void)app->getAddress()->addEventListener(EventType::ACTION,
                                                Function<void(SafePointer<Event>)>([go](SafePointer<Event>) mutable {
            Function<void()> run = go;

            run.apply();
         }));
      bar->addChild(SafePointer<Component>(app->getBack()));
      bar->addChild(SafePointer<Component>(app->getForward()));
      auto onReload = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->getView()->reload();
         });

      bar->addChild(SafePointer<Component>(button("Reload"_s, withApp(app, onReload))));
      auto onStop = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->getView()->stop();
         });

      bar->addChild(SafePointer<Component>(button("Stop"_s, withApp(app, onStop))));
      auto onRestartPage = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->getView()->restartPage();
         });

      bar->addChild(SafePointer<Component>(button("Restart page"_s, withApp(app, onRestartPage))));
      address->addChild(SafePointer<Component>(app->getAddress()));
      address->addChild(SafePointer<Component>(button("Go"_s, withApp(app, onGo))));
      lines->addChild(SafePointer<Component>(bar));
      lines->addChild(SafePointer<Component>(address));
      return(SafePointer<Component>(lines));
   }

   static SafePointer<Component> tabs(SafePointer<Playground> app) {
      SafePointer<TabView>     pages  = SafePointer<TabView>::create();
      SafePointer<BrowserView> second = SafePointer<BrowserView>::create();
      SafePointer<ScrollView>  scroll = SafePointer<ScrollView>::create();

      scroll->setContent(FixedBox::of(SafePointer<Component>(second), 640.0_sd, 1400.0_sd));
      second->loadHtml(scrollPage());
      (void)pages->addTab(Tab("page"_s, "Page"_s, SafePointer<Component>(app->getView())));
      (void)pages->addTab(Tab("other"_s, "Other tab"_s,
                              SafePointer<Component>(SafePointer<Label>::create(
                                                        "The page must not show through here."_s))));
      (void)pages->addTab(Tab("scroll"_s, "In a scroll pane"_s, SafePointer<Component>(scroll)));
      pages->setLayoutParameters(pages->layoutParameters().withGrow(1.0_sd));
      return(SafePointer<Component>(pages));
   }

   static SafePointer<Component> side(SafePointer<Playground> app) {
      SafePointer<Column> column = SafePointer<Column>::create(5.0_sd);

      app->setState(SafePointer<Label>::create(String::EMPTY));
      app->setUrl(SafePointer<Label>::create(String::EMPTY));
      app->setTitle(SafePointer<Label>::create(String::EMPTY));
      app->setFlags(SafePointer<Label>::create(String::EMPTY));
      app->setError(SafePointer<Label>::create(String::EMPTY));
      app->setScript(SafePointer<TextArea>::create());
      app->setLog(SafePointer<TextArea>::create());
      // Code and log lines are not prose: nothing here is a misspelling.
      app->getScript()->setSpellCheckEnabled(false);
      app->getLog()->setSpellCheckEnabled(false);
      app->getScript()->setText(sampleScript());
      app->getScript()->setLayoutParameters(app->getScript()->layoutParameters().withGrow(0.35_sd));
      app->getLog()->setLayoutParameters(app->getLog()->layoutParameters().withGrow(1.0_sd));

      column->addChild(SafePointer<Component>(heading("State"_s)));
      column->addChild(SafePointer<Component>(app->getState()));
      column->addChild(SafePointer<Component>(app->getUrl()));
      column->addChild(SafePointer<Component>(app->getTitle()));
      column->addChild(SafePointer<Component>(app->getFlags()));
      column->addChild(SafePointer<Component>(app->getError()));

      SafePointer<Row> pagesRow = SafePointer<Row>::create(6.0_sd);

      auto onTestPage = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->getView()->loadHtml(testPage());
            live->refresh();
         });

      pagesRow->addChild(SafePointer<Component>(button("Test page"_s, withApp(app, onTestPage))));
      auto onExample = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->getView()->load("https://example.com/"_s);
            live->refresh();
         });

      pagesRow->addChild(SafePointer<Component>(button("example.com"_s, withApp(app, onExample))));
      auto onBadAddress = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->getView()->load("https://no-such-host.invalid/"_s);
            live->refresh();
         });

      pagesRow->addChild(SafePointer<Component>(button("Bad address"_s, withApp(app, onBadAddress))));
      column->addChild(SafePointer<Component>(heading("Pages"_s)));
      column->addChild(SafePointer<Component>(pagesRow));

      column->addChild(SafePointer<Component>(heading("Script"_s)));
      column->addChild(SafePointer<Component>(app->getScript()));
      auto onRunInPage = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->runScript(live);
         });

      column->addChild(SafePointer<Component>(button("Run in page"_s, withApp(app, onRunInPage))));

      SafePointer<Row> overlapRow = SafePointer<Row>::create(6.0_sd);

      auto onMenuOverPage = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->openMenu(live);
         });

      overlapRow->addChild(SafePointer<Component>(button("Menu over page"_s, withApp(app, onMenuOverPage))));
      auto onDialog = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->openDialog();
         });

      overlapRow->addChild(SafePointer<Component>(button("Dialog"_s, withApp(app, onDialog))));
      auto onHideOrShow = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->getView()->setVisible(!live->getView()->isVisible());
         });

      overlapRow->addChild(SafePointer<Component>(button("Hide or show"_s, withApp(app, onHideOrShow))));
      column->addChild(SafePointer<Component>(heading("Overlap"_s)));
      column->addChild(SafePointer<Component>(overlapRow));

      SafePointer<Row> focusRow = SafePointer<Row>::create(6.0_sd);

      auto onFocusPage = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->focusPage();
         });

      focusRow->addChild(SafePointer<Component>(button("Focus page"_s, withApp(app, onFocusPage))));
      auto onFocusAddress = Function<void(SafePointer<Playground>)>([](SafePointer<Playground> live) {
            live->focusAddress();
         });

      focusRow->addChild(SafePointer<Component>(button("Focus address"_s, withApp(app, onFocusAddress))));
      column->addChild(SafePointer<Component>(heading("Focus"_s)));
      column->addChild(SafePointer<Component>(focusRow));

      column->addChild(SafePointer<Component>(heading("Log"_s)));
      column->addChild(SafePointer<Component>(app->getLog()));
      // Its own pane, so the controls scroll where the window is too short for them -- below the page on a phone.
      SafePointer<ScrollView> pane = SafePointer<ScrollView>::create(SafePointer<Component>(column));

      pane->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      pane->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);
      return(SafePointer<Component>(pane));
   }
};
} // namespace com::example::ui::controls

SRISHTI_MAIN(com::example::ui::controls::BrowserViewPlayground)
