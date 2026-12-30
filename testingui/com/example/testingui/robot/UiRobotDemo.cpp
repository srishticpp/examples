// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti testingui: driving real controls from code, with no window on screen.
//
// UiTest::run starts the application on the headless backend and hands over a
// UiRobot. Its gestures enter through the window's own input path, so hit
// testing, focus and capture are the production ones: a disabled button really
// does not fire, and typing goes to whichever field a click really focused.
//
// This program prints what each step did. In a test the same calls sit inside
// a TEST body, with EXPECT_EQ where this prints.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/testing/ui/EventRecorder.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/CheckBox.hpp"
#include "com/srishticpp/ui/control/TextField.hpp"
#include "com/srishticpp/ui/event/EventType.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::layout;
using com::srishticpp::ui::Component;

namespace com::example::testingui::robot {

class UiRobotDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<TextField> name(null);
      SafePointer<CheckBox>  agree(null);
      SafePointer<Button>    save(null);

      UiTest::run(Function<SafePointer<Component>()>([&]() {
            SafePointer<Column> form = SafePointer<Column>::create(8.0_sd);

            name  = SafePointer<TextField>::create();
            agree = SafePointer<CheckBox>::create("I agree"_s);
            save  = SafePointer<Button>::create("Save"_s);
            save->setEnabled(false);
            (void)agree->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                             [&](SafePointer<Event>) {
               save->setEnabled(agree->isSelected());
            }));
            form->addChild(SafePointer<Component>(name));
            form->addChild(SafePointer<Component>(agree));
            form->addChild(SafePointer<Component>(save));
            return(SafePointer<Component>(form));
         }), Function<void(UiRobot)>([&](UiRobot robot) {
            EventRecorder saves = EventRecorder::of(SafePointer<Component>(save), EventType::ACTION);

            robot.click(SafePointer<Component>(save));
            System::out.formatln("Clicked Save while disabled: {} action(s)"_s, saves.count());

            robot.click(SafePointer<Component>(name));
            robot.type("Ada"_s);
            System::out.formatln("Clicked the field and typed: \"{}\""_s, name->text());

            robot.click(SafePointer<Component>(agree));
            System::out.formatln("Clicked the check box: selected={}"_s, agree->isSelected());

            robot.click(SafePointer<Component>(save));
            System::out.formatln("Clicked Save once enabled: {} action(s)"_s, saves.count());
         }));
   }
};
} // namespace com::example::testingui::robot

SRISHTI_MAIN(com::example::testingui::robot::UiRobotDemo)
