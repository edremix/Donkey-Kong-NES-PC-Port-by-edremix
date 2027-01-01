package com.edremix.donkeykongnes;

import android.content.Intent;
import android.content.res.AssetManager;
import android.net.Uri;
import android.os.Bundle;
import android.util.Log;

import org.libsdl.app.SDLActivity;

import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.util.concurrent.atomic.AtomicBoolean;

public final class MainActivity extends SDLActivity {
    private static final int REQUEST_ROM = 0xD102;
    private final AtomicBoolean romPickerFinished = new AtomicBoolean(false);
    private volatile String romPickerResult;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        // recomp-ui loads its launcher fonts/images with normal filesystem
        // paths. Android APK assets are read-only streams, so materialize them
        // under SDL_GetPrefPath's app-private directory before SDL starts.
        // SDL 2.32's Android SDL_GetPrefPath currently returns the internal
        // storage directory directly (it ignores org/app), so stage assets at
        // filesDir/assets, matching the native launcher's lookup path.
        copyAssetTree("", new File(getFilesDir(), "assets"));
        super.onCreate(savedInstanceState);
    }

    private void copyAssetTree(String assetPath, File target) {
        try {
            AssetManager manager = getAssets();
            String[] children = manager.list(assetPath);
            if (children != null && children.length > 0) {
                if (!target.isDirectory() && !target.mkdirs()) {
                    throw new IllegalStateException("Cannot create " + target);
                }
                for (String child : children) {
                    String childAssetPath = assetPath.isEmpty()
                            ? child
                            : assetPath + "/" + child;
                    copyAssetTree(childAssetPath, new File(target, child));
                }
                return;
            }
            File parent = target.getParentFile();
            if (parent != null && !parent.isDirectory() && !parent.mkdirs()) {
                throw new IllegalStateException("Cannot create " + parent);
            }
            try (InputStream input = manager.open(assetPath);
                 FileOutputStream output = new FileOutputStream(target, false)) {
                byte[] buffer = new byte[64 * 1024];
                int count;
                while ((count = input.read(buffer)) != -1) output.write(buffer, 0, count);
            }
        } catch (Exception error) {
            Log.e("DonkeyKong", "Could not install launcher asset " + assetPath, error);
        }
    }

    public void requestRomPicker() {
        runOnUiThread(() -> {
            if (!romPickerFinished.getAndSet(false)) {
                romPickerResult = null;
                Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
                intent.addCategory(Intent.CATEGORY_OPENABLE);
                intent.setType("*/*");
                startActivityForResult(intent, REQUEST_ROM);
            }
        });
    }

    public String pollRomPickerResult() {
        if (!romPickerFinished.compareAndSet(true, false)) return null;
        String result = romPickerResult;
        romPickerResult = null;
        return result == null ? "" : result;
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode != REQUEST_ROM) return;
        String result = "";
        if (resultCode == RESULT_OK && data != null && data.getData() != null) {
            Uri uri = data.getData();
            File target = new File(getFilesDir(), "selected-rom.nes");
            try (InputStream input = getContentResolver().openInputStream(uri);
                 FileOutputStream output = new FileOutputStream(target, false)) {
                if (input == null) throw new IllegalStateException("Document stream is unavailable");
                byte[] buffer = new byte[64 * 1024];
                int count;
                while ((count = input.read(buffer)) != -1) output.write(buffer, 0, count);
                output.flush();
                result = target.getAbsolutePath();
            } catch (Exception ignored) {
                target.delete();
            }
        }
        romPickerResult = result;
        romPickerFinished.set(true);
    }
}
