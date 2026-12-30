// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

package com.srishticpp.examples.nativeintegration;

/**
 * The Java face of the native library. Each method is bound in JNI_OnLoad with
 * RegisterNatives (src/main/cpp/native_integration_jni.cpp) rather than found
 * by its mangled Java_... symbol name.
 */
public final class TextTools {
    static {
        System.loadLibrary("srishtinativeintegration");
    }

    /** Called from a thread Srishti starts, not from the main thread. */
    public interface TickListener {
        void onTick(int remaining, String message);

        void onDone();
    }

    private TextTools() {
    }

    /** Any Unicode in, any Unicode out -- including characters beyond the BMP. */
    public static native String describe(String text);

    /**
     * @throws IllegalArgumentException when the text is not a positive whole
     *         number: Srishti's exception, re-raised as the matching Java type
     */
    public static native int parseQuantity(String text);

    /** Returns at once; the listener hears from a Srishti Thread. */
    public static native void countDown(int from, TickListener listener);

    /** Whether Srishti's crash handler is installed in this process. */
    public static native boolean crashHandlerEnabled();
}
