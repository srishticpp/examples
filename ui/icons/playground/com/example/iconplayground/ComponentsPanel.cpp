// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/ComponentsPanel.hpp"

#include "com/example/iconplayground/PanelParts.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::layout;

struct ComponentsPanel::Data {
   SafePointer<ScrollView>            dScroll;
   SafePointer<Label>                 dStatus;
   SafePointer<Switch>                dEnabled;
   /// Every button made from a command, asked again when enablement changes.
   DynamicArray<SafePointer<Button> > dCommandButtons;
   sbool                              dCommandsEnabled = true;
};

namespace {
SafePointer<Component> page(const String& text) {
   SafePointer<Label> label = PanelParts::note(text);

   label->setLayoutParameters(label->layoutParameters().withMargin(Insets(12.0_sd)));
   return(SafePointer<Component>(label));
}
} // namespace

ComponentsPanel::ComponentsPanel() : mData(SafePointer<Data>::create()) {
   const WeakPointer<Data> weak(mData);

   mData->dStatus = PanelParts::note("Run a command from any control above"_s);
   const Command open     = makeCommand(weak, "demo.open"_s, "Open"_s);
   const Command save     = makeCommand(weak, "demo.save"_s, "Save"_s);
   const Command settings = makeCommand(weak, "demo.settings"_s, "Settings"_s);

   // A toolbar: icon buttons, each named for a reader by its label.
   SafePointer<ToolBar> tools = SafePointer<ToolBar>::create();

   mData->dCommandButtons.add(tools->addCommand(open, "Open"_s));
   mData->dCommandButtons.add(tools->addCommand(save, "Save"_s));
   tools->addSeparator();
   mData->dCommandButtons.add(tools->addCommand(settings, "Settings"_s));

   // A menu bar's menu: the items carry the icons with the commands.
   SafePointer<Menu> file = SafePointer<Menu>::create("File"_s);

   file->addItem(SafePointer<MenuItem>::create("Open"_s, open, KeyGesture("Primary+O"_s)));
   file->addItem(SafePointer<MenuItem>::create("Save"_s, save, KeyGesture("Primary+S"_s)));
   file->addItem(SafePointer<MenuItem>::create("Settings"_s, settings));
   SafePointer<MenuBar> menus = SafePointer<MenuBar>::create();

   menus->addMenu(file);
   // The same commands as a popup, opened under a button, so the icons in
   // the menu's items are there to inspect without a menu bar.
   SafePointer<ContextMenu> popup = SafePointer<ContextMenu>::create();

   popup->addItem(SafePointer<MenuItem>::create("Open"_s, open, KeyGesture("Primary+O"_s)));
   popup->addItem(SafePointer<MenuItem>::create("Save"_s, save, KeyGesture("Primary+S"_s)));
   popup->addItem(SafePointer<MenuItem>::create("Settings"_s, settings));
   SafePointer<Button> showMenu = SafePointer<Button>::create("Open the menu"_s);

   showMenu->setIcon(IconRegistry::builtIn(StandardIcon::CHEVRON_DOWN));
   (void)showMenu->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                       [popup](SafePointer<Event> event) mutable {
         const SafePointer<Component> under = event->currentTarget();

         // Opened below the button, at its left edge.
         popup->show(Application::windowContaining(under),
                     under->localToWindow(Point(0.0_sd, under->bounds().height() + 4.0_sd)));
      }));

   // Buttons with text, each made from a command.
   SafePointer<Row>     buttons = SafePointer<Row>::create(10.0_sd);
   const Array<Command> all     = Array<Command>::of(open, save, settings);
   const Array<String>  labels  = Array<String>::of("Open"_s, "Save"_s, "Settings"_s);

   for (sint i = 0_si; i < all.length(); ++i) {
      SafePointer<Button> button = SafePointer<Button>::create(labels[i]);

      button->setCommand(all[i]);
      mData->dCommandButtons.add(button);
      buttons->addChild(SafePointer<Component>(button));
   }

   // Tab headers holding the commands' icons.
   SafePointer<TabView> tabs = SafePointer<TabView>::create(Array<Tab>::of(
                                                               Tab("open"_s, "Open"_s, page("The open tab"_s))
                                                               .withIcon(open.icon()),
                                                               Tab("save"_s, "Save"_s, page("The save tab"_s))
                                                               .withIcon(save.icon()),
                                                               Tab("settings"_s, "Settings"_s,
                                                                   page("The settings tab"_s))
                                                               .withIcon(settings.icon())));

   tabs->setTabFitted(true);

   // One switch disables the commands; every control made from one follows.
   mData->dEnabled = SafePointer<Switch>::create("Commands enabled"_s);
   mData->dEnabled->setSelected(true);
   (void)mData->dEnabled->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                              [weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (!data) {
            return;
         }
         data->dCommandsEnabled = data->dEnabled->isSelected();
         for (sint i = 0_si; i < data->dCommandButtons.size(); ++i) {
            data->dCommandButtons[i]->refreshCommandState();
         }
      }));

   SafePointer<Column> column = SafePointer<Column>::create(14.0_sd);

   column->addChild(PanelParts::lines(Array<String>::of(
                                         "Open, Save and Settings are each one command carrying its icon."_s,
                                         "The toolbar, the menu and the buttons are made from those commands; "
                                         "the tabs show their icons."_s)));
   column->addChild(SafePointer<Component>(PanelParts::heading("Toolbar"_s)));
   column->addChild(SafePointer<Component>(tools));
   column->addChild(SafePointer<Component>(PanelParts::heading("Menu bar"_s)));
   column->addChild(SafePointer<Component>(menus));
   column->addChild(PanelParts::natural(SafePointer<Component>(showMenu)));
   column->addChild(SafePointer<Component>(PanelParts::heading("Buttons"_s)));
   column->addChild(SafePointer<Component>(buttons));
   column->addChild(SafePointer<Component>(PanelParts::heading("Tabs"_s)));
   column->addChild(SafePointer<Component>(tabs));
   column->addChild(PanelParts::natural(SafePointer<Component>(mData->dEnabled)));
   column->addChild(SafePointer<Component>(mData->dStatus));
   column->setLayoutParameters(column->layoutParameters().withMargin(Insets(4.0_sd, 4.0_sd, 16.0_sd, 4.0_sd)));
   mData->dScroll = SafePointer<ScrollView>::create(SafePointer<Component>(column));
   mData->dScroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
}

Command ComponentsPanel::makeCommand(WeakPointer<Data> weak, const String& id, const String& label) {
   Function<void()> run([weak, label]() {
                        if (SafePointer<Data> data = weak.lock()) {
                           data->dStatus->setText(String::format("Ran {}"_s, label));
                        }
         });
   Function<sbool()> enabled([weak]() {
                             const SafePointer<Data> data = weak.lock();

                             return(data && data->dCommandsEnabled);
         });

   // The command and its icon, defined once: every control made from it shows both.
   return(Command(id, run, enabled).withIcon(Icon::named(id)));
}

ComponentsPanel::ComponentsPanel(snull) : Container(null), mData(null) {
}

ComponentsPanel::~ComponentsPanel() = default;

sbool ComponentsPanel::isNull() const {
   return(!mData || Container::isNull());
}

Size ComponentsPanel::onMeasure(Constraints constraints) {
   attach();
   return(mData->dScroll->measure(constraints));
}

void ComponentsPanel::onArrange(Rectangle localBounds) {
   attach();
   mData->dScroll->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void ComponentsPanel::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dScroll));
   }
}
} // namespace com::example::iconplayground
