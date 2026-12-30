// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti sensors: list the device's sensors, read each one present for a moment, and ask where the device is --
// from a console program, with no window and no event loop.
#include "com/srishticpp/concurrent/CountDownLatch.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/sensors/Geolocator.hpp"
#include "com/srishticpp/sensors/Sensor.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::sensors;
using com::srishticpp::concurrent::CountDownLatch;
using com::srishticpp::time::Duration;

namespace com::example::sensors {

class SensorsDemo {
public:
   static void main(sunused const Array<String>& args) {
      const Array<SensorType> types = Array<SensorType>::of(SensorType::ACCELEROMETER, SensorType::GYROSCOPE,
                                                            SensorType::MAGNETOMETER, SensorType::COMPASS,
                                                            SensorType::AMBIENT_LIGHT);
      const Array<String> names = Array<String>::of("accelerometer"_s, "gyroscope"_s, "magnetometer"_s,
                                                    "compass"_s, "light sensor"_s);

      for (sint i = 0_si; i < types.length(); ++i) {
         Sensor sensor(types[i]);

         // Ask first: most desktop computers have none of these, and a sensor that is not there refuses to start.
         if (!sensor.isAvailable()) {
            System::out.println(String::format("{}: not on this device"_s, names[i]));
            continue;
         }
         // Handlers run on the module's sensor thread, one at a time; a handler slower than the sensor is handed
         // the latest reading when it is ready.
         sensor.setReadingHandler(Function<void(SensorReading)>([](SensorReading reading) {
               System::out.println(String::format("  {}"_s, reading));
            }));
         // A sensor that is there can still be refused -- on Linux, iio-sensor-proxy lets only the active local
         // session claim one -- and without this the second would pass in silence.
         sensor.setErrorHandler(Function<void(String)>([](String reason) {
               System::out.println(String::format("  stopped: {}"_s, reason));
            }));
         sensor.setInterval(250_sl);
         sensor.start();
         System::out.println(String::format("{}: reading for a second"_s, names[i]));
         Thread::sleep(1000_sl);
         sensor.stop();   // no reading reaches the handler once this returns
      }
      askWhereTheDeviceIs();
   }

private:
   static void askWhereTheDeviceIs() {
      if (!Geolocator::isSupported()) {
         System::out.println("location: no location service on this system"_s);
         return;
      }
      Geolocator     locator;
      CountDownLatch answered(1_sl);

      locator.setLocationHandler(Function<void(Location)>([answered](Location here) mutable {
            System::out.println(String::format("location: {}"_s, here));
            answered.countDown();
         }));
      // Refused, the reason says so: on Windows, location services or "Let desktop apps access your location" is
      // off in the privacy settings.
      locator.setErrorHandler(Function<void(LocationError, String)>([answered](LocationError kind,
                                                                               String why) mutable {
            System::out.println(String::format("location: {} ({})"_s, why,
                                               kind == LocationError::NOT_PERMITTED ? "not permitted"_s :
                                               kind == LocationError::UNAVAILABLE ? "unavailable"_s : "failed"_s));
            answered.countDown();
         }));
      locator.requestLocation();
      if (!answered.await(Duration::ofSeconds(30_sl))) {
         System::out.println("location: no answer within 30 seconds"_s);
      }
   }
};
} // namespace com::example::sensors

SRISHTI_MAIN(com::example::sensors::SensorsDemo)
