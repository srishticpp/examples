/*
 * Config mapper guide settings reflection metadata.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/config/mapper/ApplicationSettings.hpp"
#include "com/example/config/mapper/DeploymentProfile.hpp"

#include "com/srishticpp/config/ConfigAnnotations.hpp"
#include "com/srishticpp/json/JsonAnnotations.hpp"
#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/xml/XmlAnnotations.hpp"

using com::example::config::mapper::ApplicationSettings;

SR_CLASS(ApplicationSettings,
   SR_CLASS_ANNOTATIONS(
      SA_ConfigFile("application.json"),
      SA_Description("Sample object used by the config mapper guide")
   ),
   SR_METHOD(setName,
      SA_ConfigSetter("app.name"),
      SA_ConfigRequired(),
      SA_JsonProperty("name"),
      SA_XmlElement("name")
   ),
   SR_METHOD(setHost,
      SA_ConfigSetter("app.host"),
      SA_ConfigDefault("localhost"),
      SA_JsonProperty("host"),
      SA_XmlElement("host")
   ),
   SR_METHOD(setPort,
      SA_ConfigSetter("app.port"),
      SA_ConfigDefault("8080"),
      SA_JsonProperty("port"),
      SA_XmlElement("port")
   ),
   SR_METHOD(setSecure,
      SA_ConfigSetter("app.secure"),
      SA_ConfigDefault("false"),
      SA_JsonProperty("secure"),
      SA_XmlElement("secure")
   ),
   SR_METHOD(setProfile,
      SA_ConfigSetter("app.profile"),
      SA_ConfigDefault("DEV"),
      SA_JsonProperty("profile"),
      SA_XmlElement("profile")
   ),
   SR_METHOD(setApiToken,
      SA_ConfigSetter("app.apiToken"),
      SA_ConfigRequired(),
      SA_JsonProperty("apiToken"),
      SA_XmlElement("apiToken")
   ),
   SR_METHOD(getApiToken,
      SA_ConfigSecretGetter(),
      SA_Description("Sensitive API token; diagnostics should mask this value")
   ),
   SR_CONSTRUCTOR()
);
