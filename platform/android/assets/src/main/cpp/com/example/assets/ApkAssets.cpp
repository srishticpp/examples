// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/assets/ApkAssets.hpp"

#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/IOException.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include <cstddef>   // srishti-validation-ignore SC003   // the fixed-width and size types this file spells natively; no core header carries the C headers any more

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;

namespace com::example::assets {

namespace {

// Closes the asset however the read below leaves the function.
class OpenAsset final {
public:
   OpenAsset(AAssetManager *manager, const String& path)
      : mAsset(AAssetManager_open(manager, StringBuilder().append(path).toCString(), AASSET_MODE_BUFFER)) {
      if (mAsset == null) {
         throw IOException(String::format("Asset not found in the APK [path=\"{}\"]"_s, path));
      }
   }

   ~OpenAsset() {
      AAsset_close(mAsset);
   }

   OpenAsset(const OpenAsset&)            = delete;
   OpenAsset& operator=(const OpenAsset&) = delete;

   AAsset *get() const {
      return(mAsset);
   }

private:
   AAsset *mAsset;
};
} // namespace

ApkAssets::ApkAssets(AAssetManager *manager) : mManager(manager) {
}

Array<subyte> ApkAssets::readBytes(const String& assetPath) const {
   const OpenAsset asset(mManager, assetPath);
   const sint      length = static_cast<sint>(AAsset_getLength64(asset.get()));
   Array<subyte>   bytes  = Array<subyte>::filled(length, subyte());
   sint            filled = 0_si;

   while (filled < length) {
      const sint read = AAsset_read(asset.get(), bytes.begin() + filled,
                                    static_cast<size_t>(length - filled));
      if (read <= 0_si) {
         throw IOException(String::format(
                              "Short read of APK asset [path=\"{}\", read={}, expected={}]"_s,
                              assetPath, filled, length));
      }
      filled += read;
   }
   return(bytes);
}

File ApkAssets::extractTo(const String& assetPath, const File& target) const {
   if (!Files::exists(target)) {
      Files::write(target, readBytes(assetPath));
   }
   return(target);
}
} // namespace com::example::assets
