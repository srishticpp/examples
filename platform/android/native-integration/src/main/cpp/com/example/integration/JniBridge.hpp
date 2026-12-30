// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The conversions every Srishti JNI function needs: text in both directions,
// and Srishti exceptions into Java exceptions.
#pragma once

#ifndef COM_EXAMPLE_INTEGRATION_JNIBRIDGE_HPP
#define COM_EXAMPLE_INTEGRATION_JNIBRIDGE_HPP

#include <jni.h>

#include "com/srishticpp/lang/String.hpp"

namespace com::example::integration {

class JniBridge final {
public:
  // A Java String as a Srishti String, exactly. Java strings are UTF-16 and
  // Srishti strings are UTF-8; the UTF-16 JNI functions and Srishti's UTF-16
  // constructor convert every character, including those outside the Basic
  // Multilingual Plane. (GetStringUTFChars does not: it returns JNI's
  // "modified UTF-8", which encodes an emoji as two 3-byte surrogates that
  // real UTF-8 decoders reject.) A null jstring gives a null String.
  static com::srishticpp::lang::String toSrishti(JNIEnv *env, jstring text);

  // A Srishti String as a new Java String, exactly, by the same route back.
  // Returns null with OutOfMemoryError pending if the JVM cannot allocate it.
  static jstring toJava(JNIEnv *env, const com::srishticpp::lang::String& text);

  // Call ONLY from inside a catch handler. Raises the in-flight C++ exception
  // in the JVM as the closest Java type:
  //   IllegalArgumentException  -> java.lang.IllegalArgumentException
  //   IllegalStateException     -> java.lang.IllegalStateException
  //   UnsupportedOperationException -> java.lang.UnsupportedOperationException
  //   IOException               -> java.io.IOException
  //   any other exception       -> java.lang.RuntimeException
  // The native function must then return promptly: a pending Java exception
  // allows only cleanup JNI calls. Leaves an already pending one alone.
  static void throwToJava(JNIEnv *env) noexcept;

private:
  JniBridge() = delete;
};

} // namespace com::example::integration

#endif // COM_EXAMPLE_INTEGRATION_JNIBRIDGE_HPP
