// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a whole interface laid out right to left, and back, while it is open.
//
// Application::setLayoutDirection is the one call. Normally it is not needed at
// all, since the direction follows the language of the interface. Every row,
// form, tab strip, menu and scroll bar below works out its parts left to right
// and mirrors them, so nothing here says which side anything is on.
//
// The captions are English so the mirroring is easy to follow; a line of Arabic
// shows that text keeps the order of its own characters whatever the layout.
// The last section is pinned left to right, the way a component can be when its
// content has a direction of its own, such as a phone number or a media player.
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::i18n {

/** @brief Flips a whole interface between left-to-right and right-to-left layout while it is open. */
class RightToLeftDemo {
public:
   static void main(sunused const Array<String>& args) {
      Application::setLayoutDirection(LayoutDirection::RIGHT_TO_LEFT);

      SafePointer<SrishtiWindow> shell  = SafePointer<SrishtiWindow>::create("Right to left"_s);
      SafePointer<Column>        root   = SafePointer<Column>::create(8.0_sd);
      SafePointer<Switch>        mirror = SafePointer<Switch>::create("Right to left"_s);
      SafePointer<TabView>       tabs   = SafePointer<TabView>::create();

      mirror->setSelected(true);
      (void)mirror->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                        [mirror, shell](SafePointer<Event>) mutable {
            const sbool right = mirror->isSelected();

            Application::setLayoutDirection(right ? LayoutDirection::RIGHT_TO_LEFT : LayoutDirection::LEFT_TO_RIGHT);
            shell->setStatusText(right ? "Laid out right to left"_s : "Laid out left to right"_s);
         }));
      tabs->addTab(Tab("controls"_s, "Controls"_s, controlsTab()));
      tabs->addTab(Tab("form"_s, "Form"_s, formTab()));
      tabs->addTab(Tab("scrolling"_s, "Scrolling"_s, scrollingTab()));
      tabs->setLayoutParameters(tabs->layoutParameters().withGrow(1.0_sd));
      root->setLayoutParameters(root->layoutParameters().withMargin(Insets(12.0_sd)));
      // In a Row the switch keeps its own width; a Column would stretch it across the window.
      SafePointer<Row> top = SafePointer<Row>::create(0.0_sd);

      top->addChild(SafePointer<Component>(mirror));
      root->addChild(SafePointer<Component>(top));
      root->addChild(SafePointer<Component>(tabs));
      shell->setMenuBar(menus(shell));
      shell->setContent(SafePointer<Component>(root));
      shell->setStatusText("Laid out right to left"_s);
      shell->setCentredBounds(820.0_sd, 560.0_sd);
      shell->open();
   }

private:
   static SafePointer<Component> sample() {
      SafePointer<Row>         row    = SafePointer<Row>::create(14.0_sd);
      SafePointer<RadioGroup>  group  = SafePointer<RadioGroup>::create();
      SafePointer<RadioButton> first  = SafePointer<RadioButton>::create("First"_s);
      SafePointer<RadioButton> second = SafePointer<RadioButton>::create("Second"_s);
      SafePointer<CheckBox>    check  = SafePointer<CheckBox>::create("Check box"_s);
      SafePointer<Switch>      toggle = SafePointer<Switch>::create("Switch"_s);

      group->add(first);
      group->add(second);
      first->setSelected(true);
      check->setSelected(true);
      toggle->setSelected(true);
      row->addChild(SafePointer<Component>(SafePointer<Button>::create("Button"_s)));
      row->addChild(SafePointer<Component>(check));
      row->addChild(SafePointer<Component>(first));
      row->addChild(SafePointer<Component>(second));
      row->addChild(SafePointer<Component>(toggle));
      return(SafePointer<Component>(row));
   }

   static SafePointer<Component> controlsTab() {
      SafePointer<Column>      column = SafePointer<Column>::create(14.0_sd);
      SafePointer<Slider>      slider = SafePointer<Slider>::create(0.0_sd, 100.0_sd, 30.0_sd);
      SafePointer<ProgressBar> bar    = SafePointer<ProgressBar>::create(0.0_sd, 100.0_sd, 65.0_sd);
      const String             hello  = u8"مرحبا بالعالم: هذا النص يُقرأ من اليمين إلى اليسار"_s;
      SafePointer<Label>       arabic = SafePointer<Label>::create(hello);
      SafePointer<Label>       pinned = SafePointer<Label>::create("Pinned left to right, whatever the window does:"_s);
      SafePointer<Component>   fixed  = sample();

      column->setLayoutParameters(column->layoutParameters().withMargin(Insets(16.0_sd)));
      pinned->setSecondary(true);
      fixed->setLayoutDirection(LayoutDirection::LEFT_TO_RIGHT);
      column->addChild(sample());
      column->addChild(SafePointer<Component>(slider));
      column->addChild(SafePointer<Component>(bar));
      column->addChild(SafePointer<Component>(arabic));
      column->addChild(SafePointer<Component>(pinned));
      column->addChild(fixed);
      return(SafePointer<Component>(column));
   }

   static SafePointer<Component> formTab() {
      SafePointer<FormLayout> form = SafePointer<FormLayout>::create();
      SafePointer<TextField>  name = SafePointer<TextField>::create("One-line text starts on the right"_s);

      form->setLayoutParameters(form->layoutParameters().withMargin(Insets(16.0_sd)));
      form->addRow("Name"_s, SafePointer<Component>(name), "The hint sits under the field"_s);
      form->addRow("Email"_s, SafePointer<Component>(SafePointer<TextField>::create()));
      form->addRow("Newsletter"_s, SafePointer<Component>(SafePointer<CheckBox>::create("Send it to me"_s)));
      return(SafePointer<Component>(form));
   }

   static SafePointer<Component> scrollingTab() {
      SafePointer<Column> lines = SafePointer<Column>::create(6.0_sd);

      for (sint i = 1_si; i <= 40_si; ++i) {
         lines->addChild(SafePointer<Component>(SafePointer<Label>::create(String::format("Line {}"_s, i))));
      }
      return(SafePointer<Component>(SafePointer<ScrollView>::create(SafePointer<Component>(lines))));
   }

   static SafePointer<MenuBar> menus(SafePointer<SrishtiWindow> shell) {
      SafePointer<MenuBar> bar  = SafePointer<MenuBar>::create();
      SafePointer<Menu>    file = SafePointer<Menu>::create("File"_s);
      SafePointer<Menu>    help = SafePointer<Menu>::create("Help"_s);
      Function<void()>     said = Function<void()>([shell]() mutable {
            shell->setStatusText("A menu item ran"_s);
         });

      file->addItem(SafePointer<MenuItem>::create("Open"_s, Command("demo.open"_s, said)));
      file->addItem(SafePointer<MenuItem>::create("Save"_s, Command("demo.save"_s, said)));
      help->addItem(SafePointer<MenuItem>::create("About"_s, Command("demo.about"_s, said)));
      bar->addMenu(file);
      bar->addMenu(help);
      return(bar);
   }
};
} // namespace com::example::ui::i18n

SRISHTI_UI_MAIN(com::example::ui::i18n::RightToLeftDemo)
