// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

package com.srishticpp.examples.hello;

import android.app.Activity;
import android.os.Build;
import android.os.Bundle;
import android.util.Log;

/**
 * The smallest Android application that runs Srishti C++ code: one Activity,
 * one native method, one screen of results.
 */
public final class MainActivity extends Activity {
    private static final String TAG = "HelloSrishti";

    static {
        // libhellosrishti.so is the app's own native library. The Srishti
        // archives are linked INTO it statically, so there is no separate
        // Srishti .so to load.
        System.loadLibrary("hellosrishti");
    }

    /**
     * Implemented in src/main/cpp/hello_jni.cpp. One row per line of the
     * screen, in the format ResultsScreen draws.
     */
    private static native String[] greetingRows(String deviceAbi);

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        ResultsScreen screen = new ResultsScreen(this, "Hello Srishti",
                                                 "Srishti C++ called from an Android app");
        setContentView(screen.view());

        // The device's preferred ABI. The native side reports the ABI its
        // library was compiled for.
        String[] rows = greetingRows(Build.SUPPORTED_ABIS[0]);
        screen.setRows(rows);
        for (String row : rows) {
            Log.i(TAG, row.replace('\t', ' '));
        }
    }
}
