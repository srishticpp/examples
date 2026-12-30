// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

package com.srishticpp.examples.nativeintegration;

import android.app.Activity;
import android.os.Bundle;
import android.util.Log;

/** Drives each JNI integration pattern once and shows what came back. */
public final class MainActivity extends Activity {
    private static final String TAG = "SrishtiJni";

    private ResultsScreen screen;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        screen = new ResultsScreen(this, "Srishti JNI",
                                   "Text, exceptions and threads across the JNI boundary");
        setContentView(screen.view());

        // 1. Text both ways, including an emoji outside the BMP that JNI's
        //    modified UTF-8 would have mangled.
        show("section", "Text across the boundary", "");
        show("ok", "describe(\"  Grüße aus Pune 👋  \")", TextTools.describe("  Grüße aus Pune 👋  "));

        // 2. A Srishti exception arriving as a Java exception.
        show("section", "Exceptions", "");
        try {
            TextTools.parseQuantity("twelve");
            show("fail", "parseQuantity(\"twelve\")", "returned instead of throwing");
        } catch (IllegalArgumentException e) {
            show("ok", "parseQuantity(\"twelve\") threw " + e.getClass().getSimpleName(),
                 e.getMessage());
        }
        show("ok", "parseQuantity(\"12\")", String.valueOf(TextTools.parseQuantity("12")));

        // 3. The crash handler Srishti installs when its library loads.
        show("section", "Process", "");
        show("row", "Srishti crash handler", TextTools.crashHandlerEnabled() ? "installed" : "disabled");
        show("row", "System::out", "routed to logcat, tag Srishti");

        // 4. Callbacks from a native thread. The listener runs on that thread,
        //    so it posts to the main thread before touching the screen.
        show("section", "Callbacks from a Srishti thread", "");
        TextTools.countDown(3, new TextTools.TickListener() {
            @Override
            public void onTick(int remaining, String message) {
                runOnUiThread(() -> show("row", "Tick " + remaining, message));
            }

            @Override
            public void onDone() {
                runOnUiThread(() -> show("ok", "Countdown", "finished on the Srishti thread"));
            }
        });
    }

    private void show(String kind, String label, String value) {
        Log.i(TAG, label + " " + value);
        screen.append(kind + "\t" + label + "\t" + value);
    }
}
