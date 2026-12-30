// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// JNI_OnLoad, explicit registration, and callbacks from a Srishti Thread.
#include <jni.h>

#include "com/example/integration/JniBridge.hpp"
#include "com/example/integration/LogcatOutput.hpp"
#include "com/example/integration/TextService.hpp"

#include "com/srishticpp/lang/Exceptions.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Runtime.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using namespace com::srishticpp::lang;
using com::example::integration::JniBridge;
using com::example::integration::LogcatOutput;
using com::example::integration::TextService;

namespace {

// Saved in JNI_OnLoad. The JavaVM is process-wide and valid for the life of
// the process; a JNIEnv is per thread and must never be stored or shared.
JavaVM *gVm = null;

jstring describe(JNIEnv *env, jclass, jstring text) {
  try {
    return JniBridge::toJava(env, TextService::describe(JniBridge::toSrishti(env, text)));
  } catch (...) {
    JniBridge::throwToJava(env);
    return null;
  }
}

jint parseQuantity(JNIEnv *env, jclass, jstring text) {
  try {
    return TextService::parseQuantity(JniBridge::toSrishti(env, text));
  } catch (...) {
    JniBridge::throwToJava(env);
    return 0;
  }
}

jboolean crashHandlerEnabled(JNIEnv *, jclass) {
  return Runtime::getRuntime().isCrashStackTraceEnabled() ? JNI_TRUE : JNI_FALSE;
}

// Attaches the current (Srishti-started) thread to the JVM for as long as it
// is in scope. A thread the JVM did not create has no JNIEnv until it attaches,
// and one that exits while still attached aborts the process.
class AttachedThread final {
public:
  AttachedThread() : mEnv(null) {
    JavaVMAttachArgs args{JNI_VERSION_1_6, "SrishtiCountdown", null};
    if (gVm->AttachCurrentThread(&mEnv, &args) != JNI_OK) {
      throw IllegalStateException("AttachCurrentThread failed"_s);
    }
  }

  ~AttachedThread() {
    gVm->DetachCurrentThread();
  }

  AttachedThread(const AttachedThread&) = delete;
  AttachedThread& operator=(const AttachedThread&) = delete;

  JNIEnv *env() const {
    return mEnv;
  }

private:
  JNIEnv *mEnv;
};

void countDown(JNIEnv *env, jclass, jint from, jobject listener) {
  try {
    // A local reference dies when this native method returns; the thread
    // outlives it, so it holds a global reference and deletes it at the end.
    jobject listenerRef = env->NewGlobalRef(listener);
    SafePointer<Thread> worker = Thread::of([listenerRef, from]() {
      AttachedThread attached;
      JNIEnv *threadEnv = attached.env();
      try {
        // Method IDs resolved through this thread's own env. Looking up a
        // CLASS by name here would use the system class loader, which cannot
        // see app classes -- going through the object avoids that.
        jclass listenerClass = threadEnv->GetObjectClass(listenerRef);
        jmethodID onTick = threadEnv->GetMethodID(listenerClass, "onTick", "(ILjava/lang/String;)V");
        jmethodID onDone = threadEnv->GetMethodID(listenerClass, "onDone", "()V");
        for (sint remaining = from; remaining > 0_si; --remaining) {
          const String message = String::format("tick {} from Srishti thread \"{}\""_s,
                                                remaining, Thread::currentThread().getName());
          System::out.println(message);  // appears in logcat through LogcatOutput
          jstring javaMessage = JniBridge::toJava(threadEnv, message);
          threadEnv->CallVoidMethod(listenerRef, onTick, static_cast<jint>(remaining), javaMessage);
          threadEnv->DeleteLocalRef(javaMessage);
          if (threadEnv->ExceptionCheck()) {
            // The listener threw. Nothing on this thread can catch a Java
            // exception: describe it to logcat and stop.
            threadEnv->ExceptionDescribe();
            threadEnv->ExceptionClear();
            break;
          }
          Thread::sleep(400_sl);
        }
        System::out.flush();
        threadEnv->CallVoidMethod(listenerRef, onDone);
        threadEnv->ExceptionClear();
        threadEnv->DeleteLocalRef(listenerClass);
      } catch (...) {
        // No C++ exception may leave a thread with the JVM attached either.
        System::err.println("countdown failed: "_s + Exceptions::current().toString());
        System::err.flush();
      }
      threadEnv->DeleteGlobalRef(listenerRef);
    }, "SrishtiCountdown"_s);
    worker->start();
    // Nobody joins it: the thread finishes on its own.
    worker->detach();
  } catch (...) {
    JniBridge::throwToJava(env);
  }
}

} // namespace

extern "C" JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *) {
  gVm = vm;
  JNIEnv *env = null;
  if (vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6) != JNI_OK) {
    return JNI_ERR;
  }

  // Everything below runs once, on the thread that called System.loadLibrary,
  // before any native method can be called: the place for process setup.
  try {
    LogcatOutput::install();
  } catch (...) {
    return JNI_ERR;
  }
  // Srishti installs a crash handler for SIGSEGV, SIGABRT and friends when the
  // library loads: it prints the native stack (to logcat, too) and exits. An
  // app that ships its own native crash reporter should turn it off here so
  // the reporter sees the signal:
  //
  //   Runtime::getRuntime().disableCrashStackTrace();

  // RegisterNatives instead of Java_<package>_<class>_<method> symbols: the
  // binding is checked once, at load, and the functions need not be exported.
  static const JNINativeMethod methods[] = {
    {"describe", "(Ljava/lang/String;)Ljava/lang/String;", reinterpret_cast<void *>(&describe)},
    {"parseQuantity", "(Ljava/lang/String;)I", reinterpret_cast<void *>(&parseQuantity)},
    {"countDown", "(ILcom/srishticpp/examples/nativeintegration/TextTools$TickListener;)V",
     reinterpret_cast<void *>(&countDown)},
    {"crashHandlerEnabled", "()Z", reinterpret_cast<void *>(&crashHandlerEnabled)},
  };
  // FindClass works here: JNI_OnLoad runs with the app's class loader.
  jclass textTools = env->FindClass("com/srishticpp/examples/nativeintegration/TextTools");
  if (textTools == null ||
      env->RegisterNatives(textTools, methods, sizeof(methods) / sizeof(methods[0])) != JNI_OK) {
    return JNI_ERR;
  }
  return JNI_VERSION_1_6;
}
