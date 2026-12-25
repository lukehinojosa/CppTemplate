package org.cpptemplate;

import android.content.Context;
import android.content.pm.ActivityInfo;
import android.content.pm.PackageManager;
import android.os.Bundle;
import android.content.res.AssetManager;
import android.util.Log;

import java.io.File;
import java.io.IOException;
import java.io.InputStream;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayDeque;
import java.util.Comparator;
import java.util.stream.Stream;

import org.libsdl.app.SDLActivity;
import org.libsdl.app.SDLSurface;

// Starts the game's main() from libmain.so, in a folder holding the files the app was built with
public class GameActivity extends SDLActivity
{
    private static final String TAG = "CppTemplate";
    private static final String FOLDER = "game"; // Its name in the app and in the app's storage

    private static native void nativeEnterFolder(String path, String shared);

    @Override
    protected String[] getLibraries()
    {
        return new String[] { "main" }; // SDL is built into the game
    }

    @Override
    protected String getMainFunction()
    {
        return "main";
    }

    @Override
    protected SDLSurface createSDLSurface(Context context)
    {
        SDLSurface surface = super.createSDLSurface(context);
        String size = findVrSize();
        String[] sides = size != null ? size.split("x") : new String[0];
        if (sides.length == 2)
        {
            // A headset shows its own pictures for the eyes, so the window is only drawn on for the menus
            surface.getHolder().setFixedSize(Integer.parseInt(sides[0]), Integer.parseInt(sides[1]));
        }
        return surface;
    }

    // The window size tools/android.py writes into a VR app, or null in any other
    private String findVrSize()
    {
        try
        {
            ActivityInfo info = getPackageManager().getActivityInfo(getComponentName(), PackageManager.GET_META_DATA);
            Bundle data = info.metaData;
            return data != null ? data.getString("org.cpptemplate.vr_size") : null;
        }
        catch (PackageManager.NameNotFoundException e)
        {
            return null;
        }
    }

    @Override
    protected void main()
    {
        File folder = new File(getFilesDir(), FOLDER);
        try
        {
            unpackIfNew(folder);
        }
        catch (IOException e)
        {
            Log.e(TAG, "Couldn't copy out the game's files: " + e);
        }
        File shared = getExternalFilesDir(null); // Which makes it, if it isn't there
        nativeEnterFolder(folder.getAbsolutePath(), shared != null ? shared.getAbsolutePath() : null);
        super.main();
    }

    // Copies the files again only when the app has been installed or updated since they last were
    private void unpackIfNew(File folder) throws IOException
    {
        long installed = 0;
        try
        {
            installed = getPackageManager().getPackageInfo(getPackageName(), 0).lastUpdateTime;
        }
        catch (PackageManager.NameNotFoundException e)
        {
            Log.w(TAG, "The app couldn't find itself, so its files are copied every time");
        }
        Path stamp = new File(getFilesDir(), FOLDER + ".stamp").toPath();
        String wanted = Long.toString(installed);
        if (installed != 0 && folder.isDirectory() && Files.exists(stamp)
            && new String(Files.readAllBytes(stamp), StandardCharsets.UTF_8).equals(wanted))
        {
            return;
        }
        delete(folder.toPath());
        copyOut(folder);
        Files.write(stamp, wanted.getBytes(StandardCharsets.UTF_8));
    }

    private void copyOut(File folder) throws IOException
    {
        AssetManager assets = getAssets();
        ArrayDeque<String> waiting = new ArrayDeque<>();
        waiting.push(FOLDER);
        while (!waiting.isEmpty())
        {
            String name = waiting.pop();
            String[] inside = assets.list(name);
            File target = new File(folder.getParentFile(), name);
            if (inside == null || inside.length == 0)
            {
                try (InputStream in = assets.open(name))
                {
                    Files.copy(in, target.toPath());
                }
                continue;
            }
            target.mkdirs();
            for (String child : inside)
            {
                waiting.push(name + "/" + child);
            }
        }
    }

    private static void delete(Path folder) throws IOException
    {
        if (!Files.exists(folder))
        {
            return;
        }
        try (Stream<Path> paths = Files.walk(folder))
        {
            for (Path path : (Iterable<Path>) paths.sorted(Comparator.reverseOrder())::iterator)
            {
                Files.delete(path);
            }
        }
    }
}
