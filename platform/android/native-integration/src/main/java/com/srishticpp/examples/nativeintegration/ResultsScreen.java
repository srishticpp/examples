// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

package com.srishticpp.examples.nativeintegration;

import android.app.Activity;
import android.graphics.Color;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.graphics.Insets;
import android.os.Build;
import android.util.TypedValue;
import android.view.View;
import android.view.WindowInsets;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;

/**
 * The screen every example in this directory draws its results on: a title, a
 * subtitle, then rows grouped into sections.
 *
 * <p>The native side returns one string per row, tab-separated, so the C++
 * stays about Srishti and this stays about Android:
 *
 * <pre>
 *   section&#9;Application Support&#9;
 *   row&#9;launches.log&#9;4 launches
 *   ok&#9;HTTP status&#9;200
 *   fail&#9;Request&#9;connect timed out
 *   note&#9;&#9;free text
 * </pre>
 *
 * <p>It is built in code rather than from XML layouts so each example directory
 * stays a handful of files that can be copied out and built on its own.
 */
final class ResultsScreen {
    private static final int BACKGROUND = Color.parseColor("#F4F5F7");
    private static final int CARD = Color.WHITE;
    private static final int TITLE = Color.parseColor("#14161A");
    private static final int LABEL = Color.parseColor("#5B6470");
    private static final int VALUE = Color.parseColor("#14161A");
    private static final int OK = Color.parseColor("#0F7B3F");
    private static final int FAIL = Color.parseColor("#B3261E");
    private static final int RULE = Color.parseColor("#E3E6EA");

    private final Activity activity;
    private final LinearLayout column;
    private final LinearLayout rows;
    private final ScrollView view;

    ResultsScreen(Activity activity, String title, String subtitle) {
        this.activity = activity;
        column = verticalLayout();
        column.setPadding(dp(20), dp(16), dp(20), dp(24));

        column.addView(text(title, 26, TITLE, Typeface.DEFAULT_BOLD, false));
        column.addView(text(subtitle, 14, LABEL, Typeface.DEFAULT, false));

        rows = verticalLayout();
        GradientDrawable card = new GradientDrawable();
        card.setColor(CARD);
        card.setCornerRadius(dp(14));
        rows.setBackground(card);
        rows.setPadding(dp(16), dp(4), dp(16), dp(4));
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, LinearLayout.LayoutParams.WRAP_CONTENT);
        params.topMargin = dp(16);
        rows.setLayoutParams(params);
        column.addView(rows);

        view = new ScrollView(activity);
        view.setBackgroundColor(BACKGROUND);
        view.addView(column);
        padForSystemBars(view);
    }

    /** The view to hand to Activity.setContentView. */
    View view() {
        return view;
    }

    /** Replaces the rows with `encoded`, as returned by the native side. */
    void setRows(String[] encoded) {
        rows.removeAllViews();
        for (String row : encoded) {
            append(row);
        }
    }

    /** Adds one row; may be called as results arrive. */
    void append(String encoded) {
        String[] parts = encoded.split("\t", -1);
        String kind = parts.length > 0 ? parts[0] : "note";
        String label = parts.length > 1 ? parts[1] : "";
        String value = parts.length > 2 ? parts[2] : "";

        if ("section".equals(kind)) {
            TextView header = text(label.toUpperCase(), 12, LABEL, Typeface.DEFAULT_BOLD, false);
            header.setLetterSpacing(0.08f);
            header.setPadding(0, rows.getChildCount() == 0 ? dp(12) : dp(20), 0, dp(6));
            rows.addView(header);
            return;
        }
        if ("note".equals(kind)) {
            TextView note = text(value.isEmpty() ? label : value, 13, LABEL, Typeface.DEFAULT, false);
            note.setPadding(0, dp(6), 0, dp(10));
            rows.addView(note);
            return;
        }
        if (rows.getChildCount() > 0) {
            rows.addView(rule());
        }
        LinearLayout line = verticalLayout();
        line.setPadding(0, dp(10), 0, dp(10));
        if (!label.isEmpty()) {
            line.addView(text(label, 13, LABEL, Typeface.DEFAULT, false));
        }
        int colour = "ok".equals(kind) ? OK : "fail".equals(kind) ? FAIL : VALUE;
        // A path or a URL reads better monospaced, and wraps without hyphens.
        boolean fixedWidth = value.startsWith("/") || value.contains("://");
        line.addView(text(value, 15, colour, Typeface.DEFAULT, fixedWidth));
        rows.addView(line);
    }

    private LinearLayout verticalLayout() {
        LinearLayout layout = new LinearLayout(activity);
        layout.setOrientation(LinearLayout.VERTICAL);
        return layout;
    }

    private TextView text(String content, int sizeSp, int colour, Typeface face, boolean fixedWidth) {
        TextView view = new TextView(activity);
        view.setText(content);
        view.setTextSize(TypedValue.COMPLEX_UNIT_SP, sizeSp);
        view.setTextColor(colour);
        view.setTypeface(fixedWidth ? Typeface.MONOSPACE : face);
        view.setTextIsSelectable(true);
        return view;
    }

    private View rule() {
        View line = new View(activity);
        line.setBackgroundColor(RULE);
        line.setLayoutParams(new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, Math.max(1, dp(1) / 2)));
        return line;
    }

    private int dp(int units) {
        return Math.round(units * activity.getResources().getDisplayMetrics().density);
    }

    /**
     * Keeps the content clear of the status and navigation bars. An app that
     * targets API 35 or later is drawn edge to edge on Android 15 and later.
     */
    @SuppressWarnings("deprecation")  // getSystemWindowInset*: the only form before API 30
    private static void padForSystemBars(View view) {
        view.setOnApplyWindowInsetsListener((v, insets) -> {
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
                Insets bars = insets.getInsets(WindowInsets.Type.systemBars());
                v.setPadding(0, bars.top, 0, bars.bottom);
            } else {
                v.setPadding(0, insets.getSystemWindowInsetTop(), 0, insets.getSystemWindowInsetBottom());
            }
            return insets;
        });
    }
}
