/*
 * Copyright (C) 2026 The LineageOS Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

package org.cyanogenmod.hardware;

import android.util.Slog;

/** MT6797 post-composition CCORR; never asks SurfaceFlinger to use GLES. */
public final class DisplayColorCalibration {
    private static final String TAG = "NikelLiveDisplay";
    private static final int MAX = 1024;
    private static final int[] current = { MAX, MAX, MAX };
    private static final boolean available;
    static {
        boolean loaded = false;
        try {
            System.loadLibrary("jni_livedisplay_nikel");
            loaded = nativeIsSupported();
        } catch (UnsatisfiedLinkError e) {
            Slog.e(TAG, "CCORR backend unavailable", e);
        }
        available = loaded;
    }
    private static native boolean nativeIsSupported();
    private static native boolean nativeSetColors(int r, int g, int b);
    public static boolean isSupported() { return available; }
    public static boolean useGPUMode() { return false; }
    public static int getMaxValue() { return MAX; }
    public static int getMinValue() { return 8; }
    public static int getDefValue() { return MAX; }
    public static synchronized String getCurColors() {
        return current[0] + " " + current[1] + " " + current[2];
    }
    public static synchronized boolean setColors(String colors) {
        if (!available || colors == null) return false;
        String[] parts = colors.trim().split("\\s+");
        if (parts.length != 3) return false;
        int[] rgb = new int[3];
        try {
            for (int i = 0; i < 3; i++) {
                rgb[i] = Integer.parseInt(parts[i]);
                rgb[i] = Math.max(getMinValue(), Math.min(MAX, rgb[i]));
            }
        } catch (NumberFormatException e) { return false; }
        if (!nativeSetColors(rgb[0], rgb[1], rgb[2])) return false;
        System.arraycopy(rgb, 0, current, 0, 3);
        return true;
    }
}
