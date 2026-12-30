/*
 * Config mapper guide settings class declaration.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_CONFIG_MAPPER_APPLICATIONSETTINGS_HPP
#define COM_EXAMPLE_CONFIG_MAPPER_APPLICATIONSETTINGS_HPP

#include "com/example/config/mapper/DeploymentProfile.hpp"

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::config::mapper {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief Application settings bound from configuration by the config mapper guide.
 *
 * ApplicationSettings.reflect.cpp maps each setter to a configuration key under
 * "app" (name, host, port, secure, profile, apiToken), with defaults for host
 * (localhost), port (8080), secure (false) and profile (DEV); name and apiToken
 * are required. The same annotations map the properties to JSON and XML, and
 * getApiToken() is marked secret so diagnostics mask it. Copies share one
 * state: a setter called through one handle is seen through every copy. Not
 * synchronized.
 *
 * @par Usage
 * @code
 * Properties properties;
 * properties.setProperty("app.name"_s, "Properties Service"_s);
 * properties.setProperty("app.apiToken"_s, "props-token"_s);
 * ApplicationSettings settings = Config::builder()
 *                                .source(PropertiesConfigSource(properties))
 *                                .load()
 *                                .bind<ApplicationSettings>();
 * settings.getName();   // "Properties Service"
 * settings.getPort();   // 8080, the declared default
 * @endcode
 *
 * @since SCPP1.0
 */
class ApplicationSettings : public DefaultObject {
public:

   /**
    * @brief Creates settings with every property at its type's default.
    *
    * The configuration defaults apply only when the object is bound.
    *
    * @par Usage
    * @code
    * ApplicationSettings settings;
    * settings.getPort();   // 0 until bound or set
    * @endcode
    */
   ApplicationSettings();

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~ApplicationSettings() override;

   /**
    * @brief Returns the service name, bound from app.name.
    *
    * @return the service name, bound from app.name
    */
   String getName() const;

   /**
    * @brief Sets the service name, bound from app.name.
    *
    * @param value the new value
    */
   void setName(const String& value);

   /**
    * @brief Returns the host name, bound from app.host.
    *
    * @return the host name, bound from app.host
    */
   String getHost() const;

   /**
    * @brief Sets the host name, bound from app.host.
    *
    * @param value the new value
    */
   void setHost(const String& value);

   /**
    * @brief Returns the port, bound from app.port.
    *
    * @return the port, bound from app.port
    */
   sint getPort() const;

   /**
    * @brief Sets the port, bound from app.port.
    *
    * @param value the new value
    */
   void setPort(sint value);

   /**
    * @brief Returns whether the service uses TLS, bound from app.secure.
    *
    * @return whether the service uses TLS, bound from app.secure
    */
   sbool isSecure() const;

   /**
    * @brief Sets whether the service uses TLS, bound from app.secure.
    *
    * @param value the new value
    */
   void setSecure(sbool value);

   /**
    * @brief Returns the deployment profile, bound from app.profile.
    *
    * @return the deployment profile, bound from app.profile
    */
   DeploymentProfile getProfile() const;

   /**
    * @brief Sets the deployment profile, bound from app.profile.
    *
    * @param value the new value
    */
   void setProfile(DeploymentProfile value);

   /**
    * @brief Returns the secret API token, bound from app.apiToken.
    *
    * @return the secret API token, bound from app.apiToken
    */
   String getApiToken() const;

   /**
    * @brief Sets the secret API token, bound from app.apiToken.
    *
    * @param value the new value
    */
   void setApiToken(const String& value);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::config::mapper

#endif // COM_EXAMPLE_CONFIG_MAPPER_APPLICATIONSETTINGS_HPP
