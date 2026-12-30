// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: window control, gestures and kinetic scrolling, and the standard
// dialogs -- one window to try each of them by hand.
//
//   Window    -- full screen, maximize, size limits, activation, and the
//                placement a window saves and restores across runs
//   Gestures  -- a pad that zooms, turns and pans under a pinch, a rotation
//                or a two-finger drag, on a touch screen or a trackpad, and a
//                long list that glides on when a trackpad scroll is let go
//   Dialogs   -- InputDialog in its four kinds, ProgressDialog, FontDialog
//                and a Wizard whose pages hold the reader until they are done
//
// The status bar says what each step did or what each dialog answered.
//
// Run with --self-test to have the Window tab's steps carried out on the real
// window, one after another, each checked against what the platform did and
// reported on standard output as PASS or FAIL; the demo exits when done.
#include "com/example/ui/windows/Answers.hpp"
#include "com/example/ui/windows/GesturePad.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/Double.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::windows {

class DesktopFeaturesDemo {
public:
   static void main(const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Desktop features"_s);
      SafePointer<TabView>       tabs  = SafePointer<TabView>::create();

      shell->setSubtitle("Window control, gestures, kinetic scrolling and the standard dialogs"_s);
      // Each page held in a column, which gives it the margin it asks for, inside a scroll view: the tab view
      // lays its content over the whole pane as it is.
      tabs->addTab(Tab("window"_s, "Window"_s, inset(windowTab(shell))));
      tabs->addTab(Tab("gestures"_s, "Gestures"_s, inset(gesturesTab(shell))));
      tabs->addTab(Tab("dialogs"_s, "Dialogs"_s, inset(dialogsTab(shell))));
      shell->setContent(tabs);
      shell->setStatusText("Each button says here what it did"_s);
      shell->setCentredBounds(900.0_sd, 620.0_sd);
      shell->open();
      for (sint i = 0_si; i < args.length(); ++i) {
         if (args[i].equals("--self-test"_s)) {
            selfTest(shell);
         }
      }
   }

private:
   // ---- Window ----------------------------------------------------------------------------------------

   static SafePointer<Component> windowTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>     body  = page();
      SafePointer<WrapLayout> modes = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<WrapLayout> sizes = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<WrapLayout> place = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      // What Save placement kept, for Restore placement to put back.
      SafePointer<String> saved = SafePointer<String>::create(String::EMPTY);

      modes->addChild(button(shell, "Full screen on / off"_s, [shell]() mutable {
            Window window = shell->window();

            window.setFullScreen(!window.isFullScreen());
            return(String::format("full screen: {}"_s, window.isFullScreen()));
         }));
      modes->addChild(button(shell, "Maximize on / off"_s, [shell]() mutable {
            Window window = shell->window();

            window.setMaximized(!window.isMaximized());
            return(String::format("maximized: {}"_s, window.isMaximized()));
         }));
      modes->addChild(button(shell, "Minimize, back in 3 s"_s, [shell]() mutable {
            shell->window().minimize();
            later(3000_sl, [shell]() mutable {
               shell->window().activate();
               shell->setStatusText("activated after minimizing"_s);
            });
            return("minimized; activate() follows in 3 s"_s);
         }));
      modes->addChild(button(shell, "Activate in 5 s (switch away now)"_s, [shell]() mutable {
            later(5000_sl, [shell]() mutable {
               shell->window().activate();
               shell->setStatusText("activate() called"_s);
            });
            return("switch to another window; this one asks to come forward in 5 s"_s);
         }));

      sizes->addChild(button(shell, "Minimum 600 x 400"_s, [shell]() mutable {
            shell->window().setMinimumSize(Size(600.0_sd, 400.0_sd));
            return("drag an edge in: it stops at 600 x 400"_s);
         }));
      sizes->addChild(button(shell, "Maximum 1000 x 700"_s, [shell]() mutable {
            shell->window().setMaximumSize(Size(1000.0_sd, 700.0_sd));
            return("drag an edge out: it stops at 1000 x 700"_s);
         }));
      sizes->addChild(button(shell, "Maximum 160 x 120 (below the floor)"_s, [shell]() mutable {
            shell->window().setMinimumSize(Size(null));
            shell->window().setMaximumSize(Size(160.0_sd, 120.0_sd));
            return("the window may not grow past 160 x 120"_s);
         }));
      sizes->addChild(button(shell, "No limits"_s, [shell]() mutable {
            shell->window().setMinimumSize(Size(null));
            shell->window().setMaximumSize(Size(null));
            return("no size limits"_s);
         }));

      place->addChild(button(shell, "Save placement"_s, [shell, saved]() mutable {
            saved.get() = shell->window().saveGeometry();
            return("saved "_s + saved.get());
         }));
      place->addChild(button(shell, "Restore placement"_s, [shell, saved]() mutable {
            if (saved->isEmpty()) {
               return("save a placement first"_s);
            }
            const sbool restored = shell->window().restoreGeometry(saved.get());

            return(String::format("restored {}: {}"_s, restored, saved.get()));
         }));
      place->addChild(button(shell, "Where is the window?"_s, [shell]() mutable {
            return("bounds "_s + shell->window().bounds().toString());
         }));

      body->addChild(heading("Modes"_s));
      body->addChild(note("Full screen leaves no title bar; maximize keeps it. Escape does not leave full "
                          "screen -- press the button again."_s));
      body->addChild(modes);
      body->addChild(heading("Size limits"_s));
      body->addChild(note("Limits are the content's size. Try dragging the edges after each."_s));
      body->addChild(sizes);
      body->addChild(heading("Placement"_s));
      body->addChild(note("Save, then move, resize or maximize the window -- even onto another monitor -- "
                          "and restore. A placement whose title bar would be off every screen is brought "
                          "back onto the primary one."_s));
      body->addChild(place);
      return(body);
   }

   // ---- Gestures --------------------------------------------------------------------------------------

   static SafePointer<Component> gesturesTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>     body = page();
      SafePointer<GesturePad> pad  = SafePointer<GesturePad>::create();
      WeakPointer<GesturePad> weak = pad;
      SafePointer<Column>     list = SafePointer<Column>::create(4.0_sd);

      (void)pad->addEventListener(EventType::GESTURE, Function<void(SafePointer<Event>)>(
                                     [weak](SafePointer<Event> event) {
            SafePointer<GesturePad> held = weak.lock();

            if (held) {
               held->apply(*Class::cast<GestureEvent>(event.getPointer()));
            }
         }));
      for (sint i = 1_si; i <= 400_si; ++i) {
         list->addChild(SafePointer<Label>::create(String::format("Row {} -- flick the trackpad and let go"_s, i)));
      }
      SafePointer<ScrollView> scroll = SafePointer<ScrollView>::create(SafePointer<Component>(list));

      scroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      scroll->setLayoutParameters(scroll->layoutParameters().withGrow(1.0_sd));

      body->addChild(heading("Pinch, rotate, pan"_s));
      body->addChild(note("Two fingers on a touch screen, or a trackpad pinch or rotation (Wayland and macOS). "
                          "Opening a dialog over the window stops gestures behind it."_s));
      body->addChild(pad);
      body->addChild(button(shell, "Reset the square"_s, [weak]() mutable {
            SafePointer<GesturePad> held = weak.lock();

            if (held) {
               held->reset();
            }
            return("square reset"_s);
         }));
      body->addChild(heading("Kinetic scrolling"_s));
      body->addChild(note("On Linux a trackpad scroll let go while moving glides on and slows; a pause before "
                          "lifting, a mouse wheel, or a click stops it. macOS and Windows glide by themselves."_s));
      body->addChild(scroll);
      return(body);
   }

   // ---- Dialogs ---------------------------------------------------------------------------------------

   static SafePointer<Component> dialogsTab(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>     body   = page();
      SafePointer<WrapLayout> inputs = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);
      SafePointer<WrapLayout> others = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      inputs->addChild(input(shell, "Text"_s, []() {
            return(InputDialog("Rename"_s, "New name:"_s, "Untitled"_s));
         }));
      inputs->addChild(input(shell, "Password"_s, []() {
            InputDialog dialog("Unlock"_s, "Password:"_s, String::EMPTY);

            dialog.setMasked(true);
            return(dialog);
         }));
      inputs->addChild(input(shell, "Integer 1..99"_s, []() {
            return(InputDialog::ofInteger("Print"_s, "Copies:"_s, 1_sl, 1_sl, 99_sl, 1_sl));
         }));
      inputs->addChild(input(shell, "Decimal, 2 places"_s, []() {
            return(InputDialog::ofDecimal("Scale"_s, "Factor:"_s, 1.0_sd, 0.1_sd, 10.0_sd, 2_si));
         }));
      inputs->addChild(input(shell, "Pick an item"_s, []() {
            return(InputDialog::ofItem("Theme"_s, "Choose one:"_s,
                                       Array<String>::of("Light"_s, "Dark"_s, "High contrast"_s), 0_si));
         }));

      others->addChild(button(shell, "Progress (6 s)"_s, [shell]() mutable {
            progress(shell, true);
            return("working... cancel to stop early"_s);
         }));
      others->addChild(button(shell, "Progress, busy bar"_s, [shell]() mutable {
            progress(shell, false);
            return("busy for 4 s"_s);
         }));
      others->addChild(button(shell, "Choose a font"_s, [shell]() mutable {
            FontDialog dialog("Body text"_s, Font(Typeface(FontManager::defaultFamily()), 13.0_sd));

            Answers::report(shell, "Font"_s, dialog.show(shell->window()),
                            Function<String(FontDialogResult)>([](FontDialogResult result) {
               return(result.isAccepted() ? result.font().toString() : "cancelled"_s);
            }));
            return("font dialog open"_s);
         }));
      others->addChild(button(shell, "Setup wizard"_s, [shell]() mutable {
            wizard(shell);
            return("wizard open"_s);
         }));

      body->addChild(heading("Asking for one value"_s));
      body->addChild(note("Cancel answers the value the dialog opened with."_s));
      body->addChild(inputs);
      body->addChild(heading("Progress, fonts, wizards"_s));
      body->addChild(note("The wizard's second page holds Next until a name is typed, and its last page refuses "
                          "Finish until the box is ticked. Enter goes to the next page."_s));
      body->addChild(others);
      return(body);
   }

   static SafePointer<Component> input(SafePointer<SrishtiWindow> shell, const String& caption,
                                       Function<InputDialog()> make) {
      return(button(shell, caption, [shell, caption, make]() mutable {
            InputDialog dialog = make.apply();

            Answers::report(shell, caption, dialog.show(shell->window()),
                            Function<String(InputDialogResult)>([](InputDialogResult result) {
               return (String::format("{} text=\"{}\" number={} index={}"_s,
                                      result.isAccepted() ? "accepted"_s : "cancelled"_s, result.text(),
                                      result.number(), result.index()));
            }));
            return (caption + " dialog open"_s);
         }));
   }

   /** @brief Runs a pretend operation on a worker, reporting through the UI thread as it goes. */
   static void progress(SafePointer<SrishtiWindow> shell, sbool determinate) {
      ProgressDialog dialog("Export"_s, "Writing pages..."_s, 0.0_sd, determinate ? 12.0_sd : 0.0_sd);
      EventQueue     owner = EventQueue::current();

      if (!determinate) {
         dialog.setAutoClose(false);
      }
      Answers::report(shell, "Progress"_s, dialog.show(shell->window()),
                      Function<String(DialogResult)>([](DialogResult result) {
            return(result.actionId());
         }));
      SafePointer<Thread> worker = Thread::of([dialog, owner, determinate]() mutable {
            for (sint page = 1_si; page <= 12_si; ++page) {
               Thread::sleep(determinate ? 500_sl : 330_sl);
               sbool stop = false;

               owner.invokeAndWait(Function<void()>([&dialog, &stop, page, determinate]() mutable {
                  stop = dialog.isCancelled() || !dialog.isShowing();
                  if (!stop) {
                     dialog.setLabelText(String::format("Writing page {} of 12..."_s, page));
                     if (determinate) {
                        dialog.setValue(static_cast<sdouble>(page));   // closes itself at 12
                     }
                  }
               }));
               if (stop) {
                  return;
               }
            }
            if (!determinate) {
               owner.invokeLater(Function<void()>([dialog]() mutable {
                  if (dialog.isShowing()) {
                     dialog.finish();
                  }
               }));
            }
         });

      worker->start();
      worker->detach();
   }

   static void wizard(SafePointer<SrishtiWindow> shell) {
      SafePointer<Column>    welcome = SafePointer<Column>::create(8.0_sd);
      SafePointer<Column>    naming  = SafePointer<Column>::create(8.0_sd);
      SafePointer<TextField> name    = SafePointer<TextField>::create(String::EMPTY);
      SafePointer<Column>    finish  = SafePointer<Column>::create(8.0_sd);
      SafePointer<CheckBox>  agree   = SafePointer<CheckBox>::create("I have read the summary"_s);

      welcome->addChild(SafePointer<Label>::create("This wizard sets up a project in three steps."_s));
      name->setPlaceholder("my-project"_s);
      naming->addChild(SafePointer<Label>::create("Project name"_s));
      naming->addChild(name);
      finish->addChild(SafePointer<Label>::create("Ready to create the project."_s));
      finish->addChild(agree);

      WizardPage             first("Welcome"_s, SafePointer<Component>(welcome));
      WizardPage             second("Name the project"_s, SafePointer<Component>(naming));
      WizardPage             third("A considerably longer heading on the last page"_s, SafePointer<Component>(finish));
      WeakPointer<TextField> weakName  = name;
      WeakPointer<CheckBox>  weakAgree = agree;

      second.setSubtitle("Letters, digits and dashes."_s);
      second.setComplete(false);
      (void)name->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                      [second, weakName](SafePointer<Event>) mutable {
            SafePointer<TextField> held = weakName.lock();

            if (held) {
               second.setComplete(!held->text().isEmpty());
            }
         }));
      third.setSubtitle("This subtitle is only on the last page, and was given room from the start."_s);
      third.setValidator(Function<sbool()>([weakAgree]() {
            SafePointer<CheckBox> held = weakAgree.lock();

            return(held && held->isSelected());
         }));

      Wizard setup("New project"_s, Array<WizardPage>::of(first, second, third));

      Answers::report(shell, "Wizard"_s, setup.show(shell->window()),
                      Function<String(DialogResult)>([](DialogResult result) {
            return(result.actionId());
         }));
   }

   // ---- Self-test -------------------------------------------------------------------------------------

   /** @brief Whether @p bounds is @p width by @p height, give or take @p slack. */
   static sbool sized(Rectangle bounds, sdouble width, sdouble height, sdouble slack) {
      return(Math::abs(bounds.width() - width) <= slack && Math::abs(bounds.height() - height) <= slack);
   }

   static String verdict(sbool passed, const String& name, const String& detail) {
      const String line = String::format("SELFTEST {} {}: {}"_s, passed ? "PASS"_s : "FAIL"_s, name, detail);

      System::out.println(line);
      return(line);
   }

   /**
    * @brief Carries out the Window tab's steps on the real window, each a second after the one before so the
    * platform has answered, and checks what it did.
    */
   static void selfTest(SafePointer<SrishtiWindow> shell) {
      Window                          window  = shell->window();
      const Rectangle                 initial = window.bounds();
      Array<Screen>                   screens = Application::screens();
      const Rectangle                 screen  = screens.length() > 0_si ? screens[0_si].bounds() : initial;
      const Rectangle                 work    = screens.length() > 0_si ? screens[0_si].workArea() : initial;
      SafePointer<String>             saved   = SafePointer<String>::create(String::EMPTY);
      DynamicArray<Function<void()> > steps;

      System::out.formatln("SELFTEST start: window {}, screen {}, work area {}"_s, initial, screen,
                           work);
      steps.add([window]() mutable {
            window.setFullScreen(true);
         });
      steps.add([window, screen]() mutable {
            (void)verdict(window.isFullScreen() && sized(window.bounds(), screen.width(), screen.height(), 2.0_sd),
                          "full screen fills the screen"_s, window.bounds().toString());
            window.setFullScreen(false);
         });
      steps.add([window, initial]() mutable {
            (void)verdict(!window.isFullScreen() && sized(window.bounds(), initial.width(), initial.height(), 2.0_sd),
                          "leaving full screen restores the size"_s, window.bounds().toString());
            window.setMaximized(true);
         });
      steps.add([window, work]() mutable {
            const Rectangle now = window.bounds();

            // Well past the window's own size, and close to the work area: on Wayland the screen reports no
            // panels, so the work area is the whole screen and the compositor leaves out its top bar and dock.
            (void)verdict(window.isMaximized() && now.width() >= work.width() * 0.9_sd &&
                          now.height() >= work.height() * 0.9_sd,
                          "maximize fills the work area"_s, now.toString());
            window.setMaximized(false);
         });
      steps.add([window, initial]() mutable {
            (void)verdict(!window.isMaximized() && sized(window.bounds(), initial.width(), initial.height(), 2.0_sd),
                          "unmaximize restores the size"_s, window.bounds().toString());
            window.setMinimumSize(Size(600.0_sd, 400.0_sd));
            window.setBounds(Rectangle(initial.x(), initial.y(), 300.0_sd, 200.0_sd));
         });
      steps.add([window, initial]() mutable {
            (void)verdict(sized(window.bounds(), 600.0_sd, 400.0_sd, 0.5_sd), "minimum 600 x 400 holds"_s,
                          window.bounds().toString());
            window.setMinimumSize(Size(null));
            window.setMaximumSize(Size(1000.0_sd, 700.0_sd));
            window.setBounds(Rectangle(initial.x(), initial.y(), 1400.0_sd, 900.0_sd));
         });
      steps.add([window, initial]() mutable {
            (void)verdict(sized(window.bounds(), 1000.0_sd, 700.0_sd, 0.5_sd), "maximum 1000 x 700 holds"_s,
                          window.bounds().toString());
            window.setMaximumSize(Size(160.0_sd, 120.0_sd));
            window.setBounds(Rectangle(initial.x(), initial.y(), 500.0_sd, 400.0_sd));
         });
      steps.add([window, initial]() mutable {
            (void)verdict(sized(window.bounds(), 160.0_sd, 120.0_sd, 0.5_sd),
                          "maximum 160 x 120, below the 200 floor, holds"_s, window.bounds().toString());
            window.setMaximumSize(Size(null));
            window.setBounds(initial);
         });
      steps.add([window, initial, saved]() mutable {
            (void)verdict(sized(window.bounds(), initial.width(), initial.height(), 2.0_sd), "limits cleared"_s,
                          window.bounds().toString());
            saved.get() = window.saveGeometry();
            System::out.println("SELFTEST saved "_s + saved.get());
            window.setBounds(Rectangle(initial.x(), initial.y(), 700.0_sd, 500.0_sd));
         });
      steps.add([window, saved]() mutable {
            (void)verdict(sized(window.bounds(), 700.0_sd, 500.0_sd, 2.0_sd), "resized before restoring"_s,
                          window.bounds().toString());
            (void)verdict(window.restoreGeometry(saved.get()), "restoreGeometry accepts the saved text"_s, saved.get());
         });
      steps.add([window, initial]() mutable {
            (void)verdict(sized(window.bounds(), initial.width(), initial.height(), 2.0_sd),
                          "restored to the saved size"_s, window.bounds().toString());
            (void)window.restoreGeometry("srishti-window/1 100 -200 640 480 0 0"_s);
         });
      steps.add([window, work, initial]() mutable {
            const Rectangle now = window.bounds();

            (void)verdict(now.y() >= work.y() && sized(now, 640.0_sd, 480.0_sd, 2.0_sd),
                          "a placement with its title bar off screen is brought back"_s, now.toString());
            window.setBounds(initial);
         });
      steps.add([window]() mutable {
            window.setMaximized(true);
         });
      steps.add([window, initial]() mutable {
            // The text is "srishti-window/2;bounds=x%2Cy%2Cw%2Ch;maximized=1;...": its form is versioned and no part of
            // the contract, so the demo reads only the two fields it checks, and a value's commas come escaped.
            const String text    = window.saveGeometry();
            Array<String> fields = text.split(";"_s);
            sbool normal         = false;
            sbool zoomed         = false;

            for (sint i = 0_si; i < fields.length(); ++i) {
               if (fields[i].startsWith("bounds="_s)) {
                  Array<String> box = fields[i].substring(7_si).replace("%2C"_s, ","_s).split(","_s);

                  normal = box.length() == 4_si &&
                           Math::abs(Double::parseDouble(box[2_si]) - initial.width()) <= 2.0_sd &&
                           Math::abs(Double::parseDouble(box[3_si]) - initial.height()) <= 2.0_sd;
               }
               zoomed = zoomed || fields[i].equals("maximized=1"_s);
            }
            (void)verdict(window.isMaximized() && normal && zoomed,
                          "a maximized window saves its normal size and the maximized flag"_s, text);
            window.setMaximized(false);
         });
      steps.add([window]() mutable {
            window.minimize();
         });
      steps.add([window]() mutable {
            window.activate();
            (void)verdict(true, "minimize then activate ran without error"_s, "look for the window back on top"_s);
         });
      steps.add([shell]() mutable {
            shell->setStatusText("self-test finished"_s);
            System::out.println("SELFTEST done"_s);
            Application::exit();
         });
      runSteps(steps.releaseAsArray(), 0_si);
   }

   static void runSteps(Array<Function<void()> > steps, sint at) {
      if (at >= steps.length()) {
         return;
      }
      later(1200_sl, [steps, at]() mutable {
            try {
               steps[at].apply();
            } catch (const Throwable& failure) {
               (void)verdict(false, String::format("step {} threw"_s, at), failure.toString());
            }
            runSteps(steps, at + 1_si);
         });
   }

   // ---- Helpers ---------------------------------------------------------------------------------------

   /** @brief A button whose action returns the line the status bar shows. */
   static SafePointer<Component> button(SafePointer<SrishtiWindow> shell, const String& caption,
                                        Function<String()> act) {
      SafePointer<Button>        made = SafePointer<Button>::create(caption);
      WeakPointer<SrishtiWindow> weak = shell;

      (void)made->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                      [weak, act](SafePointer<Event>) mutable {
            const String said = act.apply();
            SafePointer<SrishtiWindow> held = weak.lock();

            if (held) {
               held->setStatusText(said);
            }
         }));
      return(made);
   }

   /** @brief Runs @p task on the UI thread after @p millis. */
   static void later(slong millis, Function<void()> task) {
      EventQueue          owner  = EventQueue::current();
      SafePointer<Thread> waiter = Thread::of([millis, task, owner]() mutable {
            Thread::sleep(millis);
            owner.invokeLater(task);
         });

      waiter->start();
      waiter->detach();
   }

   static SafePointer<Column> page() {
      SafePointer<Column> body = SafePointer<Column>::create(10.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      return(body);
   }

   static SafePointer<Component> heading(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setHeading(true);
      return(label);
   }

   /**
    * @brief @p page in a column, which keeps the margin the page asks for, in a scroll view: a tab's page is laid
    * over the pane as it is, and the gestures page is taller than the window.
    */
   static SafePointer<Component> inset(SafePointer<Component> page) {
      SafePointer<Column> holder = SafePointer<Column>::create(0.0_sd);

      holder->addChild(page);
      SafePointer<ScrollView> scroll = SafePointer<ScrollView>::create(SafePointer<Component>(holder));

      scroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      return(SafePointer<Component>(scroll));
   }

   /**
    * @brief A note in the secondary tone, broken into lines of about ninety characters at the spaces between
    * words: a label is one line, and a note that ran past the window's edge was cut off there.
    */
   static SafePointer<Component> note(const String& text) {
      const sint          wanted = 90_si;
      SafePointer<Column> lines  = SafePointer<Column>::create(2.0_sd);
      String rest = text;

      while (!rest.isEmpty()) {
         sint cut = rest.length();

         if (cut > wanted) {
            cut = rest.lastIndexOf(' ', wanted);
            cut = cut > 0_si ? cut : rest.length();
         }
         SafePointer<Label> line = SafePointer<Label>::create(rest.substring(0_si, cut).trim());

         line->setSecondary(true);
         lines->addChild(SafePointer<Component>(line));
         rest = rest.substring(cut).trim();
      }
      return(SafePointer<Component>(lines));
   }
};
} // namespace com::example::ui::windows

SRISHTI_UI_MAIN(com::example::ui::windows::DesktopFeaturesDemo)
