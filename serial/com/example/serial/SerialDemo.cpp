// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti serial: list the serial ports, then open one, send a line and print what comes back -- from a console
// program. Run it with no arguments to list the ports, or with a port name and an optional baud rate:
//    SerialDemo COM3 115200        SerialDemo /dev/ttyACM0
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/serial/SerialException.hpp"
#include "com/srishticpp/serial/SerialPort.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::serial;

namespace com::example::serial {

class SerialDemo {
public:
   static void main(const Array<String>& args) {
      const Array<SerialPortInfo> ports = SerialPort::list();

      // Find a device by its USB identifiers rather than by a name the system may hand out differently next time:
      // 0x2341 is Arduino, 0x0403 FTDI, 0x10C4 Silicon Labs, 0x1A86 WCH.
      System::out.println(String::format("{} serial port(s):"_s, ports.length()));
      for (sint i = 0_si; i < ports.length(); ++i) {
         System::out.println(String::format("  {}"_s, ports[i]));
      }
      if (args.length() < 1_si) {
         System::out.println("Pass a port name, and optionally a baud rate, to talk to it."_s);
         return;
      }
      const sint baud = args.length() > 1_si ? Integer::parseInt(args[1_si]) : 9600_si;
      SerialPort port(args[0_si]);

      try {
         // A read waits a second at most for its first byte, then returns -1 and says why.
         port.open(SerialPortConfig(baud).withReadTimeout(1000_sl).withWriteTimeout(1000_sl));
      } catch (const SerialException& failure) {
         System::out.println(String::format("Could not open it: {}"_s, failure.getMessage()));
         return;
      }
      port.getOutputStream()->write("hello\n"_s.getBytes());
      SafePointer<InputStream> in = port.getInputStream();

      for (sint quiet = 0_si; quiet < 3_si;) {
         const sint b = in->read();

         if (b >= 0_si) {
            System::out.print(String::valueOf(static_cast<schar>(b)));
            quiet = 0_si;
            continue;
         }
         const SerialReadStatus why = port.lastReadStatus();

         if (why == SerialReadStatus::DISCONNECTED) {
            System::out.println("\nThe device was unplugged."_s);
            break;
         }
         ++quiet;   // a timeout: nothing in the last second
      }
      System::out.println("\nDone."_s);
      port.close();
   }
};
} // namespace com::example::serial

SRISHTI_MAIN(com::example::serial::SerialDemo)
