// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti bluetooth: list the devices the system has paired with, then scan for nearby Bluetooth LE devices for five
// seconds, then -- given a device's identifier --
// connect to it and list its services and characteristics, reading each one that can be read. Run it with no
// arguments to scan, or with an identifier the scan printed to connect:
//    BluetoothDemo             BluetoothDemo F0:13:C3:2B:9A:01
#include "com/srishticpp/bluetooth/BluetoothAdapter.hpp"
#include "com/srishticpp/bluetooth/BluetoothScanner.hpp"
#include "com/srishticpp/concurrent/ExecutionException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::bluetooth;
using com::srishticpp::concurrent::ExecutionException;

namespace com::example::bluetooth {

class BluetoothDemo {
public:
   static void main(const Array<String>& args) {
      const BluetoothAdapterState state = BluetoothAdapter::state();

      System::out.println(String::format("radio: {} ({})"_s, BluetoothAdapter::nameOf(state), BluetoothAdapter::name()));
      if (state != BluetoothAdapterState::ON) {
         System::out.println("Turn Bluetooth on, or allow this program to use it, and try again."_s);
         return;
      }
      // What the system has paired with, from its records: headphones that are switched off are listed too.
      try {
         const Array<BluetoothPairedDevice> paired = BluetoothAdapter::pairedDevices().get();

         for (sint i = 0_si; i < paired.length(); ++i) {
            System::out.println(String::format("paired: {} ({})"_s, paired[i],
                                               paired[i].type() == BluetoothDeviceType::CLASSIC ?
                                               "listed; the system connects it"_s : "connectable over LE"_s));
         }
      } catch (const ExecutionException& failure) {
         System::out.println(String::format("paired devices: {}"_s, failure.getCause().getMessage()));
      }
      if (args.length() < 1_si) {
         scan();
      } else {
         explore(BluetoothAdapter::device(args[0_si]));
      }
   }

private:
   static void scan() {
      BluetoothScanner scanner;

      // Each advertisement is reported; a device advertises many times a second, so this prints it often.
      scanner.setResultHandler(Function<void(BluetoothScanResult)>([](BluetoothScanResult heard) {
            if (!heard.device().name().isEmpty()) {
               System::out.println(String::format("  {}"_s, heard));
            }
         }));
      scanner.start();
      System::out.println("Scanning for five seconds..."_s);
      Thread::sleep(5000_sl);
      scanner.stop();   // nothing more reaches the handler once this returns
   }

   static void explore(const BluetoothDevice& device) {
      try {
         GattClient client = device.connect().get();

         System::out.println(String::format("connected to {}"_s, device));
         for (const GattService& service : client.discoverServices().get()) {
            System::out.println(String::format("service {}"_s, service.uuid()));
            for (GattCharacteristic characteristic : service.characteristics()) {
               StringBuilder line(String::format("  characteristic {} properties 0x{:02x}"_s, characteristic.uuid(),
                                                 characteristic.properties()));

               if ((characteristic.properties() & GattProperty::READ) != 0_si) {
                  line.append(String::format(", {} bytes"_s, characteristic.read().get().length()));
               }
               System::out.println(line.toString());
            }
         }
         client.disconnect();
      } catch (const ExecutionException& failure) {
         System::out.println(String::format("Bluetooth failed: {}"_s, failure.getMessage()));
      }
   }
};
} // namespace com::example::bluetooth

SRISHTI_MAIN(com::example::bluetooth::BluetoothDemo)
