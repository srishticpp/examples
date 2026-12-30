// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

package com.srishticpp.examples.assets;

import android.app.Activity;
import android.content.res.AssetManager;
import android.os.Bundle;
import android.util.Log;

/**
 * Reads a file packaged under src/main/assets from Srishti C++ code.
 *
 * <p>Assets live inside the APK, usually compressed. They have no path on the
 * device's filesystem, so Srishti's File and Files APIs cannot open them. The
 * native side shows the two ways through: read the bytes with the NDK's
 * AAssetManager, or copy the asset to a real file once and use it by path.
 */
public final class MainActivity extends Activity {
    private static final String TAG = "SrishtiAssets";

    static {
        System.loadLibrary("srishtiassets");
    }

    /**
     * Implemented in src/main/cpp/assets_jni.cpp. The AssetManager must stay
     * referenced from Java for as long as native code uses it; an Activity's
     * getAssets() is.
     */
    private static native String[] readCatalog(AssetManager assets, String filesDir);

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        ResultsScreen screen = new ResultsScreen(this, "Srishti Assets",
                                                 "Reading APK assets from Srishti C++");
        setContentView(screen.view());
        try {
            String[] rows = readCatalog(getAssets(), getFilesDir().getAbsolutePath());
            screen.setRows(rows);
            for (String row : rows) {
                Log.i(TAG, row.replace('\t', ' '));
            }
        } catch (RuntimeException e) {
            Log.w(TAG, "reading the asset failed", e);
            screen.append("fail\tReading the asset failed\t" + e.getMessage());
        }
    }
}
