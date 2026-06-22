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
    private static final long SHOW_MS = 360L;
    private static final long HIDE_MS = 280L;
    private static final TimeInterpolator SHOW =
            new PathInterpolator(0.0f, 0.0f, 0.2f, 1.0f);
    private static final TimeInterpolator HIDE =
            new PathInterpolator(0.4f, 0.0f, 1.0f, 1.0f);
    private static final WeakHashMap<View, State> STATES = new WeakHashMap<>();

    private static final class State {
        final int shownY;
        final int hiddenY;
        ValueAnimator animator;
        long transitionId;

        State(int shownY, int hiddenY) {
            this.shownY = shownY;
            this.hiddenY = hiddenY;
        }
    }

    private SystemOverlaySlideAnimator() {}

    public static void prepareForAttach(View view,
                                        WindowManager.LayoutParams params,
                                        float distance) {
        State state = new State(params.y, params.y + Math.round(distance));
        STATES.put(view, state);
        view.setVisibility(View.VISIBLE);
        params.y = state.hiddenY;
        params.flags |= WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE;
    }

    public static void show(String tag,
                            WindowManager windowManager,
                            View view,
                            WindowManager.LayoutParams params,
                            float distance) {
        State state = state(view, params, distance);
        view.setVisibility(View.VISIBLE);
        params.flags |= WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE;
        animate(tag, windowManager, view, params, state, state.shownY, true);
    }

    public static void hide(String tag,
                            WindowManager windowManager,
                            View view,
                            WindowManager.LayoutParams params,
                            float distance) {
        State state = state(view, params, distance);
        view.setVisibility(View.VISIBLE);
        params.flags |= WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE;
        animate(tag, windowManager, view, params, state, state.hiddenY, false);
    }

    private static State state(View view,
                               WindowManager.LayoutParams params,
                               float distance) {
        State state = STATES.get(view);
        if (state == null) {
            state = new State(params.y, params.y + Math.round(distance));
            STATES.put(view, state);
        }
        return state;
    }

    private static void animate(String tag,
                                WindowManager windowManager,
                                View view,
                                WindowManager.LayoutParams params,
                                State state,
                                int targetY,
                                boolean showing) {
        final long transitionId = ++state.transitionId;
        if (state.animator != null) {
            state.animator.cancel();
        }

        int startY = params.y;
        int fullDistance = Math.max(1, state.hiddenY - state.shownY);
        float fraction = Math.min(1.0f, Math.abs(targetY - startY) / (float) fullDistance);
        long duration = Math.max(
                showing ? 120L : 100L,
                Math.round((showing ? SHOW_MS : HIDE_MS) * fraction));

        update(tag, windowManager, view, params);
        if (startY == targetY) {
            finish(tag, windowManager, view, params, state, transitionId, showing);
            return;
        }

        ValueAnimator animator = ValueAnimator.ofInt(startY, targetY);
        state.animator = animator;
        animator.setDuration(duration);
        animator.setInterpolator(showing ? SHOW : HIDE);
        animator.addUpdateListener(valueAnimator -> {
            if (state.transitionId != transitionId) {
                return;
            }
            params.y = (Integer) valueAnimator.getAnimatedValue();
            update(tag, windowManager, view, params);
        });
        animator.addListener(new AnimatorListenerAdapter() {
            @Override
            public void onAnimationEnd(Animator animation) {
                finish(tag, windowManager, view, params, state, transitionId, showing);
            }
        });
        animator.start();
    }

    private static void finish(String tag,
                               WindowManager windowManager,
                               View view,
                               WindowManager.LayoutParams params,
                               State state,
                               long transitionId,
                               boolean showing) {
        if (state.transitionId != transitionId) {
            return;
        }
        params.y = showing ? state.shownY : state.hiddenY;
        if (showing) {
            params.flags &= ~WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE;
        } else {
            params.flags |= WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE;
        }
        update(tag, windowManager, view, params);
        state.animator = null;
    }

    private static void update(String tag,
                               WindowManager windowManager,
                               View view,
                               WindowManager.LayoutParams params) {
        try {
            windowManager.updateViewLayout(view, params);
        } catch (Throwable t) {
            Log.e(tag, "Unable to move Settings overlay window", t);
        }
    }
}
