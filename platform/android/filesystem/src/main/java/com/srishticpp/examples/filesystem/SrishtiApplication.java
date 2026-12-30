// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

package com.srishticpp.examples.filesystem;

import android.app.Application;

/**
 * Hands the app's private directories to Srishti before anything else runs.
 *
 * <p>An Android process has no usable HOME or TMPDIR: Srishti's temp-file APIs
 * would otherwise aim at /tmp, which an app cannot write. The native
 * side sets both, and the matching Srishti system properties, exactly once.
 * Application.onCreate is the right place: it runs on the main thread before
 * any Activity, Service or worker the app starts, and setenv is not safe to
 * call while another thread reads the environment.
 */
public final class SrishtiApplication extends Application {
    static {
        System.loadLibrary("srishtifilesystem");
    }

    /** Implemented in src/main/cpp/filesystem_jni.cpp. */
    static native void installAppDirectories(String filesDir, String cacheDir);

    @Override
    public void onCreate() {
        super.onCreate();
        // getFilesDir(): private, persistent, included in backups unless the
        // manifest opts out. getCacheDir(): private, and the system may clear
        // it when storage runs low -- the right home for temporary files.
        installAppDirectories(getFilesDir().getAbsolutePath(),
                              getCacheDir().getAbsolutePath());
    }
}
