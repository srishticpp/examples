// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

package com.srishticpp.examples.networking;

import android.app.Activity;
import android.os.Bundle;
import android.util.Log;
import java.io.IOException;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

/**
 * An HTTPS request made by Srishti's HttpClient, off the main thread.
 *
 * <p>Srishti's client blocks the thread that calls it. Android does not stop
 * native code from blocking the main thread the way StrictMode stops Java
 * networking -- the app just freezes and, after five seconds, is killed with
 * "Application Not Responding". So the call runs on a worker, and only the
 * finished rows are handed back to the main thread.
 */
public final class MainActivity extends Activity {
    private static final String TAG = "SrishtiNetworking";
    private static final String URL = "https://example.com/";

    static {
        System.loadLibrary("srishtinetworking");
    }

    /**
     * Implemented in src/main/cpp/networking_jni.cpp. Blocks for the whole
     * request.
     *
     * @throws IOException when the request fails, with Srishti's message
     */
    private static native String[] fetchRows(String url) throws IOException;

    private final ExecutorService network = Executors.newSingleThreadExecutor();
    private ResultsScreen screen;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        screen = new ResultsScreen(this, "Srishti Networking",
                                   "An HTTPS request with Srishti's httpclient module");
        setContentView(screen.view());
        screen.append("note\t\tFetching " + URL + " ...");

        network.execute(() -> {
            String[] rows;
            try {
                rows = fetchRows(URL);
            } catch (IOException e) {
                Log.w(TAG, "request failed", e);
                rows = new String[] {"fail\tRequest failed\t" + e.getMessage()};
            }
            for (String row : rows) {
                Log.i(TAG, row.replace('\t', ' '));
            }
            final String[] shown = rows;
            runOnUiThread(() -> screen.setRows(shown));
        });
    }

    @Override
    protected void onDestroy() {
        // A request still in flight finishes on its worker; nothing new starts.
        network.shutdown();
        super.onDestroy();
    }
}
