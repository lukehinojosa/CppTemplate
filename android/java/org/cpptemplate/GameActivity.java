package org.cpptemplate;

import android.content.pm.PackageManager;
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

// Starts the game's main() from libmain.so, in a folder holding the files the app was built with
public class GameActivity extends SDLActivity
{
    private static final String TAG = "CppTemplate";
    private static final String FOLDER = "game"; // Its name in the app and in the app's storage

    private static native void nativeEnterFolder(String path);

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
        nativeEnterFolder(folder.getAbsolutePath());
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
