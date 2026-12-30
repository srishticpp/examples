/*
 * Config mapper guide settings class implementation.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/config/mapper/ApplicationSettings.hpp"

namespace com::example::config::mapper {

struct ApplicationSettings::Data {
   String            dName;
   String            dHost;
   sint              dPort    = 0_si;
   sbool             dSecure  = false;
   DeploymentProfile dProfile = DeploymentProfile::DEV;
   String            dApiToken;
};

ApplicationSettings::ApplicationSettings()
   : mData(SafePointer<Data>::create()) {
}

ApplicationSettings::~ApplicationSettings() = default;

String ApplicationSettings::getName() const {
   return(mData->dName);
}

void ApplicationSettings::setName(const String& value) {
   mData->dName = value;
}

String ApplicationSettings::getHost() const {
   return(mData->dHost);
}

void ApplicationSettings::setHost(const String& value) {
   mData->dHost = value;
}

sint ApplicationSettings::getPort() const {
   return(mData->dPort);
}

void ApplicationSettings::setPort(sint value) {
   mData->dPort = value;
}

sbool ApplicationSettings::isSecure() const {
   return(mData->dSecure);
}

void ApplicationSettings::setSecure(sbool value) {
   mData->dSecure = value;
}

DeploymentProfile ApplicationSettings::getProfile() const {
   return(mData->dProfile);
}

void ApplicationSettings::setProfile(DeploymentProfile value) {
   mData->dProfile = value;
}

String ApplicationSettings::getApiToken() const {
   return(mData->dApiToken);
}

void ApplicationSettings::setApiToken(const String& value) {
   mData->dApiToken = value;
}
} // namespace com::example::config::mapper
