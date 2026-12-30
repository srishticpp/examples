// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: an icon in the desktop's notification area, and the three things
// a window can be asked to be: always on top, see-through, or off the taskbar.
//
// Nothing here needs a native call. A control that the desktop cannot honour
// is left disabled, because Window and SystemTray say what they support: macOS
// has no taskbar flag, and Wayland lets an application set none of the three.
#include "com/example/ui/windows/TrayAndWindowFlagsParts.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::windows {

class TrayAndWindowFlagsDemo {
public:
   static void main(sunused const Array<String>& args) {
      TrayAndWindowFlagsParts parts;

      parts.setShell(SafePointer<SrishtiWindow>::create("Tray and window flags"_s));
      parts.getShell()->setSubtitle("The notification area, always on top, opacity, taskbar"_s);
      parts.setIcon(makeIcon(parts));

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(20.0_sd)));
      body->addChild(SafePointer<Component>(heading("Notification area"_s)));
      body->addChild(SafePointer<Component>(note(
                                               "Add the icon, then click it for the action and "
                                               "right-click it for the menu."_s)));
      body->addChild(trayRow(parts));
      body->addChild(SafePointer<Component>(heading("This window"_s)));

      // The window's flags can be read once it exists, so the rows are built after open().
      parts.getShell()->setContent(SafePointer<Component>(body));
      parts.getShell()->setStatusText("Nothing has happened yet"_s);
      parts.getShell()->setCentredBounds(640.0_sd, 440.0_sd);
      parts.getShell()->open();
      addFlags(parts, body);
   }

private:
   /** @brief The icon, its action and its menu; none of it shows until SystemTray::add. */
   static TrayIcon makeIcon(TrayAndWindowFlagsParts parts) {
      TrayIcon          icon(disc(220_si, 60_si, 60_si), "Srishti tray demo"_s);
      SafePointer<Menu> menu = SafePointer<Menu>::create();

      icon.setOnActivated(Function<void()>([parts]() mutable {
            parts.setClicks(parts.getClicks() + 1_si);
            parts.getShell()->setStatusText(String::format("The tray icon was clicked {} time(s)"_s,
                                                           parts.getClicks()));
         }));
      menu->addItem(SafePointer<MenuItem>::create("Say hello"_s,
                                                  Command("tray.hello"_s, Function<void()>([parts]() mutable {
            parts.getShell()->setStatusText("The tray menu said hello"_s);
         }))));
      menu->addSeparator();
      menu->addItem(SafePointer<MenuItem>::create("Quit"_s, Command("tray.quit"_s, Function<void()>([]() {
            Application::exit();
         }))));
      icon.setMenu(menu);
      return(icon);
   }

   /** @brief Adding, recolouring and removing the icon. */
   static SafePointer<Component> trayRow(TrayAndWindowFlagsParts parts) {
      SafePointer<Row>    row    = SafePointer<Row>::create(10.0_sd);
      SafePointer<Button> colour = SafePointer<Button>::create("Change its colour"_s);

      parts.setTray(SafePointer<Button>::create("Add the icon"_s));
      if (!SystemTray::isSupported()) {
         parts.getTray()->setEnabled(false);
         colour->setEnabled(false);
         parts.getShell()->setStatusText("This desktop has no notification area"_s);
      }
      (void)parts.getTray()->addEventListener(EventType::ACTION, onEvent(Function<void()>([parts]() mutable {
            const sbool showing = SystemTray::icons().length() > 0_si;

            if (showing) {
               SystemTray::remove(parts.getIcon());
            } else {
               SystemTray::add(parts.getIcon());
            }
            parts.getTray()->setText(showing ? "Add the icon"_s : "Remove the icon"_s);
         })));
      (void)colour->addEventListener(EventType::ACTION, onEvent(Function<void()>([parts]() mutable {
            parts.setGreen(!parts.isGreen());
            parts.getIcon().setImage(parts.isGreen() ? disc(40_si, 170_si, 90_si) : disc(220_si, 60_si, 60_si));
            parts.getIcon().setTooltip(parts.isGreen() ? "Srishti tray demo: green"_s : "Srishti tray demo"_s);
         })));
      row->addChild(SafePointer<Component>(parts.getTray()));
      row->addChild(SafePointer<Component>(colour));
      return(SafePointer<Component>(row));
   }

   /** @brief A control for each flag, disabled where this desktop cannot honour it. */
   static void addFlags(TrayAndWindowFlagsParts parts, SafePointer<Column> body) {
      Window window               = parts.getShell()->window();
      SafePointer<Switch> onTop   = SafePointer<Switch>::create("Always on top"_s);
      SafePointer<Switch> taskbar = SafePointer<Switch>::create("Shown in the taskbar"_s);
      SafePointer<Slider> opacity = SafePointer<Slider>::create(0.3_sd, 1.0_sd, 1.0_sd);
      SafePointer<Row>    fade    = SafePointer<Row>::create(10.0_sd);

      parts.setOpacity(SafePointer<Label>::create("Opacity 100%"_s));
      onTop->setEnabled(window.supportsAlwaysOnTop());
      taskbar->setEnabled(window.supportsTaskbarVisibility());
      taskbar->setSelected(true);
      opacity->setEnabled(window.supportsOpacity());
      opacity->setLayoutParameters(opacity->layoutParameters().withGrow(1.0_sd));
      (void)onTop->addEventListener(EventType::ACTION, onEvent(Function<void()>([window, onTop]() mutable {
            window.setAlwaysOnTop(onTop->isSelected());
         })));
      (void)taskbar->addEventListener(EventType::ACTION, onEvent(Function<void()>([window, taskbar]() mutable {
            window.setShownInTaskbar(taskbar->isSelected());
         })));
      (void)opacity->addEventListener(EventType::VALUE_CHANGED,
                                      onEvent(Function<void()>([window, opacity, parts]() mutable {
            window.setOpacity(opacity->value());
            parts.getOpacity()->setText(String::format("Opacity {:.0f}%"_s, opacity->value() * 100.0_sd));
         })));
      fade->addChild(SafePointer<Component>(parts.getOpacity()));
      fade->addChild(SafePointer<Component>(opacity));
      body->addChild(alone(SafePointer<Component>(onTop)));
      body->addChild(alone(SafePointer<Component>(taskbar)));
      body->addChild(SafePointer<Component>(fade));
   }

private:
   /** @brief A filled disc on a clear square, drawn a pixel at a time so the example needs no file. */
   static Image disc(sint red, sint green, sint blue) {
      const sint           size = 32_si;
      DynamicArray<subyte> pixels(size * size * 4_si);

      for (sint y = 0_si; y < size; ++y) {
         for (sint x = 0_si; x < size; ++x) {
            const sint  dx     = x * 2_si + 1_si - size;
            const sint  dy     = y * 2_si + 1_si - size;
            const sbool inside = dx * dx + dy * dy <= (size - 2_si) * (size - 2_si);

            pixels.add(static_cast<subyte>(red));
            pixels.add(static_cast<subyte>(green));
            pixels.add(static_cast<subyte>(blue));
            pixels.add(static_cast<subyte>(inside ? 255_si : 0_si));
         }
      }
      return(Image(Bitmap(size, size, Bitmap::PixelFormat::RGBA8, pixels.releaseAsArray())));
   }

   static SafePointer<Label> heading(const String& text) {
      return(SafePointer<Label>::create(text));
   }

   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   /** @brief A control at its own width: a Column would stretch it across the window. */
   static SafePointer<Component> alone(SafePointer<Component> control) {
      SafePointer<Row> row = SafePointer<Row>::create(0.0_sd);

      row->addChild(control);
      return(SafePointer<Component>(row));
   }

   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }
};
} // namespace com::example::ui::windows

SRISHTI_UI_MAIN(com::example::ui::windows::TrayAndWindowFlagsDemo)
