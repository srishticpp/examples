/*
 * Runnable guide for binding reflected config classes.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/config/mapper/ApplicationSettings.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/config/Config.hpp"
#include "com/srishticpp/config/ConfigBuilder.hpp"
#include "com/srishticpp/config/JsonConfigSource.hpp"
#include "com/srishticpp/config/PropertiesConfigSource.hpp"
#include "com/srishticpp/config/XmlConfigSource.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/Properties.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"

using namespace com::srishticpp::config;
using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;

namespace com::example::config::mapper {

/**
 * @brief Runnable guide to binding one reflected settings class from properties, JSON and XML sources.
 */
class MapperGuide {
public:
   static void main(sunused const Array<String>& args) {
      printSettings("properties"_s, loadFromProperties());
      printSettings("json"_s, loadFromJson());
      printSettings("xml"_s, loadFromXml());
   }

private:

   /**
    * @brief Returns the constant name of a deployment profile.
    */
   static String profileName(DeploymentProfile profile) {
      switch (profile) {
      case DeploymentProfile::DEV:
         return("DEV"_s);

      case DeploymentProfile::STAGE:
         return("STAGE"_s);

      case DeploymentProfile::PROD:
         return("PROD"_s);
      }
      return("UNKNOWN"_s);
   }

   /**
    * @brief Prints every bound property of the settings under a label.
    */
   static void printSettings(const String& label, const ApplicationSettings& settings) {
      System::out.println(label + " name = "_s + settings.getName());
      System::out.println(label + " host = "_s + settings.getHost());
      System::out.formatln("{} port = {}"_s, label, settings.getPort());
      System::out.formatln("{} secure = {}"_s, label, settings.isSecure());
      System::out.println(label + " profile = "_s + profileName(settings.getProfile()));
      System::out.formatln("{} token length = {}"_s, label, settings.getApiToken().length());
   }

   /**
    * @brief Binds the settings from an in-memory Properties source.
    */
   static ApplicationSettings loadFromProperties() {
      Properties properties;

      properties.setProperty("app.name"_s, "Properties Service"_s);
      properties.setProperty("app.host"_s, "properties.local"_s);
      properties.setProperty("app.port"_s, "7070"_s);
      properties.setProperty("app.secure"_s, "false"_s);
      properties.setProperty("app.profile"_s, "DEV"_s);
      properties.setProperty("app.apiToken"_s, "props-token"_s);

      return(Config::builder()
             .source(PropertiesConfigSource(properties))
             .load()
             .bind<ApplicationSettings>());
   }

   /**
    * @brief Binds the settings from a JSON document.
    */
   static ApplicationSettings loadFromJson() {
      const String json =
         R"({"app":{"name":"JSON Service","host":"json.local",)"
         R"("port":9090,"secure":true,"profile":"STAGE","apiToken":"json-token"}})"_s;

      return(Config::builder()
             .source(JsonConfigSource("application-json"_s, json))
             .load()
             .bind<ApplicationSettings>());
   }

   /**
    * @brief Binds the settings from an XML file written to a temporary location.
    */
   static ApplicationSettings loadFromXml() {
      const String xml =
         R"(<settings>)"
         R"(<app>)"
         R"(<name>XML Service</name>)"
         R"(<host>xml.local</host>)"
         R"(<port>8443</port>)"
         R"(<secure>true</secure>)"
         R"(<profile>PROD</profile>)"
         R"(<apiToken>xml-token</apiToken>)"
         R"(</app>)"
         R"(</settings>)"_s;
      File file = File::createTempFile("srishti-config-guide"_s, ".xml"_s);

      Files::writeString(file, xml);
      ApplicationSettings settings = Config::builder()
                                     .source(XmlConfigSource(file))
                                     .load()
                                     .bind<ApplicationSettings>();
      Files::deleteIfExists(file);   // loaded; the example leaves nothing behind
      return(settings);
   }
};
} // namespace com::example::config::mapper

SRISHTI_MAIN(com::example::config::mapper::MapperGuide)
