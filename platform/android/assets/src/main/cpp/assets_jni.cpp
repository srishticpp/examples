// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The JNI boundary for the assets example.
#include <jni.h>

#include <android/asset_manager_jni.h>

#include "com/example/assets/ApkAssets.hpp"
#include "com/example/assets/StationCatalog.hpp"

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Exceptions.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/Throwable.hpp"

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using com::example::assets::ApkAssets;
using com::example::assets::StationCatalog;

namespace {

String fromJava(JNIEnv *env, jstring text) {
  const jsize units = env->GetStringLength(text);
  const jchar *chars = env->GetStringChars(text, null);
  if (chars == null) {
    throw IllegalStateException("GetStringChars failed"_s);
  }
  // jchar and suc16char are both 16-bit code units.
  const String result(reinterpret_cast<const suc16char *>(chars), static_cast<sint>(units));
  env->ReleaseStringChars(text, chars);
  return result;
}

// The report holds "München", and a Java String is UTF-16: hand the JVM UTF-16
// rather than NewStringUTF's modified UTF-8. Every Android ABI is
// little-endian, so UTF-16LE bytes are jchar units.
jstring toJava(JNIEnv *env, const String& text) {
  const Array<subyte> utf16 = text.getBytes(Charset::UTF_16LE);
  return env->NewString(reinterpret_cast<const jchar *>(utf16.begin()), utf16.length() / 2_si);
}

jobjectArray toJavaArray(JNIEnv *env, const Array<String>& values) {
  jobjectArray result = env->NewObjectArray(values.length(), env->FindClass("java/lang/String"), null);
  if (result == null) {
    return null;
  }
  for (sint i = 0_si; i < values.length(); ++i) {
    jstring value = toJava(env, values[i]);
    env->SetObjectArrayElement(result, i, value);
    env->DeleteLocalRef(value);
  }
  return result;
}

} // namespace

extern "C" JNIEXPORT jobjectArray JNICALL
Java_com_srishticpp_examples_assets_MainActivity_readCatalog(JNIEnv *env, jclass,
                                                             jobject assetManager,
                                                             jstring filesDir) {
  try {
    const File appFiles{fromJava(env, filesDir)};
    const ApkAssets apk(AAssetManager_fromJava(env, assetManager));
    DynamicArray<String> rows;

    // 1. Straight from the APK: bytes in memory, no file involved. Best for
    //    anything read whole -- configuration, templates, small data sets.
    rows.add("section\tRead in memory with AAssetManager\t"_s);
    const String text(apk.readBytes("catalog/stations.csv"_s));
    for (const String& row : StationCatalog::rows(text)) {
      rows.add(row);
    }

    // 2. Extracted once to private storage, then used through its path like
    //    any other file. Needed when an API takes a File, or for data too large
    //    to hold in memory at once.
    const File extracted = apk.extractTo("catalog/stations.csv"_s, File(appFiles, "stations.csv"_s));
    rows.add("section\tExtracted for Srishti's File APIs\t"_s);
    rows.add(String::format("ok\tFiles::readAllLines\t{} lines"_s,
                            Files::readAllLines(extracted).length()));
    rows.add(String::format("row\tExtracted to\t{}"_s, extracted.getPath()));
    rows.add("note\t\tAssets live inside the APK and have no path on the device, "
             "so Srishti's File APIs cannot open one directly."_s);
    return toJavaArray(env, rows.toArray());
  } catch (...) {
    if (!env->ExceptionCheck()) {
      const Throwable failure = Exceptions::current();
      env->ThrowNew(env->FindClass("java/lang/RuntimeException"),
                    StringBuilder().append(failure.toString()).toCString());
    }
    return null;
  }
}
