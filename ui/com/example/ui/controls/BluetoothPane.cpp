// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the round 9 playground's Bluetooth tab.
#include "com/example/ui/controls/BluetoothPane.hpp"

#include "com/example/ui/controls/ModuleTasks.hpp"
#include "com/srishticpp/bluetooth/BluetoothAdapter.hpp"
#include "com/srishticpp/bluetooth/BluetoothScanner.hpp"
#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::bluetooth;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

SafePointer<Component> BluetoothPane::create(SafePointer<LogView> log) {
   SafePointer<Column> pane  = SafePointer<Column>::create(10.0_sd);
   SafePointer<Label>  radio = SafePointer<Label>::create(String::EMPTY);
   SafePointer<DefaultListModel<String> > rows = SafePointer<DefaultListModel<String> >::create(Array<String>());
   SafePointer<ListView<String> >         list = SafePointer<ListView<String> >::create(
      SafePointer<ListModel<String> >(rows));
   SafePointer<DefaultListModel<String> > pairedRows = SafePointer<DefaultListModel<String> >::create(Array<String>());
   SafePointer<ListView<String> >         pairedList = SafePointer<ListView<String> >::create(
      SafePointer<ListModel<String> >(pairedRows));
   SafePointer<CheckBox> named = SafePointer<CheckBox>::create("Named devices only"_s);
   // Wrapped: six buttons do not fit a phone in one line.
   SafePointer<WrapLayout>              actions = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);
   SafePointer<Row>                     both    = SafePointer<Row>::create(16.0_sd);
   SafePointer<Column>                  left    = SafePointer<Column>::create(6.0_sd);
   SafePointer<Column>                  right   = SafePointer<Column>::create(6.0_sd);
   SafePointer<BluetoothScanner>        scanner = SafePointer<BluetoothScanner>::create();
   const EventQueue                     queue   = EventQueue::current();
   const WeakPointer<LogView>           weakLog(log);
   const WeakPointer<Label>             weakRadio(radio);
   const WeakPointer<ListView<String> > weakList(list);
   const WeakPointer<ListView<String> > weakPairedList(pairedList);
   const WeakPointer<CheckBox>          weakNamed(named);
   // On the UI thread alone: every device heard and the line it shows, the identifiers the list shows row for row
   // (the named-only switch leaves some out), the paired devices row for row, and the connection open now.
   SafePointer<DynamicArray<BluetoothDevice> >       devices = SafePointer<DynamicArray<BluetoothDevice> >::create();
   SafePointer<DynamicArray<String> >                lines   = SafePointer<DynamicArray<String> >::create();
   SafePointer<DynamicArray<String> >                shown   = SafePointer<DynamicArray<String> >::create();
   SafePointer<DynamicArray<BluetoothPairedDevice> > paired  =
      SafePointer<DynamicArray<BluetoothPairedDevice> >::create();
   SafePointer<DynamicArray<GattClient> > held = SafePointer<DynamicArray<GattClient> >::create();
   // Set from Connect until its connection is held or has failed: a second press meanwhile would connect twice.
   SafePointer<Atomic<sbool> > connecting = SafePointer<Atomic<sbool> >::create(false);

   Function<void()> readRadio([weakRadio]() {
                              SafePointer<Label> label = weakRadio.lock();

                              if (label) {
                                 label->setText(String::format("{} ({})"_s,
                                                               BluetoothAdapter::nameOf(BluetoothAdapter::state()),
                                                               // CoreBluetooth names no adapter even while the radio is
                                                               // on: "no adapter" beside ON read as a contradiction.
                                                               BluetoothAdapter::name().isEmpty() ? "name unknown"_s :
                                                               BluetoothAdapter::name()));
                              }
         });
   // The list again from every device heard, as the switch says: most of what a scan hears never says its name.
   Function<void()> rebuild([rows, devices, lines, shown, weakNamed]() mutable {
                            SafePointer<CheckBox> only = weakNamed.lock();
                            const sbool onlyNamed      = only && only->isSelected();
                            DynamicArray<String>  kept(devices->size());

                            shown->clear();
                            for (sint i = 0_si; i < devices->size(); ++i) {
                               if (!onlyNamed || !devices.get()[i].name().isEmpty()) {
                                  shown->add(devices.get()[i].id());
                                  kept.add(lines.get()[i]);
                               }
                            }
                            rows->setAll(kept.releaseAsArray());
         });
   // The system's paired devices, read on a thread of their own: the system answers from its records.
   Function<void()> readPaired([queue, weakLog, pairedRows, paired, log]() mutable {
                               log->append("Bluetooth: reading the paired devices..."_s);
                               ModuleTasks::run(queue, weakLog, Function<void()>([queue, weakLog, pairedRows, paired]()
                                                                                 mutable {
                                                                                 const Array<BluetoothPairedDevice> listed = BluetoothAdapter::pairedDevices().get();

                                                                                 ModuleTasks::later(queue, Function<void()>([pairedRows, paired, listed]() mutable {
                                                                                                                            DynamicArray<String> texts(listed.length());

                                                                                                                            paired->clear();
                                                                                                                            for (sint i = 0_si; i < listed.length(); ++i) {
                                                                                                                               const BluetoothPairedDevice device = listed[i];

                                                                                                                               paired->add(device);
                                                                                                                               texts.add(String::format("{}   {}   {}{}"_s, device.name().isEmpty() ? "(no name)"_s : device.name(),
                                                                                                                                                        device.id(), BluetoothPairedDevice::nameOf(device.type()),
                                                                                                                                                        device.isConnected() ? "   connected"_s : String::EMPTY));
                                                                                                                            }
                                                                                                                            pairedRows->setAll(texts.releaseAsArray());
               }));
                                                                                 ModuleTasks::report(queue, weakLog, String::format("Bluetooth: {} paired device(s)"_s, listed.length()));
            }));
         });

   readRadio.apply();
   named->setSelected(true);
   (void)named->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                    [rebuild](SafePointer<Event>) mutable {
         rebuild.apply();
      }));
   // A device advertises many times a second: each is one row, kept at its latest signal strength. Its name comes in
   // only some of its advertisements -- the scan response -- so a row keeps the name it was last given.
   scanner->setHandlerExecutor(queue.executor());
   scanner->setResultHandler(Function<void(BluetoothScanResult)>([rows, devices, lines, shown, weakNamed](
                                                                    BluetoothScanResult heard) mutable {
         BluetoothDevice device = heard.device();
         sint at = -1_si;

         for (sint i = 0_si; i < devices->size(); ++i) {
            if (devices.get()[i].id().equals(device.id())) {
               at = i;
               break;
            }
         }
         if (at >= 0_si && device.name().isEmpty()) {
            device = devices.get()[at];   // the same device, as it was when it last said its name
         }
         const String text = String::format("{}   {}   {} dBm{}"_s, device.name().isEmpty() ? "(no name)"_s :
                                            device.name(), device.id(), heard.rssi(),
                                            heard.isConnectable() ? String::EMPTY : "   not connectable"_s);

         if (at < 0_si) {
            devices->add(device);
            lines->add(text);
         } else {
            (void)devices->set(at, device);
            (void)lines->set(at, text);
         }
         SafePointer<CheckBox> only = weakNamed.lock();

         if (only && only->isSelected() && device.name().isEmpty()) {
            return;   // left out until it says its name
         }
         for (sint row = 0_si; row < shown->size(); ++row) {
            if (shown.get()[row].equals(device.id())) {
               if (!rows->get(row).equals(text)) {
                  (void)rows->set(row, text);
               }
               return;
            }
         }
         shown->add(device.id());   // new, or newly named
         rows->add(text);
      }));
   scanner->setErrorHandler(Function<void(String)>([log](String reason) mutable {
         log->append(String::format("Bluetooth: the scan stopped -- {}"_s, reason));
      }));
   actions->addChild(ModuleTasks::button("Scan"_s, Function<void()>([scanner, readRadio, log]() mutable {
         readRadio.apply();
         if (BluetoothAdapter::state() != BluetoothAdapterState::ON) {
            log->append("Bluetooth: turn the radio on, or allow this program to use it"_s);
            return;
         }
         if (scanner->isScanning()) {
            log->append("Bluetooth: already scanning"_s);
            return;
         }
         scanner->start();
         log->append("Bluetooth: scanning -- Stop when the device you want is listed"_s);
      })));
   actions->addChild(ModuleTasks::button("Stop"_s, Function<void()>([scanner, devices, shown, log]() mutable {
         if (!scanner->isScanning()) {
            log->append("Bluetooth: not scanning"_s);
            return;
         }
         scanner->stop();   // nothing more reaches the handler once this returns
         log->append(String::format("Bluetooth: stopped, {} device(s) heard, {} shown"_s, devices->size(),
                                    shown->size()));
      })));
   actions->addChild(ModuleTasks::button("Clear"_s, Function<void()>([rows, devices, lines, shown]() mutable {
         devices->clear();
         lines->clear();
         shown->clear();
         rows->clear();
      })));
   actions->addChild(ModuleTasks::button("Paired devices"_s, readPaired));
   actions->addChild(ModuleTasks::button("Connect"_s, Function<void()>([queue, weakLog, weakList, weakPairedList, rows,
                                                                        pairedRows, devices, shown, paired, held,
                                                                        connecting, log]() mutable {
         SafePointer<ListView<String> > nearby  = weakList.lock();
         SafePointer<ListView<String> > pairing = weakPairedList.lock();

         if (!nearby || !pairing) {
            return;
         }
         if (!held->isEmpty()) {
            log->append("Bluetooth: disconnect first"_s);
            return;
         }
         if (connecting->get()) {
            log->append("Bluetooth: still connecting"_s);
            return;
         }
         // A device heard nearby, else a paired one that speaks Bluetooth LE.
         BluetoothDevice device(null);
         const sint row = rows->indexOf(nearby->selectedItem().orElse(String::EMPTY));

         if (row >= 0_si && row < shown->size()) {
            for (sint i = 0_si; i < devices->size(); ++i) {
               if (devices.get()[i].id().equals(shown.get()[row])) {
                  device = devices.get()[i];
               }
            }
         } else {
            const sint pick = pairedRows->indexOf(pairing->selectedItem().orElse(String::EMPTY));

            if (pick >= 0_si && pick < paired->size()) {
               const BluetoothPairedDevice chosen = paired.get()[pick];

               if (chosen.type() == BluetoothDeviceType::CLASSIC) {
                  log->append(String::format("Bluetooth: {} is Bluetooth Classic -- the system connects it; this "
                                             "module connects to Bluetooth LE devices"_s, chosen.name()));
                  return;
               }
               device = chosen.device();
            }
         }
         if (device.isNull()) {
            log->append("Bluetooth: pick a device in either list first"_s);
            return;
         }
         log->append(String::format("Bluetooth: connecting to {}..."_s, device.id()));
         connecting->set(true);
         ModuleTasks::run(queue, weakLog, Function<void()>([queue, weakLog, device, held, connecting]() mutable {
            GattClient client(null);

            try {
               client = device.connect().get();
            } catch (const Throwable&) {
               ModuleTasks::later(queue, Function<void()>([connecting]() mutable {
                  connecting->set(false);
               }));
               throw;   // reported by the task
            }

            client.setHandlerExecutor(queue.executor());
            // Weakly: the client holds its handler, and a handler holding the client would keep both forever.
            const WeakPointer<DynamicArray<GattClient> > weakHeld(held);

            client.setDisconnectHandler(Function<void(String)>([weakLog, weakHeld](String reason) mutable {
               SafePointer<DynamicArray<GattClient> > holder = weakHeld.lock();

               if (holder) {
                  holder->clear();
               }
               SafePointer<LogView> shownLog = weakLog.lock();

               if (shownLog) {
                  shownLog->append(String::format("Bluetooth: disconnected -- {}"_s, reason));
               }
            }));
            ModuleTasks::later(queue, Function<void()>([held, connecting, client]() mutable {
               held->clear();
               held->add(client);
               connecting->set(false);
            }));
            ModuleTasks::report(queue, weakLog, String::format("Bluetooth: connected to {}"_s, device));
            const Array<GattService> services = client.discoverServices().get();

            for (sint s = 0_si; s < services.length(); ++s) {
               ModuleTasks::report(queue, weakLog, String::format("  service {}"_s, services[s].uuid()));
               const Array<GattCharacteristic> parts = services[s].characteristics();

               for (sint c = 0_si; c < parts.length(); ++c) {
                  GattCharacteristic part = parts[c];
                  StringBuilder text(String::format("    characteristic {} properties 0x{:02x}"_s, part.uuid(),
                                                    part.properties()));

                  if ((part.properties() & GattProperty::READ) != 0_si) {
                     try {
                        const Array<subyte> value = part.read().get();

                        text.append(String::format(", {} byte(s):"_s, value.length()));
                        for (sint b = 0_si; b < Math::min(value.length(), 16_si); ++b) {
                           text.append(String::format(" {:02x}"_s, static_cast<sint>(value[b])));
                        }
                     } catch (const Throwable& failure) {
                        text.append(String::format(", read refused: {}"_s, ModuleTasks::reasonOf(failure)));
                     }
                  }
                  ModuleTasks::report(queue, weakLog, text.toString());
               }
            }
         }));
      })));
   actions->addChild(ModuleTasks::button("Disconnect"_s, Function<void()>([held, log]() mutable {
         if (held->isEmpty()) {
            log->append("Bluetooth: not connected"_s);
            return;
         }
         GattClient client = held.get()[0_si];

         held->clear();
         client.disconnect();   // the client's handler logs it, with the reason
      })));
   pairedList->setLayoutParameters(pairedList->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   list->setLayoutParameters(list->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   left->addChild(SafePointer<Label>::create("Paired with this computer, in range or not:"_s));
   left->addChild(pairedList);
   left->setLayoutParameters(left->layoutParameters().withGrow(2.0_sd).withShrink(1.0_sd));
   right->addChild(SafePointer<Label>::create("Heard nearby -- pick one and Connect:"_s));
   right->addChild(list);
   right->setLayoutParameters(right->layoutParameters().withGrow(3.0_sd).withShrink(1.0_sd));
   both->addChild(left);
   both->addChild(right);
   both->setLayoutParameters(both->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   pane->setLayoutParameters(pane->layoutParameters().withMargin(Insets(12.0_sd)));
   // The buttons above the lists: a scan grows its list, and buttons below it would move away from the pointer.
   pane->addChild(radio);
   pane->addChild(actions);
   pane->addChild(named);
   pane->addChild(both);
   readPaired.apply();
   return(pane);
}
} // namespace com::example::ui::controls
