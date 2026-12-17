package com.winlator.box64;

import android.content.Context;

import com.winlator.core.Arreglos;
import com.winlator.core.Flujos;
import com.winlator.xenvironment.RootFS;

import java.io.BufferedInputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;

public abstract class Box64Utils {
    public static String extractBinVersion(Context context) {
        File binFile = new File(RootFS.find(context).getRootDir(), "/usr/local/bin/box64");
        try (BufferedInputStream inStream = new BufferedInputStream(new FileInputStream(binFile), Flujos.TAMANO_BUFER)) {
            int bytesRead;
            byte[] buffer = new byte[4096];
            final byte[] str = {'B','o','x','6','4',' ','a','r','m','6','4',' ','v'};
            while ((bytesRead = inStream.read(buffer)) != -1) {
                int index = Arreglos.posicion(buffer, 0, bytesRead, str);
                if (index != Arreglos.SIN_POSICION) {
                    int start = index + str.length;
                    int end = Arreglos.posicion(buffer, start, bytesRead, (byte)' ');
                    return end != Arreglos.SIN_POSICION ? new String(buffer, start, end - start) : "";
                }
            }
        }
        catch (IOException e) {}
        return "";
    }
}
