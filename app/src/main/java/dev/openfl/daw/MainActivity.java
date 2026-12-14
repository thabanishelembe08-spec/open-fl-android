package dev.openfl.daw;

import android.app.Activity;
import android.os.Bundle;
import android.widget.TextView;

public final class MainActivity extends Activity {
    static { System.loadLibrary("openfl_audio"); }
    private native boolean nativeStart();
    private native void nativeStop();

    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        TextView status = new TextView(this);
        status.setText(nativeStart()
                ? "OpenFL DAW\nAudio engine running"
                : "OpenFL DAW\nAudio engine could not start");
        status.setTextSize(22);
        status.setPadding(32, 48, 32, 32);
        setContentView(status);
    }

    @Override protected void onDestroy() {
        nativeStop();
        super.onDestroy();
    }
}
