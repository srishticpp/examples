// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// APK assets as Srishti values. The only Android-specific code in the example
// apart from the JNI function itself.
#pragma once

#ifndef COM_EXAMPLE_ASSETS_APKASSETS_HPP
#define COM_EXAMPLE_ASSETS_APKASSETS_HPP

#include <android/asset_manager.h>

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::assets {

class ApkAssets final {
public:
  // `manager` comes from AAssetManager_fromJava and is valid while the Java
  // AssetManager it wraps is reachable.
  explicit ApkAssets(AAssetManager *manager);

  // The whole asset, e.g. "catalog/stations.csv" (relative to src/main/assets,
  // no leading slash). Throws IOException when it is not packaged.
  com::srishticpp::lang::Array<com::srishticpp::lang::subyte> readBytes(
    const com::srishticpp::lang::String& assetPath) const;

  // The asset copied to `target`, for code that needs a real path -- a
  // Srishti API taking a File, or a third-party library opening a file name.
  // Copies only when `target` is missing, so a later launch reuses it; an app
  // that updates its assets should version the file name.
  com::srishticpp::io::File extractTo(const com::srishticpp::lang::String& assetPath,
                                      const com::srishticpp::io::File& target) const;

private:
  AAssetManager *mManager;
};

} // namespace com::example::assets

#endif // COM_EXAMPLE_ASSETS_APKASSETS_HPP
