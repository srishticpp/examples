/*
 * Config mapper guide deployment profile enum.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_CONFIG_MAPPER_DEPLOYMENTPROFILE_HPP
#define COM_EXAMPLE_CONFIG_MAPPER_DEPLOYMENTPROFILE_HPP

namespace com::example::config::mapper {

/**
 * @brief The deployment stage an ApplicationSettings object is configured for.
 *
 * DeploymentProfile.reflect.cpp registers the constants so the configuration,
 * JSON and XML mappers bind them by name.
 *
 * @par Usage
 * @code
 * ApplicationSettings settings;
 * settings.setProfile(DeploymentProfile::STAGE);
 * settings.getProfile() == DeploymentProfile::STAGE;   // true
 * @endcode
 *
 * @since SCPP1.0
 */
enum class DeploymentProfile {
   /// Local development.
   DEV,
   /// Pre-production staging.
   STAGE,
   /// Production.
   PROD
};
} // namespace com::example::config::mapper

#endif // COM_EXAMPLE_CONFIG_MAPPER_DEPLOYMENTPROFILE_HPP
