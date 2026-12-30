// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_CustomersExample.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the customer management example, driven through its own window: the table's cell
 *              templates, the search, the detail form and its validation, undoable adding, editing and deleting, the
 *              commands' state, and its languages.
 */

#include "com/example/uimarkup/customers/Customer.hpp"
#include "com/example/uimarkup/customers/CustomerChange.hpp"
#include "com/example/uimarkup/customers/CustomerDirectory.hpp"
#include "com/example/uimarkup/customers/CustomersController.hpp"
#include "com/example/uimarkup/customers/CustomersWindow.hpp"
#include "com/srishticpp/io/ConfinedDirectory.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/IndexOutOfBoundsException.hpp"
#include "com/srishticpp/lang/Math.hpp"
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
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/Menu.hpp"
#include "com/srishticpp/ui/control/MenuBar.hpp"
#include "com/srishticpp/ui/control/MenuItem.hpp"
#include "com/srishticpp/ui/control/SearchField.hpp"
#include "com/srishticpp/ui/control/TableModel.hpp"
#include "com/srishticpp/ui/control/TableModelEvent.hpp"
#include "com/srishticpp/ui/control/TableView.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/control/TextField.hpp"
#include "com/srishticpp/ui/control/ToolBarArea.hpp"
#include "com/srishticpp/ui/event/KeyModifier.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::uimarkup::customers::Customer;
using com::example::uimarkup::customers::CustomerChange;
using com::example::uimarkup::customers::CustomerDirectory;
using com::example::uimarkup::customers::CustomersController;
using com::example::uimarkup::customers::CustomersWindow;
using com::srishticpp::io::ConfinedDirectory;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::LayoutDirection;
using com::srishticpp::ui::UiStrings;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::Menu;
using com::srishticpp::ui::control::MenuItem;
using com::srishticpp::ui::control::SearchField;
using com::srishticpp::ui::control::TableModel;
using com::srishticpp::ui::control::TableModelEvent;
using com::srishticpp::ui::control::TableView;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::control::TextField;
using com::srishticpp::ui::control::ToolBarArea;
using com::srishticpp::ui::event::KeyModifier;
using com::srishticpp::ui::event::KeyModifiers;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// What a customers test is handed: the window's document and its controller.
struct CustomersFixture {
   LoadedUi                         dLoaded { null };
   SafePointer<CustomersController> dController { null };

   /// Lets go of the document and its controller while the application still runs: what they hold is the UI
   /// thread's, and the fixture itself outlives UiTest::run().
   void release() {
      dController = null;
      dLoaded     = LoadedUi(null);
   }

   template<typename T>
   SafePointer<T> named(const String& id) const {
      return(dLoaded.lookup<T>(id));
   }

   SafePointer<Component> component(const String& id) const {
      return(dLoaded.lookup<Component>(id));
   }

   SafePointer<TableView<Customer> > table() const {
      return(dLoaded.lookup<TableView<Customer> >("table"_s));
   }

   /// The names the table shows, in its order.
   Array<String> shownNames() const {
      const SafePointer<TableModel<Customer> > model = table()->model();
      DynamicArray<String> names;

      for (sint row = 0_si; row < model->rowCount(); ++row) {
         names.add(model->get(row, 0_si).nameProperty().get());
      }
      return(names.releaseAsArray());
   }
};

/// Releases a fixture when the test ends, however it ends.
struct Released {
   CustomersFixture& dFixture;

   ~Released() {
      dFixture.release();
   }
};

/// Puts back what a test changed of the process: the strings, the theme and the direction.
struct Restored {
   ~Restored() {
      UiStrings::reset();
      ThemeManager::reset();
      Application::setLayoutDirection(LayoutDirection::INHERIT);
   }
};

/// Checks over the customer management example.
class CustomersCheck final {
public:
   CustomersCheck() = delete;

   /// Opens the window as the program does, from the files beside the test, and runs @p test against it.
   static void run(Function<void(UiRobot, CustomersFixture&)> test) {
      CustomersFixture fixture;

      UiTest::run(Function<Window()>([&fixture]() {
            const CustomersWindow::Opener opener = ConfinedDirectory(CustomersWindow::resourceDirectory()).opener();

            CustomersWindow::installStrings(opener);
            fixture.dLoaded = CustomersWindow::load(opener);
            CustomersWindow::open(fixture.dLoaded);
            return(fixture.dLoaded.window());
         }), Function<void(UiRobot)>([&fixture, test](UiRobot robot) mutable {
            const Released released { fixture };
            const Restored restored;

            fixture.dController = Class::tryCast<CustomersController>(fixture.dLoaded.controller());
            test.apply(robot, fixture);
         }));
   }

   /// The first visible label that shows exactly @p text; null when none does.
   static SafePointer<Component> label(UiRobot& robot, const String& text) {
      return(robot.find(Function<sbool(SafePointer<Component>)>([text](SafePointer<Component> each) {
            const SafePointer<Label> found = Class::tryCast<Label>(each);

            return (!found.isNull() && found->isVisible() && found->text().equals(text));
         })));
   }

   /// Replaces the text of @p field as a reader does: click, select everything, type.
   static void retype(UiRobot& robot, const SafePointer<Component>& field, const String& text) {
      robot.click(field);
      robot.pressKey("a"_s, KeyModifiers(KeyModifier::PRIMARY));
      for (sint i = 0_si; i < text.length(); ++i) {
         robot.type(text.substring(i, i + 1_si));
      }
   }

   static SafePointer<Component> focused(UiRobot& robot) {
      return(robot.window().focusManager().focusedComponent());
   }

   static Rectangle inWindow(const SafePointer<Component>& component) {
      const Rectangle local  = component->bounds();
      const Point     origin = component->localToWindow(Point(0.0_sd, 0.0_sd));

      return(Rectangle(origin.x(), origin.y(), local.width(), local.height()));
   }

   /// Every visible component under @p component that reaches outside @p area, the table's rows aside: a list
   /// realizes the rows its viewport shows and clips the last.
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

      if (!container.isNull() && Class::tryCast<TableView<Customer> >(component).isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            outside(child, area, found);
         }
      }
   }

   /// Every label whose text is still a resource key.
   static void unresolved(const SafePointer<Component>& component, DynamicArray<String>& found) {
      const SafePointer<Label> label = Class::tryCast<Label>(component);

      if (!label.isNull() && label->text().startsWith("customers."_s)) {
         found.add(label->text());
      }
      const SafePointer<Container> container = Class::tryCast<Container>(component);

      if (!container.isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            unresolved(child, found);
         }
      }
   }

   /// Every visible button under @p component, in the order they are found.
   static void buttons(const SafePointer<Component>& component, DynamicArray<SafePointer<Component> >& found) {
      if (!component->isVisible()) {
         return;
      }
      if (!Class::tryCast<Button>(component).isNull()) {
         found.add(component);
      }
      const SafePointer<Container> container = Class::tryCast<Container>(component);

      if (!container.isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            buttons(child, found);
         }
      }
   }

   /// The Edit button of the table's row @p row, counted from the top: the button its last column's template made.
   static SafePointer<Component> rowEditButton(const CustomersFixture& fixture, sint row) {
      DynamicArray<SafePointer<Component> > found;
      SafePointer<Component> answer { null };

      buttons(fixture.component("table"_s), found);
      // Realized rows are recycled, so a button's place in the tree is not its row's: the highest is the first row.
      for (sint rank = 0_si; rank <= row; ++rank) {
         SafePointer<Component> highest { null };

         for (const SafePointer<Component>& each : found) {
            const sdouble at = inWindow(each).y();

            if ((answer.isNull() || at > inWindow(answer).y()) && (highest.isNull() || at < inWindow(highest).y())) {
               highest = each;
            }
         }
         answer = highest;
      }
      return(answer);
   }

   static String fits(UiRobot& robot) {
      DynamicArray<String>         past;
      const SafePointer<Component> root = robot.window().content();

      outside(root, inWindow(root), past);
      return(String::join(", "_s, past.releaseAsArray()));
   }
};
} // namespace

// The window opens on the list: every customer, sorted by name, each cell from its column's template, worded. Every
// test here loads the document through CustomersWindow::load(), whose registerTypes() registers TableView<Customer>:
// without that, itemType="app:Customer" names no tag and the load throws before any test body runs.
TEST(CustomersExampleTest, TheListOpensSortedWordedAndWhole) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      DynamicArray<String> keys;

      CustomersCheck::unresolved(robot.window().content(), keys);
      EXPECT_EQ(String::join(", "_s, keys.releaseAsArray()), String::EMPTY);
      EXPECT_EQ(CustomersCheck::fits(robot), String::EMPTY);
      EXPECT_EQ(fixture.shownNames(), Array<String>::of("Amara Okafor"_s, "Bilal Haddad"_s, "Chen Wei"_s,
                                                        "Daniela Ruiz"_s, "Emil Lindqvist"_s, "Fatima Zahra"_s,
                                                        "Gopal Rao"_s, "Hana Sato"_s));
      EXPECT_EQ(fixture.named<Label>("count"_s)->text(), "Showing 8 customers of 8"_s);
      EXPECT_TRUE(fixture.component("listPage"_s)->isVisible());
      EXPECT_FALSE(fixture.component("detailPage"_s)->isVisible());
      EXPECT_FALSE(fixture.component("nothingFound"_s)->isVisible());
      // The cells are the templates' components, bound to each row's customer.
      EXPECT_FALSE(CustomersCheck::label(robot, "amara.okafor@example.com"_s).isNull());
      EXPECT_FALSE(CustomersCheck::label(robot, "Chengdu"_s).isNull());
      EXPECT_FALSE(CustomersCheck::label(robot, "Inactive"_s).isNull());
      // Nothing is chosen yet, so nothing that needs a choice may run.
      EXPECT_FALSE(fixture.component("editButton"_s)->isEnabled());
      EXPECT_FALSE(fixture.component("deleteButton"_s)->isEnabled());
      EXPECT_FALSE(fixture.dController->canChange());
      EXPECT_FALSE(fixture.dController->canUndo());
      EXPECT_TRUE(fixture.dController->canAdd());
   }));
}

// A field of a customer changed in the model reaches its cell through the binding, with no reload.
TEST(CustomersExampleTest, ACellFollowsItsCustomer) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      const Customer hana = fixture.dController->directory()->customerAt(7_si);

      hana.cityProperty().set("Kyoto"_s);
      robot.settle();
      EXPECT_FALSE(CustomersCheck::label(robot, "Kyoto"_s).isNull());
      EXPECT_TRUE(CustomersCheck::label(robot, "Sapporo"_s).isNull());
   }));
}

// The search filters through the proxy as it is typed, the count follows, nothing found shows the empty state, and
// Escape clears it.
TEST(CustomersExampleTest, TheSearchFiltersAsItIsTyped) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      robot.click(fixture.component("searchField"_s));
      robot.type("hyder"_s);
      EXPECT_EQ(fixture.dController->queryProperty().get(), "hyder"_s);
      EXPECT_EQ(fixture.shownNames(), Array<String>::of("Gopal Rao"_s));
      EXPECT_EQ(fixture.named<Label>("count"_s)->text(), "Showing 1 customer of 8"_s);
      robot.type("zzz"_s);
      EXPECT_EQ(fixture.table()->model()->rowCount(), 0_si);
      EXPECT_FALSE(fixture.component("table"_s)->isVisible());
      EXPECT_TRUE(fixture.component("nothingFound"_s)->isVisible());
      EXPECT_EQ(CustomersCheck::fits(robot), String::EMPTY);
      robot.pressKey("Escape"_s);
      EXPECT_EQ(fixture.named<SearchField>("searchField"_s)->text(), String::EMPTY);
      EXPECT_EQ(fixture.table()->model()->rowCount(), 8_si);
      EXPECT_TRUE(fixture.component("table"_s)->isVisible());
   }));
}

// A press on a row's label chooses the row, which enables Edit and Delete.
TEST(CustomersExampleTest, ChoosingARowEnablesEditAndDelete) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      robot.click(CustomersCheck::label(robot, "Bilal Haddad"_s));
      EXPECT_EQ(fixture.dController->chosen().nameProperty().get(), "Bilal Haddad"_s);
      EXPECT_TRUE(fixture.component("editButton"_s)->isEnabled());
      EXPECT_TRUE(fixture.component("deleteButton"_s)->isEnabled());
      EXPECT_TRUE(fixture.dController->canChange());
   }));
}

// A row's own Edit button opens that row's customer; Save applies the edit as one step that Ctrl+Z takes back and
// Ctrl+Shift+Z makes again.
TEST(CustomersExampleTest, AnEditIsSavedAndUndoneAndRedone) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      const Customer amara = fixture.dController->directory()->customerAt(0_si);

      robot.click(CustomersCheck::rowEditButton(fixture, 0_si));   // the first row's: Amara Okafor
      EXPECT_TRUE(fixture.component("detailPage"_s)->isVisible());
      EXPECT_FALSE(fixture.component("listPage"_s)->isVisible());
      EXPECT_EQ(fixture.named<Label>("detailTitle"_s)->text(), "Edit Amara Okafor"_s);
      EXPECT_EQ(fixture.named<TextField>("emailField"_s)->text(), "amara.okafor@example.com"_s);
      EXPECT_EQ(CustomersCheck::focused(robot), fixture.component("nameField"_s));
      // While the form shows, the list's commands may not run.
      EXPECT_FALSE(fixture.dController->canAdd());
      EXPECT_FALSE(fixture.dController->canChange());
      CustomersCheck::retype(robot, fixture.component("cityField"_s), "Abuja"_s);
      // The form edits a copy: the record keeps its city until Save.
      EXPECT_EQ(amara.cityProperty().get(), "Lagos"_s);
      robot.click(fixture.component("saveButton"_s));
      EXPECT_TRUE(fixture.component("listPage"_s)->isVisible());
      EXPECT_EQ(amara.cityProperty().get(), "Abuja"_s);
      EXPECT_FALSE(CustomersCheck::label(robot, "Abuja"_s).isNull());
      EXPECT_EQ(fixture.named<Label>("status"_s)->text(), "Saved Amara Okafor"_s);
      EXPECT_EQ(fixture.dController->chosen(), amara);
      EXPECT_TRUE(fixture.dController->canUndo());
      robot.pressKey("z"_s, KeyModifiers(KeyModifier::PRIMARY));
      EXPECT_EQ(amara.cityProperty().get(), "Lagos"_s);
      EXPECT_EQ(fixture.named<Label>("status"_s)->text(), "Undone: Edit Amara Okafor"_s);
      robot.pressKey("z"_s, KeyModifiers(KeyModifier::PRIMARY).with(KeyModifier::SHIFT));
      EXPECT_EQ(amara.cityProperty().get(), "Abuja"_s);
      EXPECT_EQ(fixture.named<Label>("status"_s)->text(), "Redone: Edit Amara Okafor"_s);
   }));
}

// A menu's shortcut works from the moment the window opens: the bar binds its items' shortcuts only when a menu is
// first opened, so CustomersWindow::open() installs them on the window, and Ctrl+N with no menu ever opened starts a
// new customer.
TEST(CustomersExampleTest, AMenuShortcutWorksBeforeAnyMenuIsOpened) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      EXPECT_TRUE(fixture.component("listPage"_s)->isVisible());
      robot.pressKey("n"_s, KeyModifiers(KeyModifier::PRIMARY));
      EXPECT_TRUE(fixture.component("detailPage"_s)->isVisible());
      EXPECT_EQ(fixture.named<Label>("detailTitle"_s)->text(), "New customer"_s);
   }));
}

// Renaming a customer moves its row to where the new name sorts.
TEST(CustomersExampleTest, ARenamedCustomerIsSortedAgain) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      robot.click(CustomersCheck::label(robot, "Amara Okafor"_s));
      robot.click(fixture.component("editButton"_s));
      CustomersCheck::retype(robot, fixture.component("nameField"_s), "Zainab Okafor"_s);
      robot.pressKey("Enter"_s);
      EXPECT_TRUE(fixture.component("listPage"_s)->isVisible());
      EXPECT_EQ(fixture.shownNames()[7_si], "Zainab Okafor"_s);
      EXPECT_EQ(fixture.dController->chosen().nameProperty().get(), "Zainab Okafor"_s);
   }));
}

// A new customer: Save with nothing is refused field by field; a malformed address is refused at commit; a good one
// adds the customer where its name sorts, and Undo takes it out again.
TEST(CustomersExampleTest, ANewCustomerIsValidatedAddedAndUndone) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      robot.click(fixture.component("newButton"_s));
      EXPECT_EQ(fixture.named<Label>("detailTitle"_s)->text(), "New customer"_s);
      EXPECT_EQ(fixture.named<TextField>("nameField"_s)->text(), String::EMPTY);
      robot.click(fixture.component("saveButton"_s));
      EXPECT_EQ(fixture.named<Label>("nameError"_s)->text(), "Enter the customer's name."_s);
      EXPECT_EQ(fixture.named<Label>("emailError"_s)->text(), "Enter an email address."_s);
      // Each error stands under a field wearing the error border: the name's as well as the email's.
      EXPECT_TRUE(fixture.named<TextField>("nameField"_s)->isCommitRefused());
      EXPECT_TRUE(fixture.named<TextField>("emailField"_s)->isCommitRefused());
      // The errors stand under their fields: a refused field is as wide as the others, not squeezed beside its error.
      EXPECT_EQ(fixture.component("nameField"_s)->bounds().width(), fixture.component("cityField"_s)->bounds().width());
      EXPECT_EQ(fixture.component("emailField"_s)->bounds().width(), fixture.component("cityField"_s)->bounds().width());
      // ... and its name stays level with it, rather than between the field and its error.
      const Rectangle caption = CustomersCheck::inWindow(CustomersCheck::label(robot, "Name"_s));
      const Rectangle field   = CustomersCheck::inWindow(fixture.component("nameField"_s));

      EXPECT_LT(Math::abs((caption.y() + caption.height() / 2.0_sd) - (field.y() + field.height() / 2.0_sd)), 2.0_sd);
      EXPECT_EQ(CustomersCheck::focused(robot), fixture.component("nameField"_s));
      CustomersCheck::retype(robot, fixture.component("nameField"_s), "Ines Duarte"_s);
      EXPECT_TRUE(fixture.named<Label>("nameError"_s)->text().isEmpty());
      EXPECT_FALSE(fixture.named<TextField>("nameField"_s)->isCommitRefused());
      CustomersCheck::retype(robot, fixture.component("emailField"_s), "ines@"_s);
      robot.pressKey("Enter"_s);
      EXPECT_TRUE(fixture.named<TextField>("emailField"_s)->isCommitRefused());
      EXPECT_EQ(fixture.named<Label>("emailError"_s)->text(), "An email address looks like name@example.com."_s);
      EXPECT_TRUE(fixture.component("detailPage"_s)->isVisible());
      robot.type("example.org"_s);
      robot.click(fixture.component("saveButton"_s));
      EXPECT_TRUE(fixture.component("listPage"_s)->isVisible());
      EXPECT_EQ(fixture.dController->directory()->rowCount(), 9_si);
      EXPECT_EQ(fixture.shownNames()[8_si], "Ines Duarte"_s);
      EXPECT_EQ(fixture.named<Label>("count"_s)->text(), "Showing 9 customers of 9"_s);
      EXPECT_EQ(fixture.named<Label>("status"_s)->text(), "Added Ines Duarte"_s);
      fixture.dController->undo();
      robot.settle();
      EXPECT_EQ(fixture.dController->directory()->rowCount(), 8_si);
      EXPECT_EQ(fixture.named<Label>("count"_s)->text(), "Showing 8 customers of 8"_s);
   }));
}

// A field's error says why for exactly as long as its border shows. Left holding an address too short, the email
// field marks itself and its error comes with the mark; the error's row kept its room, so Save did not move under the
// pointer that left the field. A form opened again starts with no marks, even with the same empty values.
TEST(CustomersExampleTest, AnErrorShowsForAsLongAsItsBorder) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      robot.click(fixture.component("newButton"_s));
      const Rectangle save = CustomersCheck::inWindow(fixture.component("saveButton"_s));

      CustomersCheck::retype(robot, fixture.component("emailField"_s), "ab"_s);
      robot.click(fixture.component("cityField"_s));
      EXPECT_TRUE(fixture.named<TextField>("emailField"_s)->isCommitRefused());
      EXPECT_EQ(fixture.named<Label>("emailError"_s)->text(), "An email address looks like name@example.com."_s);
      EXPECT_EQ(CustomersCheck::inWindow(fixture.component("saveButton"_s)), save);
      // Saved empty-named, both refused; given up and begun again, the new form wears neither mark.
      robot.click(fixture.component("saveButton"_s));
      EXPECT_TRUE(fixture.named<TextField>("nameField"_s)->isCommitRefused());
      robot.click(fixture.component("cancelButton"_s));
      robot.click(fixture.component("newButton"_s));
      EXPECT_FALSE(fixture.named<TextField>("nameField"_s)->isCommitRefused());
      EXPECT_FALSE(fixture.named<TextField>("emailField"_s)->isCommitRefused());
      EXPECT_TRUE(fixture.named<Label>("nameError"_s)->text().isEmpty());
      EXPECT_TRUE(fixture.named<Label>("emailError"_s)->text().isEmpty());
   }));
}

// Ctrl+Z belongs to what has the focus: in the search field it takes back the typing, not the last change to the
// customers, which the menu's Undo would.
TEST(CustomersExampleTest, CtrlZInTheSearchFieldUndoesTheTyping) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      robot.click(CustomersCheck::label(robot, "Chen Wei"_s));
      robot.pressKey("Delete"_s);
      EXPECT_EQ(fixture.dController->directory()->rowCount(), 7_si);
      robot.click(fixture.component("searchField"_s));
      robot.type("ra"_s);
      robot.pressKey("z"_s, KeyModifiers(KeyModifier::PRIMARY));
      EXPECT_EQ(fixture.dController->directory()->rowCount(), 7_si);
      EXPECT_NE(fixture.named<SearchField>("searchField"_s)->text(), "ra"_s);
   }));
}

// The list's commands cannot run while the form shows: Ctrl+N there starts no second new customer over the edit.
TEST(CustomersExampleTest, NewDoesNothingWhileTheFormShows) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      robot.click(CustomersCheck::rowEditButton(fixture, 0_si));
      CustomersCheck::retype(robot, fixture.component("cityField"_s), "Abuja"_s);
      robot.pressKey("n"_s, KeyModifiers(KeyModifier::PRIMARY));
      EXPECT_EQ(fixture.named<Label>("detailTitle"_s)->text(), "Edit Amara Okafor"_s);
      EXPECT_EQ(fixture.named<TextField>("cityField"_s)->text(), "Abuja"_s);
   }));
}

// Saving with nothing changed is no step of the history, and the buttons beside the search follow their commands.
TEST(CustomersExampleTest, AnUnchangedSaveRecordsNoStep) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      EXPECT_FALSE(fixture.component("editButton"_s)->isEnabled());
      robot.click(CustomersCheck::rowEditButton(fixture, 0_si));
      robot.click(fixture.component("saveButton"_s));
      EXPECT_TRUE(fixture.component("listPage"_s)->isVisible());
      EXPECT_FALSE(fixture.dController->canUndo());
      EXPECT_EQ(fixture.named<Label>("status"_s)->text(), "Nothing changed for Amara Okafor"_s);
      EXPECT_TRUE(fixture.component("editButton"_s)->isEnabled());
      robot.click(fixture.component("editButton"_s));
      EXPECT_EQ(fixture.named<Label>("detailTitle"_s)->text(), "Edit Amara Okafor"_s);
   }));
}

// Delete on the chosen row deletes it; Ctrl+Z puts it back where it was.
TEST(CustomersExampleTest, DeleteIsOneStepOfTheHistory) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      const Customer chen = fixture.dController->directory()->customerAt(2_si);

      robot.click(CustomersCheck::label(robot, "Chen Wei"_s));
      robot.pressKey("Delete"_s);
      EXPECT_EQ(fixture.dController->directory()->indexOf(chen), -1_si);
      EXPECT_EQ(fixture.named<Label>("count"_s)->text(), "Showing 7 customers of 7"_s);
      EXPECT_EQ(fixture.named<Label>("status"_s)->text(), "Deleted Chen Wei"_s);
      EXPECT_TRUE(CustomersCheck::label(robot, "Chen Wei"_s).isNull());
      robot.pressKey("z"_s, KeyModifiers(KeyModifier::PRIMARY));
      EXPECT_EQ(fixture.dController->directory()->indexOf(chen), 2_si);
      EXPECT_FALSE(CustomersCheck::label(robot, "Chen Wei"_s).isNull());
      EXPECT_EQ(fixture.named<Label>("status"_s)->text(), "Undone: Delete Chen Wei"_s);
      // The step is worded in the language in force, not the one it was made in: the status and the history follow.
      fixture.dController->useArabic();
      robot.settle();
      EXPECT_EQ(fixture.named<Label>("status"_s)->text(), "تم التراجع: حذف Chen Wei"_s);
      fixture.dController->useEnglish();
      robot.settle();
      EXPECT_EQ(fixture.named<Label>("status"_s)->text(), "Undone: Delete Chen Wei"_s);
   }));
}

// With a search narrowing the table, a delete, its undo and its redo each reach the proxy as one precise change: the
// filtered rows, the count and the choice stay right, and the restored customer is back where it was.
TEST(CustomersExampleTest, DeleteUndoAndRedoKeepTheFilteredViewRight) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      const Customer chen = fixture.dController->directory()->customerAt(2_si);

      robot.click(fixture.component("searchField"_s));
      robot.type("ch"_s);
      EXPECT_EQ(fixture.shownNames(), Array<String>::of("Chen Wei"_s));
      robot.click(CustomersCheck::label(robot, "Chen Wei"_s));
      EXPECT_EQ(fixture.dController->chosen(), chen);
      robot.pressKey("Delete"_s);
      EXPECT_EQ(fixture.shownNames(), Array<String>());
      EXPECT_TRUE(fixture.component("nothingFound"_s)->isVisible());
      EXPECT_EQ(fixture.named<Label>("count"_s)->text(), "Showing 0 customers of 7"_s);
      EXPECT_TRUE(fixture.dController->chosen().isNull());
      EXPECT_FALSE(fixture.component("deleteButton"_s)->isEnabled());
      fixture.dController->undo();
      robot.settle();
      EXPECT_EQ(fixture.dController->directory()->indexOf(chen), 2_si);
      EXPECT_EQ(fixture.shownNames(), Array<String>::of("Chen Wei"_s));
      EXPECT_TRUE(fixture.component("table"_s)->isVisible());
      EXPECT_EQ(fixture.named<Label>("count"_s)->text(), "Showing 1 customer of 8"_s);
      fixture.dController->redo();
      robot.settle();
      EXPECT_EQ(fixture.dController->directory()->indexOf(chen), -1_si);
      EXPECT_EQ(fixture.shownNames(), Array<String>());
      EXPECT_EQ(fixture.named<Label>("count"_s)->text(), "Showing 0 customers of 7"_s);
      robot.pressKey("Escape"_s);
      EXPECT_EQ(fixture.shownNames().length(), 7_si);
   }));
}

// Back from the form to a search that finds nothing leaves the focus on the search field, not on the table hidden
// under it, which takes no key: the next Escape clears the search and the whole list comes back.
TEST(CustomersExampleTest, EscapeClearsASearchThatFoundNothingAfterTheForm) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      robot.click(fixture.component("searchField"_s));
      robot.type("zzz"_s);
      EXPECT_TRUE(fixture.component("nothingFound"_s)->isVisible());
      robot.click(fixture.component("newButton"_s));
      EXPECT_TRUE(fixture.component("detailPage"_s)->isVisible());
      robot.pressKey("Escape"_s);
      EXPECT_TRUE(fixture.component("listPage"_s)->isVisible());
      robot.pressKey("Escape"_s);
      EXPECT_EQ(fixture.shownNames().length(), 8_si);
   }));
}

// Typing Delete in the search field edits the search and deletes no customer.
TEST(CustomersExampleTest, DeleteInTheSearchFieldDeletesNoCustomer) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      robot.click(CustomersCheck::label(robot, "Chen Wei"_s));
      robot.click(fixture.component("searchField"_s));
      robot.type("ab"_s);
      robot.pressKey("ArrowLeft"_s);
      robot.pressKey("Delete"_s);
      EXPECT_EQ(fixture.dController->directory()->rowCount(), 8_si);
   }));
}

// Back, and Escape, leave the form with the record as it was.
TEST(CustomersExampleTest, BackDropsTheEdit) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      const Customer bilal = fixture.dController->directory()->customerAt(1_si);

      robot.click(CustomersCheck::label(robot, "Bilal Haddad"_s));
      robot.click(fixture.component("editButton"_s));
      CustomersCheck::retype(robot, fixture.component("nameField"_s), "Somebody Else"_s);
      robot.pressKey("Escape"_s);
      EXPECT_TRUE(fixture.component("listPage"_s)->isVisible());
      EXPECT_EQ(bilal.nameProperty().get(), "Bilal Haddad"_s);
      EXPECT_FALSE(fixture.dController->canUndo());
      EXPECT_EQ(fixture.dController->chosen(), bilal);
      robot.click(fixture.component("editButton"_s));
      robot.click(fixture.component("backButton"_s));
      EXPECT_TRUE(fixture.component("listPage"_s)->isVisible());
   }));
}

// With the table sorted by a heading, leaving the form chooses the customer that was edited, where the table shows
// it: chosen by its place in the name-sorted list, the row at that place in the re-sorted table was another customer's,
// and a Delete next removed that one.
TEST(CustomersExampleTest, LeavingTheFormKeepsTheEditedCustomerChosenInASortedTable) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      const Customer bilal = fixture.dController->directory()->customerAt(1_si);

      fixture.dController->table()->sortByColumn(CustomerDirectory::NAME_COLUMN, false);
      robot.settle();
      robot.click(CustomersCheck::label(robot, "Bilal Haddad"_s));
      ASSERT_EQ(fixture.dController->chosen(), bilal);
      robot.click(fixture.component("editButton"_s));
      robot.click(fixture.component("backButton"_s));
      robot.settle();
      EXPECT_EQ(fixture.dController->chosen(), bilal);
   }));
}

// Each heading sorts by the field it names: the rows were put in the order of the whole customer's text, its name
// first, whatever heading was chosen.
TEST(CustomersExampleTest, EachHeadingSortsByItsOwnField) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot, CustomersFixture& fixture) {
      SafePointer<TableView<Customer> > table = fixture.dController->table();   // not const: it is sorted

      for (const sint column : Array<sint>::of(CustomerDirectory::EMAIL_COLUMN, CustomerDirectory::CITY_COLUMN,
                                               CustomerDirectory::STATUS_COLUMN)) {
         table->sortByColumn(column, true);
         for (sint row = 0_si; row + 1_si < table->rowCount(); ++row) {
            const Customer first  = table->model()->get(table->modelRowAt(row), column);
            const Customer second = table->model()->get(table->modelRowAt(row + 1_si), column);
            const sint order      = column == CustomerDirectory::EMAIL_COLUMN ?
                                    first.emailProperty().get().compareToIgnoreCase(second.emailProperty().get()) :
                                    column == CustomerDirectory::CITY_COLUMN ?
                                    first.cityProperty().get().compareToIgnoreCase(second.cityProperty().get()) :
                                    (first.activeProperty().get() == second.activeProperty().get() ? 0_si :
                                     first.activeProperty().get() ? 1_si : -1_si);

            EXPECT_LE(order, 0_si) << column << " " << row;
         }
      }
   }));
}

// Arabic rewords the document, the controller's texts and the status cells, and mirrors the window, which still
// fits; English puts it back.
TEST(CustomersExampleTest, ArabicRewordsAndMirrorsTheWindow) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      fixture.dController->useArabic();
      robot.settle();
      EXPECT_EQ(Application::layoutDirection(), LayoutDirection::RIGHT_TO_LEFT);
      // The title is a constructor argument of the document's, worded again by the controller.
      EXPECT_EQ(fixture.dLoaded.root<SafePointer<SrishtiWindow> >()->title(), "العملاء"_s);
      EXPECT_EQ(fixture.dLoaded.root<SafePointer<SrishtiWindow> >()->menuBar()->menuAt(0_si)->title(), "العميل"_s);
      EXPECT_EQ(fixture.table()->declaredColumn(0_si).title(), "الاسم"_s);
      // The tool bar's name in its area's menu is a factory argument too, worded again.
      EXPECT_EQ(fixture.named<ToolBarArea>("toolBars"_s)->toolBarTitle("main"_s), "العملاء"_s);
      // The Language menu (the third) marks the language in force: its items after the direction one.
      const SafePointer<Menu> languages = fixture.dLoaded.root<SafePointer<SrishtiWindow> >()->menuBar()->menuAt(2_si);

      EXPECT_FALSE(languages->itemAt(1_si)->isSelected());
      EXPECT_TRUE(languages->itemAt(3_si)->isSelected());
      EXPECT_EQ(fixture.named<Label>("count"_s)->text(), "يُعرض 8 من 8 عميل"_s);
      EXPECT_EQ(fixture.named<Button>("newButton"_s)->text(), "جديد"_s);
      EXPECT_FALSE(CustomersCheck::label(robot, "غير نشط"_s).isNull());
      EXPECT_EQ(CustomersCheck::fits(robot), String::EMPTY);
      // Right to left, the search field comes first from the right.
      const Rectangle search = CustomersCheck::inWindow(fixture.component("searchField"_s));
      const Rectangle create = CustomersCheck::inWindow(fixture.component("newButton"_s));

      EXPECT_GT(search.x(), create.x());
      fixture.dController->useEnglish();
      robot.settle();
      EXPECT_EQ(Application::layoutDirection(), LayoutDirection::LEFT_TO_RIGHT);
      EXPECT_EQ(fixture.dLoaded.root<SafePointer<SrishtiWindow> >()->title(), "Customers"_s);
      EXPECT_EQ(fixture.dLoaded.root<SafePointer<SrishtiWindow> >()->menuBar()->menuAt(0_si)->title(), "Customer"_s);
      EXPECT_EQ(fixture.table()->declaredColumn(0_si).title(), "Name"_s);
      EXPECT_TRUE(languages->itemAt(1_si)->isSelected());
      EXPECT_FALSE(languages->itemAt(3_si)->isSelected());
      EXPECT_EQ(fixture.named<Label>("count"_s)->text(), "Showing 8 customers of 8"_s);
      EXPECT_FALSE(CustomersCheck::label(robot, "Inactive"_s).isNull());
   }));
}

// The directory fires one precise event per change and finds customers by record, not by what they hold.
TEST(CustomersExampleTest, TheDirectoryFiresAndFindsByRecord) {
   UiTest::run(Function<SafePointer<Component>()>([]() {
      return(SafePointer<Component>(SafePointer<Label>::create()));
   }), Function<void(UiRobot)>([](UiRobot) {
      SafePointer<CustomerDirectory> directory = SafePointer<CustomerDirectory>::create();
      DynamicArray<String>           events;
      const Customer first("Ann"_s, "ann@example.com"_s, String::EMPTY, true);
      const Customer twin("Ann"_s, "ann@example.com"_s, String::EMPTY, true);

      (void)directory->addModelListener(Function<void(TableModelEvent<Customer>)>([&events](
                                                                                     TableModelEvent<Customer> event) {
         events.add(event.toString());
      }));
      EXPECT_EQ(directory->add(first), 0_si);
      EXPECT_EQ(directory->indexOf(first), 0_si);
      EXPECT_EQ(directory->indexOf(twin), -1_si);
      EXPECT_EQ(directory->columnCount(), CustomerDirectory::COLUMN_COUNT);
      EXPECT_EQ(directory->get(0_si, CustomerDirectory::CITY_COLUMN), first);
      directory->changed(0_si);
      EXPECT_EQ(directory->removeAt(0_si), first);
      EXPECT_EQ(events.size(), 3_si);
      EXPECT_THROW((void)directory->customerAt(0_si), IndexOutOfBoundsException);
      EXPECT_THROW((void)(directory->insert(2_si, twin)), IndexOutOfBoundsException);
      EXPECT_THROW((void)directory->get(0_si, CustomerDirectory::COLUMN_COUNT), IndexOutOfBoundsException);
   }));
}

// A change applies and reverts through its two functions, and is named for the Undo item.
TEST(CustomersExampleTest, AChangeRunsItsTwoFunctions) {
   sint           applied  = 0_si;
   sint           reverted = 0_si;
   CustomerChange change("customers.change.delete"_s, "Ann"_s, Function<sbool()>([&applied]() {
                                                                                 ++applied;
                                                                                 return(true);
      }), Function<sbool()>([&reverted]() {
                            ++reverted;
                            return(false);
      }));

   EXPECT_TRUE(change.redo());
   EXPECT_FALSE(change.undo());
   EXPECT_EQ(applied, 1_si);
   EXPECT_EQ(reverted, 1_si);
   // Worded when asked, from its key: here with no catalogue installed, as UiStrings words it.
   EXPECT_EQ(change.text(), UiStrings::of("customers.change.delete"_s, "Ann"_s));
   EXPECT_EQ(change.toString(), change.text());
   EXPECT_FALSE(change.isNull());
}

// The title bar's own words -- the theme menu, its accent names and the window buttons -- are the framework's keys,
// and an application in another language words them in its own bundle: left out of it, the theme menu read English
// beside a Spanish or an Arabic window.
TEST(CustomersExampleTest, TheTitleBarsWordsFollowTheLanguage) {
   CustomersCheck::run(Function<void(UiRobot, CustomersFixture&)>([](UiRobot robot, CustomersFixture& fixture) {
      const Array<String> keys = Array<String>::of("window.theme.light"_s,
                                                   "window.theme.dark"_s,
                                                   "window.theme.highContrast"_s,
                                                   "window.theme.system"_s,
                                                   "window.theme.caption"_s,
                                                   "accent.system"_s, "accent.blue"_s,
                                                   "accent.violet"_s,
                                                   "accent.teal"_s,
                                                   "accent.purple"_s,
                                                   "accent.green"_s,
                                                   "accent.orange"_s,
                                                   "accent.red"_s,
                                                   "window.minimize"_s,
                                                   "window.maximize"_s,
                                                   "window.restore"_s,
                                                   "window.fullScreen"_s,
                                                   "window.exitFullScreen"_s,
                                                   "window.close"_s);
      DynamicArray<String> english(keys.length());

      for (const String& key : keys) {
         english.add(UiStrings::of(key));
      }
      for (const sint language : Array<sint>::of(1_si, 2_si)) {
         if (language == 1_si) {
            fixture.dController->useSpanish();
         } else {
            fixture.dController->useArabic();
         }
         robot.settle();
         for (sint i = 0_si; i < keys.length(); ++i) {
            EXPECT_NE(UiStrings::of(keys[i]), english[i]) << keys[i] << " " << language;
         }
      }
   }));
}
