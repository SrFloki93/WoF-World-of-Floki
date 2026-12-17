package com.winlator.xserver;

import android.util.Rational;

import com.winlator.math.Mathf;

public class ScreenInfo {
    public static final short MIN_WIDTH = 320;
    public static final short MIN_HEIGHT = 200;
    public final short width;
    public final short height;

    public ScreenInfo(String value) {
        String[] parts = value.split("x");
        width = Short.parseShort(parts[0]);
        height = Short.parseShort(parts[1]);
    }

    public ScreenInfo(int width, int height) {
        this.width = (short)width;
        this.height = (short)height;
    }

    /**
     * Filas de arriba que el juego dibuja de más para la tira de datos del addon. Con "recortar" quedan
     * fuera de la pantalla; sin él (entrada y personajes, donde no hay datos) se ve la imagen entera.
     */
    public volatile int filasDeDatos;
    public volatile boolean recortar;

    /** Cuántas filas del juego quedan ahora arriba, fuera de la pantalla. */
    public int ocultas() {
        return recortar ? filasDeDatos : 0;
    }

    /** El alto que tiene la forma de la pantalla del celular. */
    public int altoVisible() {
        return height - filasDeDatos;
    }

    public short getWidthInMillimeters() {
        return (short)(width / 10);
    }

    public short getHeightInMillimeters() {
        return (short)(height / 10);
    }

    public Rational aspectRatio() {
        return Mathf.farey((float)width / height, 10);
    }

    @Override
    public String toString() {
        return width+"x"+height;
    }
}
