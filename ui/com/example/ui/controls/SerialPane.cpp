// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the round 9 playground's Serial tab.
#include "com/example/ui/controls/SerialPane.hpp"

#include "com/example/ui/controls/ModuleTasks.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/serial/SerialException.hpp"
#include "com/srishticpp/serial/SerialPort.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::serial;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

SafePointer<Component> SerialPane::create(SafePointer<LogView> log) {
   SafePointer<Column> pane = SafePointer<Column>::create(10.0_sd);
   SafePointer<DefaultListModel<String> > found = SafePointer<DefaultListModel<String> >::create(Array<String>());
   SafePointer<ListView<String> >         ports = SafePointer<ListView<String> >::create(
      SafePointer<ListModel<String> >(found));
   SafePointer<FormLayout>        form = SafePointer<FormLayout>::create();
   SafePointer<TextField>         name = SafePointer<TextField>::create(String::EMPTY);
   SafePointer<ComboBox<String> > baud = SafePointer<ComboBox<String> >::create(
      SafePointer<ListModel<String> >(SafePointer<DefaultListModel<String> >::create(
                                         Array<String>::of("9600"_s, "19200"_s, "38400"_s, "57600"_s, "115200"_s))));
   SafePointer<TextField>               line    = SafePointer<TextField>::create("hello"_s);
   SafePointer<Row>                     actions = SafePointer<Row>::create(8.0_sd);
   SafePointer<Row>                     sending = SafePointer<Row>::create(8.0_sd);
   const EventQueue                     queue   = EventQueue::current();
   const WeakPointer<LogView>           weakLog(log);
   const WeakPointer<ListView<String> > weakPorts(ports);
   const WeakPointer<TextField>         weakName(name);
   const WeakPointer<ComboBox<String> > weakBaud(baud);
   const WeakPointer<TextField>         weakLine(line);
   // The names the list shows, row for row, and the port open now, if one is; both on the UI thread alone.
   SafePointer<DynamicArray<String> >     names = SafePointer<DynamicArray<String> >::create();
   SafePointer<DynamicArray<SerialPort> > open  = SafePointer<DynamicArray<SerialPort> >::create();

   Function<void()> refresh([found, names, log]() mutable {
                            const Array<SerialPortInfo> listed = SerialPort::list();
                            DynamicArray<String> rows(listed.length());

                            names->clear();
                            for (sint i = 0_si; i < listed.length(); ++i) {
                               const SerialPortInfo info = listed[i];

                               names->add(info.name());
                               rows.add(info.isUsb() ?
                                        String::format("{}  {}  (USB {:04x}:{:04x})"_s, info.name(), info.description(),
                                                       info.vendorId(), info.productId()) :
                                        String::format("{}  {}"_s, info.name(), info.description()));
                            }
                            found->setAll(rows.releaseAsArray());
                            log->append(String::format("Serial: {} port(s){}"_s, names->size(),
                                                       names->isEmpty() ? " -- plug a device in and refresh"_s :
                                                       String::EMPTY));
         });

   ports->setLayoutParameters(ports->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   (void)ports->addEventListener(EventType::SELECTION_CHANGED, Function<void(SafePointer<Event>)>(
                                    [weakPorts, weakName, found, names](SafePointer<Event>) {
         SafePointer<ListView<String> > list  = weakPorts.lock();
         SafePointer<TextField>         field = weakName.lock();

         if (!list || !field) {
            return;
         }
         const sint row = found->indexOf(list->selectedItem().orElse(String::EMPTY));

         if (row >= 0_si && row < names->size()) {
            field->setText(names.get()[row]);
         }
      }));
   baud->selectIndex(4_si);
   actions->addChild(ModuleTasks::button("Refresh"_s, refresh));
   actions->addChild(ModuleTasks::button("Open"_s, Function<void()>([queue, weakLog, weakName, weakBaud, open, log]()
                                                                    mutable {
         SafePointer<TextField>         field = weakName.lock();
         SafePointer<ComboBox<String> > rate  = weakBaud.lock();

         if (!field || !rate) {
            return;
         }
         if (!open->isEmpty()) {
            log->append(String::format("Serial: {} is already open"_s, open.get()[0_si].name()));
            return;
         }
         if (field->text().isEmpty()) {
            log->append("Serial: pick a port, or type its name"_s);
            return;
         }
         SerialPort port(field->text());
         const sint speed = Integer::parseInt(rate->selectedItem().orElse("9600"_s));

         try {
            // A read waits half a second at most, then says it timed out; the reader below just reads again.
            port.open(SerialPortConfig(speed).withReadTimeout(500_sl).withWriteTimeout(1000_sl));
         } catch (const SerialException& failure) {
            log->append(String::format("Serial: could not open {}: {}"_s, port.name(), failure.getMessage()));
            return;
         }
         open->add(port);
         log->append(String::format("Serial: {} open at {} baud"_s, port.name(), speed));
         ModuleTasks::run(queue, weakLog, Function<void()>([queue, weakLog, port, open]() mutable {
            SafePointer<InputStream> in = port.getInputStream();
            StringBuilder heard;

            while (true) {
               const sint b = in->read();

               if (b >= 0_si) {
                  if (b == '\n') {
                     ModuleTasks::report(queue, weakLog, String::format("Serial < {}"_s, heard.toString()));
                     heard = StringBuilder();
                  } else if (b != '\r') {
                     heard.append(static_cast<schar>(b));
                  }
                  continue;
               }
               const SerialReadStatus why = port.lastReadStatus();

               if (why == SerialReadStatus::TIMEOUT || why == SerialReadStatus::CANCELLED) {
                  if (heard.length() > 0_si) {      // a device that sends no newline still shows what it sent
                     ModuleTasks::report(queue, weakLog, String::format("Serial < {}"_s, heard.toString()));
                     heard = StringBuilder();
                  }
                  continue;
               }
               ModuleTasks::report(queue, weakLog, why == SerialReadStatus::DISCONNECTED ?
                                   "Serial: the device was unplugged"_s : "Serial: closed"_s);
               ModuleTasks::later(queue, Function<void()>([port, open]() mutable {
                  if (open->isEmpty()) {
                     return;
                  }
                  const SerialPort current = open.get()[0_si];

                  if (current.equals(port)) {
                     port.close();
                     open->clear();
                  }
               }));
               return;
            }
         }));
      })));
   actions->addChild(ModuleTasks::button("Close"_s, Function<void()>([open, log]() mutable {
         if (open->isEmpty()) {
            log->append("Serial: no port is open"_s);
            return;
         }
         SerialPort port = open.get()[0_si];

         open->clear();
         port.close();   // wakes the reader, which reports the port closed
      })));
   sending->addChild(line);
   sending->addChild(ModuleTasks::button("Send"_s, Function<void()>([queue, weakLog, weakLine, open, log]() mutable {
         SafePointer<TextField> field = weakLine.lock();

         if (!field) {
            return;
         }
         if (open->isEmpty()) {
            log->append("Serial: open a port first"_s);
            return;
         }
         SerialPort port   = open.get()[0_si];
         const String sent = field->text();

         // A write waits for the device's flow control, up to its timeout: off the UI thread.
         ModuleTasks::run(queue, weakLog, Function<void()>([queue, weakLog, port, sent]() mutable {
            port.getOutputStream()->write(String::format("{}\n"_s, sent).getBytes());
            ModuleTasks::report(queue, weakLog, String::format("Serial > {}"_s, sent));
         }));
      })));
   line->setLayoutParameters(line->layoutParameters().withGrow(1.0_sd));
   form->addRow("Port"_s, name);
   form->addRow("Baud"_s, baud);
   pane->setLayoutParameters(pane->layoutParameters().withMargin(Insets(12.0_sd)));
   // The controls above the list, which grows with the ports found and would push them away from the pointer.
   pane->addChild(form);
   pane->addChild(actions);
   pane->addChild(sending);
   pane->addChild(SafePointer<Label>::create("Serial ports on this machine -- pick one to fill in its name:"_s));
   pane->addChild(ports);
   refresh.apply();
   return(pane);
}
} // namespace com::example::ui::controls
