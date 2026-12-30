// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The JNI boundary: the only file that sees jni.h.
//
// Two rules every Srishti JNI function follows, shown at their smallest here
// (native-integration/ covers them in depth):
//   1. No C++ exception crosses into the JVM. A Srishti Throwable escaping a
//      JNI function terminates the process; catch everything and raise a Java
//      exception instead.
//   2. Text crosses as UTF-16, the encoding a Java String already uses. JNI's
//      GetStringUTFChars and NewStringUTF speak modified UTF-8, which mangles
//      characters outside the Basic Multilingual Plane, such as emoji.
#include <jni.h>

#include "com/example/hello/Greeting.hpp"

#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/Exceptions.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/Throwable.hpp"

using namespace com::srishticpp::lang;
using com::example::hello::Greeting;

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
  // Every Android ABI is little-endian, so UTF-16LE bytes are jchar units.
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
    // Local references are freed when the function returns, but a loop over a
    // long array can exhaust the frame's table first.
    env->DeleteLocalRef(value);
  }
  return result;
}

} // namespace

extern "C" JNIEXPORT jobjectArray JNICALL
Java_com_srishticpp_examples_hello_MainActivity_greetingRows(JNIEnv *env, jclass, jstring deviceAbi) {
  try {
    return toJavaArray(env, Greeting::rows(fromJava(env, deviceAbi)));
  } catch (...) {
    if (!env->ExceptionCheck()) {
      const Throwable failure = Exceptions::current();
      env->ThrowNew(env->FindClass("java/lang/RuntimeException"),
                    StringBuilder().append(failure.toString()).toCString());
    }
    return null;
  }
}
