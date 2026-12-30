// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/integration/JniBridge.hpp"

#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/IllegalArgumentException.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/IOException.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/UnsupportedOperationException.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"

using namespace com::srishticpp::lang;

namespace com::example::integration {

String JniBridge::toSrishti(JNIEnv *env, jstring text) {
  if (text == null) {
    return String(null);
  }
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

jstring JniBridge::toJava(JNIEnv *env, const String& text) {
  if (text.isNull()) {
    return null;
  }
  // Every Android ABI is little-endian, so UTF-16LE bytes are jchar units.
  const Array<subyte> utf16 = text.getBytes(Charset::UTF_16LE);
  return env->NewString(reinterpret_cast<const jchar *>(utf16.begin()), utf16.length() / 2_si);
}

void JniBridge::throwToJava(JNIEnv *env) noexcept {
  if (env->ExceptionCheck()) {
    return;
  }
  String javaClass = "java/lang/RuntimeException"_s;
  String message = "native failure"_s;
  try {
    // Rethrow the in-flight exception to classify it by its C++ type.
    throw;
  } catch (const IllegalArgumentException& e) {  // NumberFormatException too
    javaClass = "java/lang/IllegalArgumentException"_s;
    message = e.getMessage();
  } catch (const IllegalStateException& e) {
    javaClass = "java/lang/IllegalStateException"_s;
    message = e.getMessage();
  } catch (const UnsupportedOperationException& e) {
    javaClass = "java/lang/UnsupportedOperationException"_s;
    message = e.getMessage();
  } catch (const IOException& e) {
    javaClass = "java/io/IOException"_s;
    message = e.getMessage();
  } catch (const Throwable& e) {
    message = e.toString();
  } catch (...) {
    // std::bad_alloc or a foreign exception: keep the generic message.
  }
  try {
    const jclass exceptionClass = env->FindClass(StringBuilder().append(javaClass).toCString());

    if (exceptionClass == null) {
      return;   // FindClass has already thrown NoClassDefFoundError.
    }
    // Not ThrowNew: it reads modified UTF-8, which is not Srishti's UTF-8 for
    // any character outside the BMP -- a message quoting user text such as an
    // emoji would arrive corrupted or be rejected. toJava hands Java the
    // UTF-16 it wants, and the (String) constructor takes it from there.
    const jmethodID constructor =
      env->GetMethodID(exceptionClass, "<init>", "(Ljava/lang/String;)V");
    const jstring javaMessage =
      constructor != null ? toJava(env, message.isNull() ? ""_s : message) : null;
    const jobject exception =
      javaMessage != null ? env->NewObject(exceptionClass, constructor, javaMessage) : null;

    if (exception != null) {
      env->Throw(static_cast<jthrowable>(exception));
      env->DeleteLocalRef(exception);
    } else {
      env->ThrowNew(exceptionClass, "native failure");
    }
    if (javaMessage != null) {
      env->DeleteLocalRef(javaMessage);
    }
    env->DeleteLocalRef(exceptionClass);
  } catch (...) {
    env->ThrowNew(env->FindClass("java/lang/RuntimeException"), "native failure");
  }
}

} // namespace com::example::integration
