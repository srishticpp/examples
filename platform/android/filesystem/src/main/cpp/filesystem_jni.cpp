// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The JNI boundary for the filesystem example. The directory paths come from
// Context.getFilesDir()/getCacheDir(): absolute, app-private and ASCII, so the
// JNI UTF functions carry them faithfully.
#include <jni.h>

#include "com/example/sandbox/AppDirectories.hpp"
#include "com/example/sandbox/SandboxJournal.hpp"

#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/Exceptions.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/Throwable.hpp"

using namespace com::srishticpp::lang;
using com::example::sandbox::AppDirectories;
using com::example::sandbox::SandboxJournal;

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

jstring toJava(JNIEnv *env, const String& text) {
  const Array<subyte> utf16 = text.getBytes(Charset::UTF_16LE);
  return env->NewString(reinterpret_cast<const jchar *>(utf16.begin()), utf16.length() / 2_si);
}

// A Srishti Array<String> as a Java String[].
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

// Called from a catch handler. A Java exception already pending (a failed
// GetStringUTFChars leaves OutOfMemoryError) is the one to report.
void throwToJava(JNIEnv *env) {
  if (env->ExceptionCheck()) {
    return;
  }
  const Throwable failure = Exceptions::current();
  env->ThrowNew(env->FindClass("java/lang/RuntimeException"),
                StringBuilder().append(failure.toString()).toCString());
}

} // namespace

extern "C" JNIEXPORT void JNICALL
Java_com_srishticpp_examples_filesystem_SrishtiApplication_installAppDirectories(
  JNIEnv *env, jclass, jstring filesDir, jstring cacheDir) {
  try {
    AppDirectories::install(fromJava(env, filesDir), fromJava(env, cacheDir));
  } catch (...) {
    throwToJava(env);
  }
}

extern "C" JNIEXPORT jobjectArray JNICALL
Java_com_srishticpp_examples_filesystem_MainActivity_exerciseSandbox(JNIEnv *env, jclass) {
  try {
    return toJavaArray(env, SandboxJournal::run(AppDirectories::files(), AppDirectories::cache()));
  } catch (...) {
    throwToJava(env);
    return null;
  }
}
