package com.nesg.aaos.overlay;

import android.animation.Animator;
import android.animation.AnimatorListenerAdapter;
import android.animation.TimeInterpolator;
import android.animation.ValueAnimator;
import android.util.Log;
import android.view.View;
import android.view.WindowManager;
import android.view.animation.PathInterpolator;

import java.util.WeakHashMap;

public final class SystemOverlaySlideAnimator {
    private static final long SHOW_MS = 360L, HIDE_MS = 280L;
    private static final TimeInterpolator SHOW = new PathInterpolator(0f, 0f, 0.2f, 1f);
    private static final TimeInterpolator HIDE = new PathInterpolator(0.4f, 0f, 1f, 1f);
    private static final WeakHashMap<View, State> STATES = new WeakHashMap<>();
    private static final class State {
        final int shownY, hiddenY;
        ValueAnimator animator;
        long id;
        State(int shownY, int hiddenY) { this.shownY = shownY; this.hiddenY = hiddenY; }
    }
    private SystemOverlaySlideAnimator() {}

    public static void prepareForAttach(View view, WindowManager.LayoutParams p, float distance) {
        State s = new State(p.y, p.y + Math.round(distance));
        STATES.put(view, s);
        view.setVisibility(View.VISIBLE);
        p.y = s.hiddenY;
        p.flags |= WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE;
    }
    public static void show(String tag, WindowManager wm, View view,
                            WindowManager.LayoutParams p, float distance) {
        State s = state(view, p, distance);
        view.setVisibility(View.VISIBLE);
        p.flags |= WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE;
        animate(tag, wm, view, p, s, s.shownY, true);
    }
    public static void hide(String tag, WindowManager wm, View view,
                            WindowManager.LayoutParams p, float distance) {
        State s = state(view, p, distance);
        view.setVisibility(View.VISIBLE);
        p.flags |= WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE;
        animate(tag, wm, view, p, s, s.hiddenY, false);
    }
    private static State state(View view, WindowManager.LayoutParams p, float distance) {
        State s = STATES.get(view);
        if (s == null) {
            s = new State(p.y, p.y + Math.round(distance));
            STATES.put(view, s);
        }
        return s;
    }
    private static void animate(String tag, WindowManager wm, View view,
                                WindowManager.LayoutParams p, State s, int target, boolean show) {
        final long id = ++s.id;
        if (s.animator != null) s.animator.cancel();
        int start = p.y;
        int full = Math.max(1, s.hiddenY - s.shownY);
        float fraction = Math.min(1f, Math.abs(target - start) / (float) full);
        long duration = Math.max(show ? 120L : 100L,
                Math.round((show ? SHOW_MS : HIDE_MS) * fraction));
        update(tag, wm, view, p);
        if (start == target) { finish(tag, wm, view, p, s, id, show); return; }
        ValueAnimator animator = ValueAnimator.ofInt(start, target);
        s.animator = animator;
        animator.setDuration(duration);
        animator.setInterpolator(show ? SHOW : HIDE);
        animator.addUpdateListener(a -> {
            if (s.id != id) return;
            p.y = (Integer) a.getAnimatedValue();
            update(tag, wm, view, p);
        });
        animator.addListener(new AnimatorListenerAdapter() {
            @Override public void onAnimationEnd(Animator animation) {
                finish(tag, wm, view, p, s, id, show);
            }
        });
        animator.start();
    }
    private static void finish(String tag, WindowManager wm, View view,
                               WindowManager.LayoutParams p, State s, long id, boolean show) {
        if (s.id != id) return;
        p.y = show ? s.shownY : s.hiddenY;
        if (show) p.flags &= ~WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE;
        else p.flags |= WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE;
        update(tag, wm, view, p);
        s.animator = null;
    }
    private static void update(String tag, WindowManager wm, View view,
                               WindowManager.LayoutParams p) {
        try { wm.updateViewLayout(view, p); }
        catch (Throwable t) { Log.e(tag, "Unable to move overlay window", t); }
    }
}
