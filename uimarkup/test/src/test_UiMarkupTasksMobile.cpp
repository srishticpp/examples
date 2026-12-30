// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_UiMarkupTasksMobile.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the Tasks mobile application: it loads from its resources alone, navigates,
 *              edits and validates a task through its bindings, follows the language into Arabic and right to left,
 *              switches the appearance, answers the close request, and fits a phone in either orientation.
 */

#include "com/example/uimarkup/mobile/MobileResources.hpp"
#include "com/example/uimarkup/mobile/Task.hpp"
#include "com/example/uimarkup/mobile/TasksApp.hpp"
#include "com/example/uimarkup/mobile/TasksController.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Locale.hpp"
#include "com/srishticpp/lang/Properties.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/FocusManager.hpp"
#include "com/srishticpp/ui/LayoutDirection.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/EmptyState.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/ListView.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/control/TextArea.hpp"
#include "com/srishticpp/ui/control/TextField.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/util/ResourceBundle.hpp"
#include "com/srishticpp/ui/theme/Theme.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"
#include "com/srishticpp/ui/theme/ThemeMode.hpp"

using namespace com::srishticpp::lang;
using com::example::uimarkup::mobile::MobileResources;
using com::example::uimarkup::mobile::Task;
using com::example::uimarkup::mobile::TasksApp;
using com::example::uimarkup::mobile::TasksController;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::FocusManager;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::LayoutDirection;
using com::srishticpp::ui::UiStrings;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::EmptyState;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::ListView;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::control::TextArea;
using com::srishticpp::ui::control::TextField;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::util::ResourceBundle;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::theme::Theme;
using com::srishticpp::ui::theme::ThemeManager;
using com::srishticpp::ui::theme::ThemeMode;

namespace {
/// Checks over the loaded Tasks window.
class TasksCheck final {
public:
   TasksCheck() = delete;

   /// The view the window shows (ui/app.xml) over the application's controller and style sheet, as the window
   /// document has them, for the robot's window to show: so every gesture enters through the window's own input path.
   static String harness() {
      return("<Column xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
             "        xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
             "        xmlns:app=\"cpp:com::example::uimarkup::mobile\"\n"
             "        s:controller=\"app:TasksController\" s:stylesheets=\"@style/ui/mobile.css\">\n"
             "   <s:include s:id=\"app\" source=\"ui/app.xml\" Column.grow=\"1\"/>\n"
             "</Column>\n"_s);
   }

   /// Runs @p test on the UI thread of a headless application in English, the view shown in a phone-sized window,
   /// and leaves the strings, the theme and the locale as it found them.
   static void onView(Function<void(UiRobot, LoadedUi)> test) {
      DynamicArray<LoadedUi> held;   // a copy shares it: the content's load reaches the test

      UiTest::run(Size(390.0_sd, 760.0_sd), Function<SafePointer<Component>()>([held]() mutable {
            prepare();
            held.add(MarkupLoader(MarkupLoadOptions().withOpener(MobileResources::opener()))
                     .loadDocument(harness(), "test/harness.xml"_s,
                                   MarkupLoadOptions().withOpener(MobileResources::opener())));
            return(SafePointer<Component>(held[0_si].component()));
         }), Function<void(UiRobot)>([test, held](UiRobot robot) mutable {
            robot.settle();
            try {
               test.apply(robot, held[0_si]);
            } catch (...) {
               restore();   // a failed test leaves no Arabic, no pinned theme, for the next one
               throw;
            }
            restore();
         }));
   }

   /// Runs @p test on the UI thread of a headless application in English, with nothing shown: the test opens the
   /// application's own window.
   static void onUiThread(Function<void(UiRobot)> test) {
      UiTest::run(Function<SafePointer<Component>()>([]() {
            prepare();
            return(SafePointer<Component>(SafePointer<Column>::create()));
         }), Function<void(UiRobot)>([test](UiRobot robot) mutable {
            try {
               test.apply(robot);
            } catch (...) {
               restore();
               throw;
            }
            restore();
         }));
   }

   static void prepare() {
      TasksApp::registerTypes();
      TasksApp::installTranslations();
      UiStrings::setLocale(Locale::ENGLISH());
   }

   static void restore() {
      UiStrings::setProvider(SafePointer<ResourceBundle>(null));
      UiStrings::clearLocale();
      ThemeManager::reset();
   }

   /// The application's own window, loaded and shown, settled.
   static LoadedUi open(UiRobot& robot) {
      const LoadedUi loaded = TasksApp::load();

      TasksApp::open(loaded);
      robot.settle();
      return(loaded);
   }

   static SafePointer<TasksController> controller(const LoadedUi& loaded) {
      return(Class::tryCast<TasksController>(loaded.controller()));
   }

   template<typename T>
   static SafePointer<T> find(const LoadedUi& loaded, const String& path) {
      return(loaded.lookup<T>(path));
   }

   static Rectangle inWindow(const SafePointer<Component>& component) {
      const Rectangle local  = component->bounds();
      const Point     origin = component->localToWindow(Point(0.0_sd, 0.0_sd));

      return(Rectangle(origin.x(), origin.y(), local.width(), local.height()));
   }

   /// Whether @p component and every ancestor show.
   static sbool shown(const SafePointer<Component>& component) {
      for (SafePointer<Component> at = component; !at.isNull(); at = SafePointer<Component>(at->parent())) {
         if (!at->isVisible()) {
            return(false);
         }
      }
      return(true);
   }

   /// Every shown component under @p component that reaches outside @p area, named with where it is. A scroll view's
   /// content may run past it, so its content is not asked.
   static void outside(const SafePointer<Component>& component, const Rectangle& area, DynamicArray<String>& found) {
      if (!component->isVisible()) {
         return;
      }
      const Rectangle   at    = inWindow(component);
      constexpr sdouble slack = 0.5_sd;

      if (at.x() < area.x() - slack || at.y() < area.y() - slack || at.right() > area.right() + slack ||
          at.bottom() > area.bottom() + slack) {
         found.add(String::format("{} at {}"_s, component->getClass().getSimpleName(), at));
      }
      const SafePointer<Container> container = Class::tryCast<Container>(component);

      if (!container.isNull() && component->getClass().getSimpleName() != "ScrollView"_s) {
         for (const SafePointer<Component>& child : container->children()) {
            outside(child, area, found);
         }
      }
   }

   /// The keys a properties resource holds.
   static Properties keysOf(const String& name) {
      Properties properties;

      properties.load(MobileResources::opener().apply(name).get());
      return(properties);
   }

   /// Every `%key` written in the documents.
   static DynamicArray<String> documentKeys() {
      DynamicArray<String> keys;

      for (const String& name : MobileResources::names()) {
         if (!name.endsWith(".xml"_s)) {
            continue;
         }
         const String text = MobileResources::text(name);
         sint         at   = text.indexOf("\"%"_s);

         while (at >= 0_si) {
            const sint end = text.indexOf("\""_s, at + 2_si);

            keys.add(text.substring(at + 2_si, end));
            at = text.indexOf("\"%"_s, end + 1_si);
         }
      }
      return(keys);
   }
};
} // namespace

// The window opens on the list: three sample tasks, the summary, the bottom bar, and no Back.
TEST(UiMarkupTasksMobileTest, OpensOnTheTaskList) {
   TasksCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = TasksCheck::open(robot);
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);
      const SafePointer<ListView<Task> > list = TasksCheck::find<ListView<Task> >(loaded, "app/tasks/taskList"_s);

      ASSERT_FALSE(controller.isNull());
      EXPECT_EQ(list->model()->size(), 3_si);
      EXPECT_EQ(controller->summaryProperty().get(), "3 tasks, 1 done"_s);
      EXPECT_EQ(controller->pageTitleProperty().get(), "Tasks"_s);
      EXPECT_TRUE(TasksCheck::shown(SafePointer<Component>(list)));
      EXPECT_TRUE(TasksCheck::shown(TasksCheck::find<Component>(loaded, "app/navigation"_s)));
      EXPECT_FALSE(TasksCheck::shown(SafePointer<Component>(TasksCheck::find<Button>(loaded, "app/back"_s))));
      EXPECT_FALSE(TasksCheck::shown(SafePointer<Component>(
                                        TasksCheck::find<TextField>(loaded, "app/detail/titleField"_s))));
      loaded.window().close();
   }));
}

// A tap on a row pushes its detail page: the draft holds the task, Back shows and the bar hides; Back pops, and the
// same row opens again.
TEST(UiMarkupTasksMobileTest, ATapOnARowPushesItsDetailAndBackPopsIt) {
   TasksCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);
      SafePointer<ListView<Task> > list       = TasksCheck::find<ListView<Task> >(loaded, "app/tasks/taskList"_s);
      const Rectangle row = TasksCheck::inWindow(SafePointer<Component>(list));

      for (sint round = 0_si; round < 2_si; ++round) {
         robot.clickAt(Point(row.x() + row.width() / 2.0_sd, row.y() + 20.0_sd));
         robot.settle();
         EXPECT_TRUE(controller->onDetailProperty().get());
         EXPECT_EQ(controller->draftTitleProperty().get(), "Buy groceries"_s);
         EXPECT_EQ(controller->pageTitleProperty().get(), "Edit task"_s);
         EXPECT_TRUE(TasksCheck::shown(SafePointer<Component>(TasksCheck::find<Button>(loaded, "app/back"_s))));
         EXPECT_FALSE(TasksCheck::shown(TasksCheck::find<Component>(loaded, "app/navigation"_s)));
         const SafePointer<Button> remove = TasksCheck::find<Button>(loaded, "app/detail/delete"_s);

         EXPECT_TRUE(TasksCheck::shown(SafePointer<Component>(remove)));
         robot.click(SafePointer<Component>(TasksCheck::find<Button>(loaded, "app/back"_s)));
         robot.settle();
         EXPECT_TRUE(controller->onTasksProperty().get());
         EXPECT_EQ(list->selectedIndex(), -1_si);
         EXPECT_EQ(list->focusedIndex(), -1_si);   // no row left tinted as current
      }
   }));
}

// A keyboard reader moves through the list with the arrows, which choose rows without opening them, and opens one with
// Enter: every row is reachable. Opening an arrow's row at once left only the first, the second and the last rows
// reachable, since the list came back with no current row. The focus moves onto the detail page and back, and Back
// leaves the reader on the row they opened.
TEST(UiMarkupTasksMobileTest, EveryRowOpensFromTheKeyboardAndBackKeepsTheReadersPlace) {
   TasksCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);
      SafePointer<ListView<Task> > list       = TasksCheck::find<ListView<Task> >(loaded, "app/tasks/taskList"_s);
      const SafePointer<Button>    back       = TasksCheck::find<Button>(loaded, "app/back"_s);
      FocusManager focus = robot.window().focusManager();

      // A fourth task, so the third is a middle row.
      robot.click(SafePointer<Component>(TasksCheck::find<Button>(loaded, "app/tasks/add"_s)));
      robot.settle();
      robot.type("Fourth"_s);
      robot.click(SafePointer<Component>(TasksCheck::find<Button>(loaded, "app/detail/save"_s)));
      robot.settle();
      ASSERT_EQ(list->model()->size(), 4_si);

      (void)focus.requestFocus(SafePointer<Component>(list));
      robot.pressKey("Home"_s);
      robot.pressKey("ArrowDown"_s);
      robot.pressKey("ArrowDown"_s);
      robot.settle();
      EXPECT_TRUE(controller->onTasksProperty().get());   // the arrows moved, and opened nothing
      ASSERT_EQ(list->focusedIndex(), 2_si);
      robot.pressKey("Enter"_s);
      robot.settle();
      ASSERT_TRUE(controller->onDetailProperty().get());
      EXPECT_EQ(controller->draftTitleProperty().get(), list->model()->get(2_si).titleProperty().get());
      EXPECT_EQ(focus.focusedComponent().getPointer(), back.getPointer());
      robot.pressKey("ArrowDown"_s);
      robot.pressKey("End"_s);
      robot.settle();
      EXPECT_EQ(list->focusedIndex(), 2_si);   // the hidden list took none of them
      robot.pressKey("Enter"_s);
      robot.settle();
      EXPECT_TRUE(controller->onTasksProperty().get());
      EXPECT_EQ(focus.focusedComponent().getPointer(), list.getPointer());
      EXPECT_EQ(list->focusedIndex(), 2_si);   // back on the row the reader opened
      EXPECT_EQ(list->selectedIndex(), -1_si);
      robot.pressKey("ArrowDown"_s);
      robot.pressKey("Enter"_s);
      robot.settle();
      ASSERT_TRUE(controller->onDetailProperty().get());
      EXPECT_EQ(controller->draftTitleProperty().get(), "Fourth"_s);
   }));
}

// Typed text reaches the draft through the two-way binding; an empty title is refused with a message and a disabled
// Save, a valid one saves into the task, whose row follows.
TEST(UiMarkupTasksMobileTest, TheTitleIsValidatedAsItIsTypedAndSaveWritesTheTask) {
   TasksCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);
      SafePointer<ListView<Task> > list       = TasksCheck::find<ListView<Task> >(loaded, "app/tasks/taskList"_s);
      SafePointer<TextField>       title      = TasksCheck::find<TextField>(loaded, "app/detail/titleField"_s);
      SafePointer<Button>          save       = TasksCheck::find<Button>(loaded, "app/detail/save"_s);
      SafePointer<Label>           error      = TasksCheck::find<Label>(loaded, "app/detail/titleError"_s);

      list->selectIndex(1_si);
      robot.settle();
      ASSERT_TRUE(controller->onDetailProperty().get());
      EXPECT_FALSE(TasksCheck::shown(SafePointer<Component>(error)));
      EXPECT_TRUE(save->isEnabled());
      robot.click(SafePointer<Component>(title));
      title->selectAll();
      robot.pressKey("Backspace"_s);
      robot.settle();
      EXPECT_EQ(controller->draftTitleProperty().get(), String::EMPTY);
      EXPECT_TRUE(TasksCheck::shown(SafePointer<Component>(error)));
      EXPECT_EQ(error->text(), "A title is required"_s);
      EXPECT_FALSE(save->isEnabled());
      robot.type("Call the electrician"_s);
      robot.settle();
      EXPECT_FALSE(TasksCheck::shown(SafePointer<Component>(error)));
      EXPECT_TRUE(save->isEnabled());
      robot.click(SafePointer<Component>(save));
      robot.settle();
      EXPECT_TRUE(controller->onTasksProperty().get());
      EXPECT_EQ(list->model()->get(1_si).titleProperty().get(), "Call the electrician"_s);
   }));
}

// A title past its limit, and notes past theirs, each refuse Save with a message saying the limit.
TEST(UiMarkupTasksMobileTest, TitlesAndNotesPastTheirLimitsAreRefused) {
   TasksCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);

      controller->addTask();
      robot.settle();
      controller->draftTitleProperty().set(String("x"_s).repeat(TasksController::TITLE_LIMIT));
      EXPECT_TRUE(controller->canSaveProperty().get());
      controller->draftTitleProperty().set(String("x"_s).repeat(TasksController::TITLE_LIMIT + 1_si));
      EXPECT_FALSE(controller->canSaveProperty().get());
      EXPECT_EQ(controller->titleErrorProperty().get(), "Keep the title to 60 characters"_s);
      // Characters, not bytes: sixty Arabic letters are a valid title.
      controller->draftTitleProperty().set(String(u8"م"_s).repeat(TasksController::TITLE_LIMIT));
      EXPECT_TRUE(controller->canSaveProperty().get());
      controller->draftNotesProperty().set(String("n"_s).repeat(TasksController::NOTES_LIMIT));
      EXPECT_TRUE(controller->canSaveProperty().get());
      EXPECT_EQ(controller->notesCountProperty().get(), "200 of 200 characters"_s);
      controller->draftNotesProperty().set(String("n"_s).repeat(TasksController::NOTES_LIMIT + 1_si));
      EXPECT_FALSE(controller->canSaveProperty().get());
      EXPECT_EQ(controller->notesCountProperty().get(), "Keep the notes to 200 characters"_s);
      // Past the limit the count is an error, shown as the title's is, rather than a grey line among the rest.
      EXPECT_TRUE(controller->notesInvalidProperty().get());
      EXPECT_TRUE(TasksCheck::shown(SafePointer<Component>(TasksCheck::find<Label>(loaded, "app/detail/notesError"_s))));
      EXPECT_FALSE(TasksCheck::shown(SafePointer<Component>(TasksCheck::find<Label>(loaded, "app/detail/notesCount"_s))));
      controller->save();
      EXPECT_TRUE(controller->onDetailProperty().get());   // refused: the page stays
   }));
}

// New task opens an empty draft with the focus in its title and no error yet; Save adds it and the summary follows.
TEST(UiMarkupTasksMobileTest, NewTaskFocusesTheTitleAndSaveAddsIt) {
   TasksCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);
      SafePointer<TextField> title            = TasksCheck::find<TextField>(loaded, "app/detail/titleField"_s);

      robot.click(SafePointer<Component>(TasksCheck::find<Button>(loaded, "app/tasks/add"_s)));
      robot.settle();
      EXPECT_EQ(controller->pageTitleProperty().get(), "New task"_s);
      EXPECT_EQ(robot.window().focusManager().focusedComponent().getPointer(), title.getPointer());
      EXPECT_FALSE(controller->titleInvalidProperty().get());
      EXPECT_FALSE(controller->canSaveProperty().get());
      EXPECT_FALSE(TasksCheck::shown(SafePointer<Component>(TasksCheck::find<Button>(loaded, "app/detail/delete"_s))));
      robot.type("Water the plants"_s);
      robot.click(SafePointer<Component>(TasksCheck::find<Button>(loaded, "app/detail/save"_s)));
      robot.settle();
      EXPECT_EQ(controller->summaryProperty().get(), "4 tasks, 1 done"_s);
      EXPECT_EQ(controller->tasksProperty().get()->get(3_si).titleProperty().get(), "Water the plants"_s);
   }));
}

// Delete takes the task out; with none left the list gives way to the empty state, and Reset brings the samples back.
TEST(UiMarkupTasksMobileTest, DeletingEveryTaskShowsTheEmptyStateAndResetRestores) {
   TasksCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);
      SafePointer<ListView<Task> > list       = TasksCheck::find<ListView<Task> >(loaded, "app/tasks/taskList"_s);

      for (sint remaining = 3_si; remaining > 0_si; --remaining) {
         list->selectIndex(0_si);
         robot.settle();
         ASSERT_TRUE(controller->onDetailProperty().get()) << String::format("{} left"_s, remaining);
         robot.click(SafePointer<Component>(TasksCheck::find<Button>(loaded, "app/detail/delete"_s)));
         robot.settle();
         ASSERT_EQ(list->model()->size(), remaining - 1_si);
         ASSERT_TRUE(controller->onTasksProperty().get());
      }
      EXPECT_EQ(controller->summaryProperty().get(), "0 tasks, 0 done"_s);
      EXPECT_FALSE(TasksCheck::shown(SafePointer<Component>(list)));
      EXPECT_TRUE(TasksCheck::shown(SafePointer<Component>(TasksCheck::find<EmptyState>(loaded, "app/tasks/empty"_s))));
      // The list hid with its last task, and the focus did not stay on it: it is on Add, which is in sight.
      EXPECT_EQ(robot.window().focusManager().focusedComponent().getPointer(),
                TasksCheck::find<Button>(loaded, "app/tasks/add"_s).getPointer());
      controller->showSettings();
      robot.settle();
      robot.click(SafePointer<Component>(TasksCheck::find<Button>(loaded, "app/settings/reset"_s)));
      robot.settle();
      EXPECT_TRUE(controller->onTasksProperty().get());
      EXPECT_EQ(list->model()->size(), 3_si);
      EXPECT_TRUE(TasksCheck::shown(SafePointer<Component>(list)));
   }));
}

// The appearance switch starts from the palette shown. It read the theme's name for "dark", and a high-contrast theme,
// dark with a name that says nothing of it, opened with the switch off.
TEST(UiMarkupTasksMobileTest, TheAppearanceSwitchStartsFromThePaletteShown) {
   TasksCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      ThemeManager::setTheme(Theme::highContrast());
      const LoadedUi loaded = TasksCheck::open(robot);

      EXPECT_TRUE(TasksCheck::controller(loaded)->darkAppearanceProperty().get());
      loaded.window().close();
   }));
}

// The bottom bar switches sections; Settings reads what the window reports.
TEST(UiMarkupTasksMobileTest, TheBottomBarSwitchesSections) {
   TasksCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);

      robot.click(SafePointer<Component>(TasksCheck::find<Button>(loaded, "app/settingsTab"_s)));
      robot.settle();
      EXPECT_TRUE(controller->onSettingsProperty().get());
      EXPECT_EQ(controller->pageTitleProperty().get(), "Settings"_s);
      EXPECT_TRUE(controller->safeAreaTextProperty().get().startsWith("Safe area: top 0"_s));
      EXPECT_TRUE(controller->orientationTextProperty().get().startsWith("Portrait"_s));
      const SafePointer<ListView<Task> > list = TasksCheck::find<ListView<Task> >(loaded, "app/tasks/taskList"_s);

      EXPECT_FALSE(TasksCheck::shown(SafePointer<Component>(list)));
      robot.click(SafePointer<Component>(TasksCheck::find<Button>(loaded, "app/tasksTab"_s)));
      robot.settle();
      EXPECT_TRUE(controller->onTasksProperty().get());
   }));
}

// The system's Back -- the window's close request -- pops a pushed page and keeps the window; with none pushed it
// lets the window close.
TEST(UiMarkupTasksMobileTest, TheCloseRequestPopsAPushedPageAndLeavesSettingsFirst) {
   TasksCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = TasksCheck::open(robot);
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);
      SafePointer<SrishtiWindow> shell        = loaded.root<SafePointer<SrishtiWindow> >();

      controller->addTask();
      robot.settle();
      EXPECT_FALSE(shell->requestClose());
      EXPECT_TRUE(controller->onTasksProperty().get());
      // Settings goes back to the list, the section the application starts on, before Back closes it.
      controller->showSettings();
      robot.settle();
      EXPECT_FALSE(shell->requestClose());
      EXPECT_TRUE(controller->onTasksProperty().get());
      EXPECT_TRUE(shell->requestClose());
   }));
}

// Arabic: every string the documents and the controller show is the Arabic one, the application turns right to
// left, and English turns it back.
TEST(UiMarkupTasksMobileTest, ArabicTranslatesAndTurnsRightToLeft) {
   TasksCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);
      SafePointer<Button> add = TasksCheck::find<Button>(loaded, "app/tasks/add"_s);

      controller->languageProperty().set(1_si);
      robot.settle();
      EXPECT_EQ(Application::layoutDirection(), LayoutDirection::RIGHT_TO_LEFT);
      EXPECT_EQ(add->text(), u8"مهمة جديدة"_s);
      EXPECT_EQ(controller->pageTitleProperty().get(), u8"المهام"_s);
      EXPECT_TRUE(controller->summaryProperty().get().startsWith(u8"3 مهام"_s));
      // Right to left, New task is at the start of its row: the left.
      const Rectangle row = TasksCheck::inWindow(SafePointer<Component>(add->parent()));

      EXPECT_LT(TasksCheck::inWindow(SafePointer<Component>(add)).x(), row.x() + row.width() / 2.0_sd);
      controller->languageProperty().set(0_si);
      robot.settle();
      EXPECT_EQ(Application::layoutDirection(), LayoutDirection::LEFT_TO_RIGHT);
      EXPECT_EQ(add->text(), "New task"_s);
   }));
}

// The language segments are driven by the pointer as well: a tap on the second chooses Arabic.
TEST(UiMarkupTasksMobileTest, TappingTheArabicSegmentChoosesArabic) {
   TasksCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);

      controller->showSettings();
      robot.settle();
      const Rectangle language = TasksCheck::inWindow(TasksCheck::find<Component>(loaded, "app/settings/language"_s));

      robot.clickAt(Point(language.x() + language.width() * 0.75_sd, language.y() + language.height() / 2.0_sd));
      robot.settle();
      EXPECT_EQ(controller->languageProperty().get(), 1_si);
      EXPECT_EQ(UiStrings::locale().getLanguage(), "ar"_s);
      EXPECT_EQ(controller->pageTitleProperty().get(), u8"الإعدادات"_s);
   }));
}

// The appearance switch pins dark and light; the one style sheet names only theme tokens, so it serves both.
TEST(UiMarkupTasksMobileTest, TheAppearanceSwitchPinsDarkAndLight) {
   TasksCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);

      controller->darkAppearanceProperty().set(true);
      robot.settle();
      EXPECT_EQ(ThemeManager::mode(), ThemeMode::DARK);
      controller->darkAppearanceProperty().set(false);
      robot.settle();
      EXPECT_EQ(ThemeManager::mode(), ThemeMode::LIGHT);
      const String sheet = MobileResources::text("ui/mobile.css"_s);

      EXPECT_FALSE(sheet.contains(": #"_s));   // no colour of its own
      EXPECT_TRUE(sheet.contains("var(--"_s));
   }));
}

// Every page fits a phone, upright and turned: nothing reaches past the window, and the pages that can run long
// scroll rather than spill.
TEST(UiMarkupTasksMobileTest, EveryPageFitsAPhoneInEitherOrientation) {
   TasksCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<TasksController> controller = TasksCheck::controller(loaded);
      Window window = robot.window();
      const Array<Rectangle> shapes = Array<Rectangle>::of(Rectangle(0.0_sd, 0.0_sd, 390.0_sd, 760.0_sd),
                                                           Rectangle(0.0_sd, 0.0_sd, 760.0_sd, 390.0_sd),
                                                           Rectangle(0.0_sd, 0.0_sd, 320.0_sd, 560.0_sd));

      for (const Rectangle& shape : shapes) {
         window.setBounds(shape);
         robot.settle();
         for (sint page = 0_si; page < 3_si; ++page) {
            if (page == 0_si) {
               controller->showTasks();
            } else if (page == 1_si) {
               controller->addTask();
            } else {
               controller->back();
               controller->showSettings();
            }
            robot.settle();
            DynamicArray<String> found;

            TasksCheck::outside(loaded.component(), TasksCheck::inWindow(loaded.component()), found);
            EXPECT_EQ(found.size(), 0_si) << String::format("{} at {}: {}"_s, page, shape,
                                                            String::join(", "_s, found.releaseAsArray()));
         }
         EXPECT_EQ(controller->orientationTextProperty().get().startsWith("Landscape"_s),
                   shape.width() > shape.height());
      }
   }));
}

// Resources come through the opener alone: every one named is there, a name it does not hold is not found, and
// every %key a document uses is translated in English and Arabic.
TEST(UiMarkupTasksMobileTest, EveryResourceAndEveryKeyIsThere) {
   Function<SafePointer<InputStream>(String)> opener = MobileResources::opener();

   EXPECT_GE(MobileResources::names().length(), 7_si);
   for (const String& name : MobileResources::names()) {
      EXPECT_FALSE(opener.apply(name).isNull()) << name;
   }
   EXPECT_TRUE(opener.apply("ui/missing.xml"_s).isNull());
   EXPECT_TRUE(opener.apply("../ui/main.xml"_s).isNull());
   const Properties           english = TasksCheck::keysOf("i18n/Messages.properties"_s);
   const Properties           arabic  = TasksCheck::keysOf("i18n/Messages_ar.properties"_s);
   const DynamicArray<String> keys    = TasksCheck::documentKeys();

   EXPECT_GT(keys.size(), 10_si);
   for (const String& key : keys) {
      EXPECT_FALSE(english.getProperty(key).isNull()) << key;
      EXPECT_FALSE(arabic.getProperty(key).isNull()) << key;
   }
   for (const String& key : english.propertyNames()) {
      // Plural families differ by language; every other key is in both.
      if (!key.contains(".summary."_s)) {
         EXPECT_FALSE(arabic.getProperty(key).isNull()) << key;
      }
   }
}

// In landscape a phone's keyboard leaves room for little more than the header: the header steps aside then, so the
// field being typed in keeps its place in view.
TEST(UiMarkupTasksMobileTest, TheHeaderStepsAsideWhenTheKeyboardLeavesLittleRoom) {
   EXPECT_TRUE(TasksController::headerFits(760.0_sd, 0.0_sd));      // no keyboard
   EXPECT_TRUE(TasksController::headerFits(760.0_sd, 300.0_sd));    // upright: room to spare
   EXPECT_FALSE(TasksController::headerFits(411.0_sd, 280.0_sd));   // turned: the keyboard takes most of it
   EXPECT_TRUE(TasksController::headerFits(411.0_sd, 171.0_sd));    // exactly the room the header needs
}
