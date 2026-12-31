package org.breathoffire2.companion;

import android.annotation.SuppressLint;
import android.app.Presentation;
import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Point;
import android.graphics.RectF;
import android.hardware.display.DisplayManager;
import android.os.Handler;
import android.os.Looper;
import android.view.Display;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewGroup;
import android.view.WindowManager;
import android.widget.FrameLayout;
import java.nio.ByteBuffer;
import java.util.HashSet;
import java.util.Set;

/**
 * The other screen of a device that has two, or one plugged in: the Field Guide there and the game here, or the other way
 * round. Off until the player asks for it, since a television that mirrors the phone is a second screen as well.
 *
 * How a screen is found, tried and given up, and a window there that never takes the controller's keys, follow the second
 * screen of Triforge by Ficus117 and Krystovirus (MIT, THIRD-PARTY.md). Swapping the two is this port's own: the game's
 * surface moves to the other window, which SDL sees as the app going away and coming back.
 */
final class SecondScreen implements DisplayManager.DisplayListener {
    private static final int OFF = 0, GUIDE = 1, GAME = 2;
    private static final int SETTLE = 200;                  // a screen just plugged in says its size in several steps

    private final GameActivity game;
    private final DisplayManager displays;
    private final Handler ui = new Handler(Looper.getMainLooper());
    private final Set<Integer> refused = new HashSet<>();   // screens where the system let no window of the game show
    private final GuideView guide;
    private Presentation window;
    private FrameLayout inside;
    private int shownOn = -1, option = OFF, asked;
    private boolean front, gameThere, closed;

    SecondScreen(GameActivity game) {
        this.game = game;
        guide = new GuideView(game);
        displays = (DisplayManager) game.getSystemService(Context.DISPLAY_SERVICE);
        displays.registerDisplayListener(this, ui);
        ui.post(look);
    }

    /** The game is in front, or no longer: its window on the other screen comes and goes with it. */
    void front(boolean now) { front = now; refused.clear(); place(); }

    void close() { closed = true; front(false); displays.unregisterDisplayListener(this); ui.removeCallbacksAndMessages(null); }

    boolean gameThere() { return gameThere; }
    boolean on() { return window != null; }

    /** Is there a screen that could be used. */
    boolean possible() { return window != null || choose() != null; }

    /** Called when the activity itself went to the other screen. */
    void moved() { placeSoon(); }

    @Override public void onDisplayAdded(int id) { note("screen " + id + " came"); refused.clear(); placeSoon(); }
    @Override public void onDisplayRemoved(int id) { note("screen " + id + " left"); placeSoon(); }
    @Override public void onDisplayChanged(int id) { placeSoon(); }

    private void placeSoon() {
        final int now = ++asked;
        ui.postDelayed(() -> { if (now == asked && !closed) place(); }, SETTLE);
    }

    /** The option can change in the settings menu, on the guide itself and in the touch panel: looked at here. */
    private final Runnable look = new Runnable() {
        @Override public void run() {
            int now = -1;
            try { now = GameActivity.nativeSecond(); } catch (UnsatisfiedLinkError ignored) { }
            if (now >= 0 && now != option) {
                option = now;
                refused.clear();
                note("the option says " + (now == OFF ? "off" : now == GUIDE ? "the guide there" : "the game there"));
                if (now != OFF) describe();
                place();
            }
            ui.postDelayed(this, 100);
        }
    };

    // ------------------------------------------------------------------------------------------------ the window

    private void place() {
        final Display wanted = front && option != OFF && !game.isFinishing() ? choose() : null;
        if (window != null && wanted != null && window.isShowing() && shownOn == wanted.getDisplayId()) {
            if (gameThere != (option == GAME)) arrange();
            return;
        }
        if (window != null) {
            bringBack();
            try { window.dismiss(); } catch (RuntimeException e) { note("closing: " + e); }     // its screen is gone
            window = null; inside = null; shownOn = -1;
            note("one screen again");
        }
        if (wanted == null) return;
        final int id = wanted.getDisplayId();
        try {
            final Presentation w = new Window(game, wanted);
            final FrameLayout frame = new FrameLayout(w.getContext());
            frame.setBackgroundColor(0xFF000000);
            w.setContentView(frame);
            w.show();
            window = w; inside = frame; shownOn = id;
            wholeScreen(w);
        } catch (RuntimeException e) {       // it went away meanwhile, or the system keeps it for itself
            note("screen " + id + " refused: " + e.getMessage());
            refused.add(id);
            placeSoon();                      // on the next one, if there is one
            return;
        }
        arrange();
    }

    /** Puts the guide and the game on their screens. */
    private void arrange() {
        final boolean there = option == GAME;
        out(guide);
        if (there != gameThere) {
            gameThere = there;
            game.moveGame(there ? inside : null, there ? window.getContext().getResources().getDisplayMetrics().density : 0);
        }
        if (there) game.addContentView(guide, new ViewGroup.LayoutParams(-1, -1));
        else inside.addView(guide, new FrameLayout.LayoutParams(-1, -1));
        note((there ? "the game" : "the guide") + " is on screen " + shownOn);
    }

    /** Everything back in the activity's own window. */
    private void bringBack() {
        out(guide);
        if (gameThere) { gameThere = false; game.moveGame(null, 0); }
    }

    static void out(View v) { if (v.getParent() instanceof ViewGroup) ((ViewGroup) v.getParent()).removeView(v); }

    @SuppressWarnings("deprecation")
    private static void wholeScreen(Presentation w) {
        w.getWindow().getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY | View.SYSTEM_UI_FLAG_FULLSCREEN
                | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION);
    }

    /** Never the window of the keys, so touching it does not take the controller away from the game. Keys that come all the same are passed on. */
    private static final class Window extends Presentation {
        private final GameActivity game;
        Window(GameActivity game, Display display) {
            super(game, display, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
            this.game = game;
            getWindow().addFlags(WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE | WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
            setCancelable(false);
        }
        @Override public boolean dispatchKeyEvent(KeyEvent e) { return game.dispatchKeyEvent(e); }
        @Override public boolean dispatchGenericMotionEvent(MotionEvent e) { return game.dispatchGenericMotionEvent(e); }
    }

    // ------------------------------------------------------------------------------------------------ which screen

    @SuppressWarnings("deprecation")
    private Display own() { return game.getWindowManager().getDefaultDisplay(); }

    @SuppressWarnings("deprecation")
    private static Point size(Display d) { final Point p = new Point(); d.getRealSize(p); return p; }

    /** One the system opens to apps first, then the smallest: on a handheld with two the lower one. */
    private Display choose() {
        final Display own = own();
        Display best = null;
        for (Display d : displays.getDisplays()) {
            if (whyNot(d, own) != null) continue;
            if (best == null || opened(d) && !opened(best) || opened(d) == opened(best) && area(d) < area(best)) best = d;
        }
        return best;
    }

    private static boolean opened(Display d) { return (d.getFlags() & Display.FLAG_PRESENTATION) != 0; }
    private static long area(Display d) { final Point p = size(d); return (long) p.x * p.y; }

    private String whyNot(Display d, Display own) {
        return d.getDisplayId() == own.getDisplayId() ? "the game's"
                : !d.isValid() || d.getState() == Display.STATE_OFF ? "off"
                : (d.getFlags() & Display.FLAG_PRIVATE) != 0 && !opened(d) ? "another app's"
                : d.getName().equals(own.getName()) && size(d).equals(size(own)) && !opened(d) ? "the first one under another name"
                : refused.contains(d.getDisplayId()) ? "it refused"
                : null;
    }

    private void describe() {
        final Display own = own();
        for (Display d : displays.getDisplays()) {
            final Point p = size(d);
            final String why = whyNot(d, own);
            note("screen " + d.getDisplayId() + " \"" + d.getName() + "\" " + p.x + "x" + p.y + ", turned " + d.getRotation() * 90 + ": " + (why == null ? "free" : why));
        }
    }

    private static void note(String what) { try { GameActivity.nativeSecondNote(what); } catch (UnsatisfiedLinkError ignored) { } }

    // ------------------------------------------------------------------------------------------------ the guide's picture

    /** Shows the picture the game's thread draws (src/bof2_fieldguide_ui.c), as big as it fits, and sends one finger back. */
    @SuppressLint("ViewConstructor")
    static final class GuideView extends View {
        private static final int MAX_W = 768, H = 448;
        private final ByteBuffer pixels = ByteBuffer.allocateDirect(MAX_W * H * 4);
        private final Paint smooth = new Paint(Paint.FILTER_BITMAP_FLAG);
        private final RectF at = new RectF();
        private Bitmap picture;

        GuideView(Context context) { super(context); setBackgroundColor(0xFF000000); setContentDescription("Field Guide"); }

        private final Runnable take = new Runnable() {
            @Override public void run() {
                final int w = GameActivity.nativeGuidePicture(pixels);
                if (w > 0) {
                    if (picture == null || picture.getWidth() != w) { picture = Bitmap.createBitmap(w, H, Bitmap.Config.ARGB_8888); fit(); }
                    pixels.rewind();
                    picture.copyPixelsFromBuffer(pixels);
                    invalidate();
                }
                postDelayed(this, 33);
            }
        };

        @Override protected void onAttachedToWindow() { super.onAttachedToWindow(); tell(getWidth(), getHeight()); removeCallbacks(take); post(take); }
        @Override protected void onDetachedFromWindow() { removeCallbacks(take); tell(0, 0); super.onDetachedFromWindow(); }
        @Override protected void onSizeChanged(int w, int h, int oldW, int oldH) { super.onSizeChanged(w, h, oldW, oldH); tell(w, h); fit(); }

        private static void tell(int w, int h) { GameActivity.nativeGuideSize(w, h); }

        private void fit() {
            if (picture == null || getWidth() == 0 || getHeight() == 0) return;
            final float k = Math.min((float) getWidth() / picture.getWidth(), (float) getHeight() / H), w = picture.getWidth() * k, h = H * k;
            at.set((getWidth() - w) / 2, (getHeight() - h) / 2, (getWidth() + w) / 2, (getHeight() + h) / 2);
        }

        @Override protected void onDraw(Canvas c) { if (picture != null) c.drawBitmap(picture, null, at, smooth); }

        @SuppressLint("ClickableViewAccessibility")
        @Override public boolean onTouchEvent(MotionEvent e) {
            if (picture == null || at.width() <= 0) return true;
            final int step;
            switch (e.getActionMasked()) {          // the first finger only
                case MotionEvent.ACTION_DOWN: step = 0; break;
                case MotionEvent.ACTION_MOVE: step = 1; break;
                case MotionEvent.ACTION_UP: case MotionEvent.ACTION_CANCEL: step = 2; break;
                default: return true;
            }
            GameActivity.nativeGuideFinger(step, (e.getX() - at.left) * picture.getWidth() / at.width(), (e.getY() - at.top) * H / at.height());
            return true;
        }
    }
}
