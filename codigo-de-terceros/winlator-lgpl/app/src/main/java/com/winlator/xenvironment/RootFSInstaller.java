package com.winlator.xenvironment;

import android.content.Context;

import androidx.appcompat.app.AppCompatActivity;
import androidx.preference.PreferenceManager;

import com.winlator.R;
import com.winlator.container.Container;
import com.winlator.container.ContainerManager;
import com.winlator.core.AppUtils;
import com.winlator.core.DefaultVersion;
import com.winlator.core.DialogoDeDescarga;
import com.winlator.core.FileUtils;
import com.winlator.core.TarCompressorUtils;
import com.winlator.core.WineInfo;

import org.json.JSONArray;
import org.json.JSONException;
import org.json.JSONObject;

import java.io.File;
import java.util.ArrayList;
import java.util.concurrent.atomic.AtomicLong;

public abstract class RootFSInstaller {
    public static final byte LATEST_VERSION = 21; // TODO increment it on rootfs update
    public static final byte UPDATE_WINEPREFIX_VERSION = 16; // set it if main wine version change
    public static final String FILENAME = "rootfs.tzst";

    private static void resetContainerRFSVersions(Context context) {
        ContainerManager manager = new ContainerManager(context);
        for (Container container : manager.getContainers()) {
            String rfsVersion = container.getExtra("rfsVersion");
            String wineVersion = container.getWineVersion();
            if (!rfsVersion.isEmpty() && WineInfo.isMainWineVersion(wineVersion) && Short.parseShort(rfsVersion) <= UPDATE_WINEPREFIX_VERSION) {
                container.putExtra("wineprefixNeedsUpdate", "t");
            }

            container.putExtra("rfsVersion", null);
            container.saveData();
        }
    }

    /** Vuelve a la versión de Box64 que trae la app y pide extraerla de nuevo. */
    public static void reiniciarBox64(Context context) {
        PreferenceManager.getDefaultSharedPreferences(context).edit()
            .putString("box64_version", DefaultVersion.BOX64)
            .remove("current_box64_version")
            .apply();
    }

    /** Instala el sistema Linux desde el paquete de la app, mostrando el avance. Corre en otro hilo. */
    public static void instalar(AppCompatActivity pantalla) {
        AppUtils.keepScreenOn(pantalla);
        RootFS sistema = RootFS.find(pantalla);
        File carpeta = sistema.getRootDir();
        reiniciarBox64(pantalla);

        DialogoDeDescarga aviso = new DialogoDeDescarga(pantalla);
        aviso.mostrar(R.string.installing_system_files);
        new Thread(() -> {
            clearRootDir(carpeta);
            boolean listo = extraerSistema(pantalla, carpeta, aviso);
            if (listo) {
                sistema.createRFSVersionFile(LATEST_VERSION);
                resetContainerRFSVersions(pantalla);
            }
            else AppUtils.showToast(pantalla, R.string.unable_to_install_system_files);
            aviso.cerrarDesdeOtroHilo();
        }).start();
    }

    /** Instala solo si el sistema falta o es de una versión anterior a la que pide esta app. */
    public static void instalarSiFalta(AppCompatActivity pantalla) {
        RootFS sistema = RootFS.find(pantalla);
        boolean haceFalta = !sistema.isValid() || sistema.getVersion() < LATEST_VERSION;
        if (haceFalta) instalar(pantalla);
    }

    private static boolean extraerSistema(AppCompatActivity pantalla, File carpeta, DialogoDeDescarga aviso) {
        long total = TarCompressorUtils.getContentLength(TarCompressorUtils.Type.ZSTD, pantalla, FILENAME, carpeta);
        AtomicLong hecho = new AtomicLong();
        return TarCompressorUtils.extract(TarCompressorUtils.Type.ZSTD, pantalla, FILENAME, carpeta, (archivo, bytes) -> {
            if (bytes > 0) {
                int porcentaje = (int)(100f * hecho.addAndGet(bytes) / total);
                pantalla.runOnUiThread(() -> aviso.ponerAvance(porcentaje));
            }
            return archivo;
        });
    }

    private static void clearOptDir(File optDir) {
        File[] files = optDir.listFiles();
        if (files != null) {
            for (File file : files) {
                if (file.getName().equals("installed-wine")) continue;
                FileUtils.delete(file);
            }
        }
    }

    private static void clearRootDir(File rootDir) {
        if (rootDir.isDirectory()) {
            File[] files = rootDir.listFiles();
            if (files != null) {
                for (File file : files) {
                    if (file.isDirectory()) {
                        String name = file.getName();
                        if (name.equals("home") || name.equals("opt")) {
                            if (name.equals("opt")) clearOptDir(file);
                            continue;
                        }
                    }
                    FileUtils.delete(file);
                }
            }
        }
        else rootDir.mkdirs();
    }
}
