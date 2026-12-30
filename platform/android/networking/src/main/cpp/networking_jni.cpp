// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The JNI boundary for the networking example. It runs on the Java worker
// thread that called it -- a thread the JVM already knows, so no attach is
// needed (native-integration/ covers threads that Srishti itself starts).
#include <jni.h>

#include "com/example/networking/PageProbe.hpp"

#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/Exceptions.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"

using namespace com::srishticpp::lang;
using com::example::networking::PageProbe;

namespace {

// A page title can be any Unicode, and NewStringUTF takes JNI's modified
// UTF-8, not UTF-8. A Java String is UTF-16, so hand it UTF-16 directly; every
// Android ABI is little-endian.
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

} // namespace

extern "C" JNIEXPORT jobjectArray JNICALL
Java_com_srishticpp_examples_networking_MainActivity_fetchRows(JNIEnv *env, jclass, jstring url) {
  try {
    const String target = fromJava(env, url);

    return toJavaArray(env, PageProbe::fetch(target));
  } catch (...) {
    if (!env->ExceptionCheck()) {
      // Every client failure -- DNS, connect, TLS, timeout -- surfaces to Java
      // as the checked IOException the native method declares.
      const Throwable failure = Exceptions::current();
      env->ThrowNew(env->FindClass("java/io/IOException"),
                    StringBuilder().append(failure.toString()).toCString());
    }
    return null;
  }
}
