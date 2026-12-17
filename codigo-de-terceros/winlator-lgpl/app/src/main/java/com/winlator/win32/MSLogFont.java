package com.winlator.win32;

import java.nio.ByteBuffer;
import java.nio.ByteOrder;

public class MSLogFont {
    private int height = -11;
    private int width = 0;
    private int escapement = 0;
    private int orientation = 0;
    private int weight = 400;
    private byte italic = 0;
    private byte underline = 0;
    private byte strikeOut = 0;
    private byte charSet = 0;
    private byte outPrecision = 0;
    private byte clipPrecision = 0;
    private byte quality = 0;
    private byte pitchAndFamily = 34;
    private String faceName = "Tahoma";

    public int getHeight() {
        return height;
    }

    public MSLogFont setHeight(int height) {
        this.height = height;
        return this;
    }

    public int getWidth() {
        return width;
    }

    public MSLogFont setWidth(int width) {
        this.width = width;
        return this;
    }

    public MSLogFont setOrientation(int orientation) {
        this.orientation = orientation;
        return this;
    }

    public byte[] toByteArray() {
        ByteBuffer data = ByteBuffer.allocate(92).order(ByteOrder.LITTLE_ENDIAN);
        data.putInt(height);
        data.putInt(width);
        data.putInt(escapement);
        data.putInt(orientation);
        data.putInt(weight);
        data.put(italic);
        data.put(underline);
        data.put(strikeOut);
        data.put(charSet);
        data.put(outPrecision);
        data.put(clipPrecision);
        data.put(quality);
        data.put(pitchAndFamily);

        for (int i = 0; i < faceName.length(); i++) data.putChar(faceName.charAt(i));
        return data.array();
    }

}
