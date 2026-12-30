// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_LoginExample.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the login example, driven through its own window: its validation, its bindings,
 *              its busy state, Enter and Escape, its answers, its languages and its theme.
 */

#include "com/example/uimarkup/login/Authenticator.hpp"
#include "com/example/uimarkup/login/FakeAuthenticator.hpp"
#include "com/example/uimarkup/login/LoginController.hpp"
#include "com/example/uimarkup/login/LoginWindow.hpp"
#include "com/srishticpp/io/ConfinedDirectory.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/FocusManager.hpp"
#include "com/srishticpp/ui/LayoutDirection.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/Banner.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/MessageType.hpp"
#include "com/srishticpp/ui/control/PasswordField.hpp"
#include "com/srishticpp/ui/control/SegmentedControl.hpp"
#include "com/srishticpp/ui/control/Spinner.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/control/TextField.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"
#include "com/srishticpp/ui/theme/ThemeMode.hpp"

using namespace com::srishticpp::lang;
using com::example::uimarkup::login::AuthenticationOutcome;
using com::example::uimarkup::login::Authenticator;
using com::example::uimarkup::login::FakeAuthenticator;
using com::example::uimarkup::login::LoginController;
using com::example::uimarkup::login::LoginWindow;
using com::srishticpp::io::ConfinedDirectory;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::time::Duration;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::LayoutDirection;
using com::srishticpp::ui::UiStrings;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::Banner;
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::MessageType;
using com::srishticpp::ui::control::PasswordField;
using com::srishticpp::ui::control::SegmentedControl;
using com::srishticpp::ui::control::Spinner;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::control::TextField;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::theme::ThemeManager;
using com::srishticpp::ui::theme::ThemeMode;

namespace {
/// An authenticator the test answers itself, so the busy state lasts as long as the test wants.
class HeldAuthenticator final : public DefaultObject, public Authenticator {
public:
   HeldAuthenticator() : mData(SafePointer<Data>::create()) {
   }

   void authenticate(const String& userName, const String&, Function<void(AuthenticationOutcome)> answer) override {
      ++mData->dCalls;
      mData->dUserName = userName;
      mData->dAnswer   = answer;
   }

   void cancel() override {
      ++mData->dCancels;
   }

   /// Answers the last check, as a real service would once it had judged it.
   void answer(AuthenticationOutcome outcome) {
      mData->dAnswer.apply(outcome);
   }

   sint calls() const {
      return(mData->dCalls);
   }

   sint cancels() const {
      return(mData->dCancels);
   }

   String userName() const {
      return(mData->dUserName);
   }

private:
   struct Data {
      sint                                  dCalls { 0_si };
      sint                                  dCancels { 0_si };
      String                                dUserName { String::EMPTY };
      Function<void(AuthenticationOutcome)> dAnswer { null };
   };

   SafePointer<Data> mData;
};

/// What a login test is handed: the window's document, its controller and the held authenticator.
struct LoginFixture {
   LoadedUi                       dLoaded { null };
   SafePointer<LoginController>   dController { null };
   SafePointer<HeldAuthenticator> dService { null };

   /// Lets go of the document and its controller while the application still runs: what they hold is the UI
   /// thread's, and the fixture itself outlives UiTest::run().
   void release() {
      dController = null;
      dService    = null;
      dLoaded     = LoadedUi(null);
   }

   template<typename T>
   SafePointer<T> named(const String& id) const {
      return(dLoaded.lookup<T>(id));
   }

   SafePointer<Component> component(const String& id) const {
      return(dLoaded.lookup<Component>(id));
   }
};

/// Releases a fixture when the test ends, however it ends.
struct Released {
   LoginFixture& dFixture;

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

/// Checks over the login example.
class LoginCheck final {
public:
   LoginCheck() = delete;

   /// Opens the login window as the program does, from the files beside the test, and runs @p test against it.
   static void run(Function<void(UiRobot, LoginFixture&)> test) {
      LoginFixture fixture;

      UiTest::run(Function<Window()>([&fixture]() {
            const LoginWindow::Opener opener = ConfinedDirectory(LoginWindow::resourceDirectory()).opener();

            LoginWindow::installStrings(opener);
            fixture.dLoaded = LoginWindow::load(opener);
            LoginWindow::open(fixture.dLoaded);
            return(fixture.dLoaded.window());
         }), Function<void(UiRobot)>([&fixture, test](UiRobot robot) mutable {
            const Released released { fixture };
            const Restored restored;

            fixture.dController = Class::tryCast<LoginController>(fixture.dLoaded.controller());
            fixture.dService    = SafePointer<HeldAuthenticator>::create();
            fixture.dController->setAuthenticator(SafePointer<Authenticator>(fixture.dService));
            test.apply(robot, fixture);
         }));
   }

   /// Types @p text into @p field one character at a time, as a reader does, after clicking it.
   static void typeInto(UiRobot& robot, const SafePointer<Component>& field, const String& text) {
      robot.click(field);
      // One character at a time, by code point: a byte at a time would split a letter outside ASCII.
      for (sint i = 0_si; i < text.length(); i = text.offsetByCodePoints(i, 1_si)) {
         robot.type(text.substring(i, text.offsetByCodePoints(i, 1_si)));
      }
   }

   static SafePointer<Component> focused(UiRobot& robot) {
      return(robot.window().focusManager().focusedComponent());
   }

   /// Whether @p component and every ancestor up to the window are visible.
   static sbool shown(const SafePointer<Component>& component) {
      for (SafePointer<Component> at = component; !at.isNull(); at = SafePointer<Component>(at->parent())) {
         if (!at->isVisible()) {
            return(false);
         }
      }
      return(true);
   }

   static Rectangle inWindow(const SafePointer<Component>& component) {
      const Rectangle local  = component->bounds();
      const Point     origin = component->localToWindow(Point(0.0_sd, 0.0_sd));

      return(Rectangle(origin.x(), origin.y(), local.width(), local.height()));
   }

   /// Every visible component under @p component that reaches outside @p area.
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

      if (!container.isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            outside(child, area, found);
         }
      }
   }

   /// Every label whose text is still a resource key: a %key no bundle answered.
   static void unresolved(const SafePointer<Component>& component, DynamicArray<String>& found) {
      const SafePointer<Label> label = Class::tryCast<Label>(component);

      if (!label.isNull() && label->text().startsWith("login."_s)) {
         found.add(label->text());
      }
      const SafePointer<Container> container = Class::tryCast<Container>(component);

      if (!container.isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            unresolved(child, found);
         }
      }
   }

   /// Fills the form with right credentials, through the keyboard, and presses Sign in.
   static void signInAsAda(UiRobot& robot, const LoginFixture& fixture) {
      typeInto(robot, fixture.component("userField"_s), "ada"_s);
      typeInto(robot, fixture.component("passwordField"_s), "lovelace1"_s);
      robot.click(fixture.component("signInButton"_s));
   }
};
} // namespace

// The window opens in English with every key answered, nothing past its edges, and only the form showing.
TEST(LoginExampleTest, TheWindowOpensWordedAndWhole) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      DynamicArray<String> keys;
      DynamicArray<String> past;
      const SafePointer<Component> root = robot.window().content();

      LoginCheck::unresolved(root, keys);
      EXPECT_EQ(String::join(", "_s, keys.toArray()), String::EMPTY);
      EXPECT_EQ(fixture.named<Label>("heading"_s)->text(), "Welcome back"_s);
      // A sign-in window has nothing to report below its form: no empty status band.
      EXPECT_FALSE(fixture.dLoaded.root<SafePointer<SrishtiWindow> >()->isStatusShown());
      EXPECT_EQ(fixture.named<TextField>("userField"_s)->placeholder(), "ada"_s);
      LoginCheck::outside(root, LoginCheck::inWindow(root), past);
      EXPECT_EQ(String::join(", "_s, past.toArray()), String::EMPTY);
      EXPECT_TRUE(LoginCheck::shown(fixture.component("form"_s)));
      EXPECT_FALSE(LoginCheck::shown(fixture.component("welcomePanel"_s)));
      EXPECT_FALSE(fixture.component("banner"_s)->isVisible());
      EXPECT_FALSE(fixture.component("spinner"_s)->isVisible());
      EXPECT_TRUE(fixture.named<Label>("userNameError"_s)->text().isEmpty());
      EXPECT_TRUE(fixture.named<Label>("passwordError"_s)->text().isEmpty());
   }));
}

// Sign in with nothing typed: each field says what it needs, the first one takes the focus, and nothing is asked.
TEST(LoginExampleTest, AnEmptyFormIsRefusedFieldByField) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      robot.click(fixture.component("signInButton"_s));
      EXPECT_EQ(fixture.dService->calls(), 0_si);
      EXPECT_FALSE(fixture.named<Label>("userNameError"_s)->text().isEmpty());
      EXPECT_EQ(fixture.named<Label>("userNameError"_s)->text(), "Enter your user name."_s);
      EXPECT_FALSE(fixture.named<Label>("passwordError"_s)->text().isEmpty());
      EXPECT_EQ(fixture.named<Label>("passwordError"_s)->text(), "Enter your password."_s);
      EXPECT_EQ(LoginCheck::focused(robot), fixture.component("userField"_s));
      // Typing in the field judges it again: one letter is no longer missing but still too short, so the field keeps
      // its border and its error says so; the other field's stays.
      robot.type("a"_s);
      EXPECT_EQ(fixture.named<Label>("userNameError"_s)->text(),
                "A user name has 3 to 32 letters, digits, dots, dashes or underscores."_s);
      EXPECT_FALSE(fixture.named<Label>("passwordError"_s)->text().isEmpty());
   }));
}

// The declared validator refuses what a user name cannot hold as it is typed, and the binding carries what it keeps.
TEST(LoginExampleTest, TheUserNameValidatorRefusesCharactersAsTheyAreTyped) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      LoginCheck::typeInto(robot, fixture.component("userField"_s), "ad a!"_s);
      EXPECT_EQ(fixture.named<TextField>("userField"_s)->text(), "ada"_s);
      EXPECT_EQ(fixture.dController->userNameProperty().get(), "ada"_s);
      // And the other way: the controller's value reaches the field.
      fixture.dController->userNameProperty().set("grace"_s);
      robot.settle();
      EXPECT_EQ(fixture.named<TextField>("userField"_s)->text(), "grace"_s);
   }));
}

// Too short to be a user name or a password: Enter marks the field with the error border and says why.
TEST(LoginExampleTest, ValuesTooShortAreRefusedAtCommit) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      LoginCheck::typeInto(robot, fixture.component("userField"_s), "ad"_s);
      robot.pressKey("Enter"_s);
      EXPECT_TRUE(fixture.named<TextField>("userField"_s)->isCommitRefused());
      EXPECT_EQ(fixture.named<Label>("userNameError"_s)->text(),
                "A user name has 3 to 32 letters, digits, dots, dashes or underscores."_s);
      LoginCheck::typeInto(robot, fixture.component("userField"_s), "a"_s);
      LoginCheck::typeInto(robot, fixture.component("passwordField"_s), "short"_s);
      robot.pressKey("Enter"_s);
      EXPECT_TRUE(fixture.named<PasswordField>("passwordField"_s)->isCommitRefused());
      EXPECT_TRUE(fixture.named<Label>("userNameError"_s)->text().isEmpty());
      EXPECT_EQ(fixture.named<Label>("passwordError"_s)->text(), "A password has at least 8 characters."_s);
      EXPECT_EQ(fixture.dService->calls(), 0_si);
   }));
}

// While the check runs the form is locked and the spinner turns; pressing again asks nothing more.
TEST(LoginExampleTest, TheFormIsLockedWhileTheCheckRuns) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      LoginCheck::signInAsAda(robot, fixture);
      EXPECT_EQ(fixture.dService->calls(), 1_si);
      EXPECT_EQ(fixture.dService->userName(), "ada"_s);
      EXPECT_TRUE(fixture.dController->busyProperty().get());
      EXPECT_FALSE(fixture.component("userField"_s)->isEnabled());
      EXPECT_FALSE(fixture.component("passwordField"_s)->isEnabled());
      EXPECT_FALSE(fixture.component("signInButton"_s)->isEnabled());
      EXPECT_FALSE(fixture.component("remember"_s)->isEnabled());
      EXPECT_FALSE(fixture.component("language"_s)->isEnabled());
      EXPECT_TRUE(fixture.component("cancelButton"_s)->isEnabled());
      // The disabled field gave up the focus; Cancel holds it, so Escape still has somewhere to start.
      EXPECT_EQ(LoginCheck::focused(robot), fixture.component("cancelButton"_s));
      EXPECT_TRUE(fixture.component("spinner"_s)->isVisible());
      EXPECT_TRUE(fixture.named<Spinner>("spinner"_s)->isSpinning());
      EXPECT_TRUE(fixture.component("banner"_s)->isVisible());
      EXPECT_EQ(fixture.named<Banner>("banner"_s)->message(), "Checking your details..."_s);
      robot.click(fixture.component("signInButton"_s));
      EXPECT_EQ(fixture.dService->calls(), 1_si);
   }));
}

// Right credentials: the welcome shows in place of the form, the password is forgotten, and signing out comes back.
TEST(LoginExampleTest, AnAcceptedAnswerShowsTheWelcomeAndSignOutReturns) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      LoginCheck::signInAsAda(robot, fixture);
      fixture.dService->answer(AuthenticationOutcome::ACCEPTED);
      robot.settle();
      EXPECT_FALSE(fixture.dController->busyProperty().get());
      EXPECT_TRUE(LoginCheck::shown(fixture.component("welcomePanel"_s)));
      EXPECT_FALSE(LoginCheck::shown(fixture.component("form"_s)));
      // "Sign in to continue" no longer says anything true once signed in.
      EXPECT_FALSE(fixture.component("subheading"_s)->isVisible());
      EXPECT_FALSE(fixture.component("banner"_s)->isVisible());
      EXPECT_EQ(fixture.named<Label>("welcome"_s)->text(), "Signed in as ada"_s);
      EXPECT_EQ(fixture.dController->passwordProperty().get(), String::EMPTY);
      robot.click(fixture.component("signOutButton"_s));
      EXPECT_TRUE(LoginCheck::shown(fixture.component("form"_s)));
      EXPECT_TRUE(fixture.component("subheading"_s)->isVisible());
      EXPECT_EQ(fixture.named<Banner>("banner"_s)->message(), "You have signed out."_s);
      EXPECT_EQ(fixture.named<TextField>("userField"_s)->text(), "ada"_s);
      EXPECT_EQ(fixture.named<PasswordField>("passwordField"_s)->text(), String::EMPTY);
      EXPECT_EQ(LoginCheck::focused(robot), fixture.component("passwordField"_s));
   }));
}

// Wrong credentials: an error banner, the user name kept, the password cleared and focused for another try.
TEST(LoginExampleTest, ARejectedAnswerAsksForThePasswordAgain) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      LoginCheck::signInAsAda(robot, fixture);
      fixture.dService->answer(AuthenticationOutcome::REJECTED);
      robot.settle();
      EXPECT_TRUE(fixture.component("banner"_s)->isVisible());
      EXPECT_EQ(fixture.named<Banner>("banner"_s)->kind(), MessageType::ERROR);
      EXPECT_EQ(fixture.named<Banner>("banner"_s)->message(), "The user name or password is not right."_s);
      EXPECT_EQ(fixture.named<TextField>("userField"_s)->text(), "ada"_s);
      EXPECT_EQ(fixture.named<PasswordField>("passwordField"_s)->text(), String::EMPTY);
      EXPECT_TRUE(fixture.component("passwordField"_s)->isEnabled());
      EXPECT_EQ(LoginCheck::focused(robot), fixture.component("passwordField"_s));
      EXPECT_TRUE(LoginCheck::shown(fixture.component("form"_s)));
   }));
}

// A service that does not answer is a warning, not a refusal of the credentials.
TEST(LoginExampleTest, AnUnavailableServiceIsAWarning) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      LoginCheck::signInAsAda(robot, fixture);
      fixture.dService->answer(AuthenticationOutcome::UNAVAILABLE);
      robot.settle();
      EXPECT_EQ(fixture.named<Banner>("banner"_s)->kind(), MessageType::WARNING);
      EXPECT_EQ(fixture.named<Banner>("banner"_s)->message(),
                "The sign-in service is not answering. Try again later."_s);
   }));
}

// Enter in the password field signs in as the button does.
TEST(LoginExampleTest, EnterInThePasswordFieldSignsIn) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      LoginCheck::typeInto(robot, fixture.component("userField"_s), "grace"_s);
      LoginCheck::typeInto(robot, fixture.component("passwordField"_s), "hopper12"_s);
      robot.pressKey("Enter"_s);
      EXPECT_EQ(fixture.dService->calls(), 1_si);
      EXPECT_EQ(fixture.dService->userName(), "grace"_s);
   }));
}

// Escape, wherever the focus is, gives up the running check; its answer, if it comes after all, changes nothing.
TEST(LoginExampleTest, EscapeGivesUpARunningCheck) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      LoginCheck::signInAsAda(robot, fixture);
      robot.pressKey("Escape"_s);
      EXPECT_FALSE(fixture.dController->busyProperty().get());
      EXPECT_EQ(fixture.dService->cancels(), 1_si);
      EXPECT_TRUE(fixture.component("userField"_s)->isEnabled());
      EXPECT_EQ(fixture.named<Banner>("banner"_s)->message(), "Sign-in cancelled."_s);
      fixture.dService->answer(AuthenticationOutcome::ACCEPTED);
      robot.settle();
      EXPECT_FALSE(fixture.dController->signedInProperty().get());
      EXPECT_TRUE(LoginCheck::shown(fixture.component("form"_s)));
   }));
}

// Escape with no check running clears the errors and the password, and keeps the user name.
TEST(LoginExampleTest, EscapeWhileIdleClearsTheErrorsAndThePassword) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      LoginCheck::typeInto(robot, fixture.component("userField"_s), "ada"_s);
      LoginCheck::typeInto(robot, fixture.component("passwordField"_s), "short"_s);
      robot.click(fixture.component("signInButton"_s));
      EXPECT_FALSE(fixture.named<Label>("passwordError"_s)->text().isEmpty());
      robot.pressKey("Escape"_s);
      EXPECT_TRUE(fixture.named<Label>("passwordError"_s)->text().isEmpty());
      EXPECT_EQ(fixture.named<PasswordField>("passwordField"_s)->text(), String::EMPTY);
      EXPECT_EQ(fixture.named<TextField>("userField"_s)->text(), "ada"_s);
      EXPECT_EQ(fixture.dService->calls(), 0_si);
   }));
}

// Escape takes the error borders off with the errors, also from a field whose text it leaves as it was: a user name
// too short to accept, which it keeps, and a password already empty. Setting the bound password to the empty text it
// already held changed nothing, so the field kept its red border under no error at all.
TEST(LoginExampleTest, EscapeWhileIdleTakesTheErrorBordersOff) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      LoginCheck::typeInto(robot, fixture.component("userField"_s), "ab"_s);
      robot.click(fixture.component("signInButton"_s));
      EXPECT_TRUE(fixture.named<TextField>("userField"_s)->isCommitRefused());
      EXPECT_TRUE(fixture.named<PasswordField>("passwordField"_s)->isCommitRefused());
      robot.pressKey("Escape"_s);
      EXPECT_TRUE(fixture.named<Label>("userNameError"_s)->text().isEmpty());
      EXPECT_TRUE(fixture.named<Label>("passwordError"_s)->text().isEmpty());
      EXPECT_FALSE(fixture.named<TextField>("userField"_s)->isCommitRefused());
      EXPECT_FALSE(fixture.named<PasswordField>("passwordField"_s)->isCommitRefused());
      EXPECT_EQ(fixture.named<TextField>("userField"_s)->text(), "ab"_s);
   }));
}

// A field's error says why for exactly as long as its border shows. Left holding a user name too short to accept, the
// field marks itself, and its error comes with the mark rather than waiting for Sign in; a refused password edited to
// text still too short keeps its border, and the error now says it is short rather than missing.
TEST(LoginExampleTest, AnErrorShowsForAsLongAsItsBorder) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      const Rectangle signIn = LoginCheck::inWindow(fixture.component("signInButton"_s));

      LoginCheck::typeInto(robot, fixture.component("userField"_s), "ab"_s);
      robot.click(fixture.component("remember"_s));
      // The error's line was kept for it: nothing below moved, so a press that left the field still lands.
      EXPECT_EQ(LoginCheck::inWindow(fixture.component("signInButton"_s)), signIn);
      EXPECT_TRUE(fixture.named<TextField>("userField"_s)->isCommitRefused());
      EXPECT_FALSE(fixture.named<Label>("userNameError"_s)->text().isEmpty());
      EXPECT_EQ(fixture.named<Label>("userNameError"_s)->text(),
                "A user name has 3 to 32 letters, digits, dots, dashes or underscores."_s);
      robot.click(fixture.component("signInButton"_s));
      EXPECT_EQ(fixture.named<Label>("passwordError"_s)->text(), "Enter your password."_s);
      LoginCheck::typeInto(robot, fixture.component("passwordField"_s), "x"_s);
      EXPECT_TRUE(fixture.named<PasswordField>("passwordField"_s)->isCommitRefused());
      EXPECT_FALSE(fixture.named<Label>("passwordError"_s)->text().isEmpty());
      EXPECT_EQ(fixture.named<Label>("passwordError"_s)->text(), "A password has at least 8 characters."_s);
      // Made acceptable, each field drops its border and its error together.
      LoginCheck::typeInto(robot, fixture.component("userField"_s), "c"_s);
      EXPECT_FALSE(fixture.named<TextField>("userField"_s)->isCommitRefused());
      EXPECT_TRUE(fixture.named<Label>("userNameError"_s)->text().isEmpty());
      EXPECT_EQ(fixture.dService->calls(), 0_si);
   }));
}

// Another language rewords the document's %keys and the controller's own texts; Arabic mirrors the window, which still
// fits; English puts it back.
TEST(LoginExampleTest, TheLanguagePickerRewordsAndMirrorsTheWindow) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      robot.click(fixture.component("signInButton"_s));
      fixture.dController->languageProperty().set(1_si);
      robot.settle();
      EXPECT_EQ(fixture.named<SegmentedControl>("language"_s)->selectedIndex(), 1_si);
      EXPECT_EQ(fixture.named<Label>("heading"_s)->text(), "Bienvenido de nuevo"_s);
      EXPECT_EQ(fixture.named<Label>("userNameError"_s)->text(), "Escribe tu nombre de usuario."_s);
      EXPECT_EQ(fixture.named<Button>("signInButton"_s)->text(), "Iniciar sesión"_s);
      fixture.dController->languageProperty().set(2_si);
      robot.settle();
      EXPECT_EQ(Application::layoutDirection(), LayoutDirection::RIGHT_TO_LEFT);
      // The title is a constructor argument of the document's, worded again by the controller.
      EXPECT_EQ(fixture.dLoaded.root<SafePointer<SrishtiWindow> >()->title(), "تسجيل الدخول"_s);
      EXPECT_EQ(fixture.named<Label>("heading"_s)->text(), "مرحبًا بعودتك"_s);
      DynamicArray<String> past;
      const SafePointer<Component> root = robot.window().content();

      LoginCheck::outside(root, LoginCheck::inWindow(root), past);
      EXPECT_EQ(String::join(", "_s, past.toArray()), String::EMPTY);
      // Right to left, the heading's text starts at the right: its box ends where the user field's does.
      const Rectangle heading = LoginCheck::inWindow(fixture.component("heading"_s));
      const Rectangle field   = LoginCheck::inWindow(fixture.component("userField"_s));

      EXPECT_NEAR(heading.right(), field.right(), 0.5_sd);
      fixture.dController->languageProperty().set(0_si);
      robot.settle();
      EXPECT_EQ(Application::layoutDirection(), LayoutDirection::LEFT_TO_RIGHT);
      EXPECT_EQ(fixture.dLoaded.root<SafePointer<SrishtiWindow> >()->title(), "Sign in"_s);
      EXPECT_EQ(fixture.named<Label>("userNameError"_s)->text(), "Enter your user name."_s);
   }));
}

// The window reads in the dark theme the title bar's control picks: the style sheet paints with theme variables, and
// nothing moves past the window's edges.
TEST(LoginExampleTest, TheWindowReadsInTheDarkTheme) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      ThemeManager::setMode(ThemeMode::DARK);
      robot.settle();
      DynamicArray<String> past;
      const SafePointer<Component> root = robot.window().content();

      LoginCheck::outside(root, LoginCheck::inWindow(root), past);
      EXPECT_EQ(String::join(", "_s, past.toArray()), String::EMPTY);
      EXPECT_TRUE(LoginCheck::shown(fixture.component("form"_s)));
   }));
}

// A message that comes as a check starts or ends stands below the buttons, so neither Sign in nor Cancel moves from
// under the pointer that pressed it; above the form, "Checking your details" pushed both 56 points down.
TEST(LoginExampleTest, AMessageMovesNoButtonFromUnderThePointer) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      const Rectangle signIn = LoginCheck::inWindow(fixture.component("signInButton"_s));
      const Rectangle cancel = LoginCheck::inWindow(fixture.component("cancelButton"_s));

      LoginCheck::signInAsAda(robot, fixture);
      EXPECT_TRUE(fixture.component("banner"_s)->isVisible());
      EXPECT_EQ(LoginCheck::inWindow(fixture.component("signInButton"_s)), signIn);
      EXPECT_EQ(LoginCheck::inWindow(fixture.component("cancelButton"_s)), cancel);
      fixture.dService->answer(AuthenticationOutcome::REJECTED);
      robot.settle();
      EXPECT_TRUE(fixture.component("banner"_s)->isVisible());
      EXPECT_EQ(LoginCheck::inWindow(fixture.component("signInButton"_s)), signIn);
   }));
}

// Signing in, out and in again works the second time as the first: nothing of the last session is left in the way.
TEST(LoginExampleTest, SigningInAgainAfterSigningOutWorks) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
      LoginCheck::signInAsAda(robot, fixture);
      fixture.dService->answer(AuthenticationOutcome::ACCEPTED);
      robot.settle();
      robot.click(fixture.component("signOutButton"_s));
      EXPECT_TRUE(LoginCheck::shown(fixture.component("form"_s)));
      LoginCheck::typeInto(robot, fixture.component("passwordField"_s), "lovelace1"_s);
      robot.click(fixture.component("signInButton"_s));
      EXPECT_EQ(fixture.dService->calls(), 2_si);
      fixture.dService->answer(AuthenticationOutcome::ACCEPTED);
      robot.settle();
      EXPECT_TRUE(fixture.dController->signedInProperty().get());
      EXPECT_TRUE(LoginCheck::shown(fixture.component("welcomePanel"_s)));
   }));
}

// The example's fake service: two accounts, an unavailable user, and everything else refused.
TEST(LoginExampleTest, TheFakeAuthenticatorJudgesFromItsList) {
   EXPECT_EQ(FakeAuthenticator::judge("ada"_s, "lovelace1"_s), AuthenticationOutcome::ACCEPTED);
   EXPECT_EQ(FakeAuthenticator::judge(" Ada "_s, "lovelace1"_s), AuthenticationOutcome::ACCEPTED);
   EXPECT_EQ(FakeAuthenticator::judge("grace"_s, "hopper12"_s), AuthenticationOutcome::ACCEPTED);
   EXPECT_EQ(FakeAuthenticator::judge("ada"_s, "hopper12"_s), AuthenticationOutcome::REJECTED);
   EXPECT_EQ(FakeAuthenticator::judge("ada"_s, "Lovelace1"_s), AuthenticationOutcome::REJECTED);
   EXPECT_EQ(FakeAuthenticator::judge("offline"_s, "anything"_s), AuthenticationOutcome::UNAVAILABLE);
   EXPECT_EQ(FakeAuthenticator::judge(String::EMPTY, String::EMPTY), AuthenticationOutcome::REJECTED);
}

// The title bar's own words -- the theme menu, its accent names and the window buttons -- are the framework's keys,
// and an application in another language words them in its own bundle: left out of it, the theme menu read English
// beside a Spanish or an Arabic window.
TEST(LoginExampleTest, TheTitleBarsWordsFollowTheLanguage) {
   LoginCheck::run(Function<void(UiRobot, LoginFixture&)>([](UiRobot robot, LoginFixture& fixture) {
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
         fixture.dController->languageProperty().set(language);
         robot.settle();
         for (sint i = 0_si; i < keys.length(); ++i) {
            EXPECT_NE(UiStrings::of(keys[i]), english[i]) << keys[i] << " " << language;
         }
      }
   }));
}
