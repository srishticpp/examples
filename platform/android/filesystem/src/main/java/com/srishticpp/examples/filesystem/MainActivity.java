// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

package com.srishticpp.examples.filesystem;

import android.app.Activity;
import android.os.Bundle;
import android.util.Log;

/** Shows what Srishti's file APIs do inside the app sandbox. */
public final class MainActivity extends Activity {
    private static final String TAG = "SrishtiFiles";

    /**
     * Implemented in src/main/cpp/filesystem_jni.cpp. File I/O is quick here,
     * but real work belongs on a background thread, as networking/ shows.
     */
    private static native String[] exerciseSandbox();

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        ResultsScreen screen = new ResultsScreen(this, "Srishti Files",
                                                 "The app sandbox through Srishti's io module");
        setContentView(screen.view());
        try {
            String[] rows = exerciseSandbox();
            screen.setRows(rows);
            for (String row : rows) {
                Log.i(TAG, row.replace('\t', ' '));
            }
        } catch (RuntimeException e) {
            Log.w(TAG, "file access failed", e);
            screen.append("fail\tSrishti file access failed\t" + e.getMessage());
        }
    }
}
