package org.led20.backend;

import com.fazecast.jSerialComm.*;
import java.nio.charset.StandardCharsets;

public class ArduinoBoard {
    
    private final SerialPort comPort;

    public ArduinoBoard(SerialPort comPort) {
        this.comPort = comPort;
    }

    public void sendData(String data) {
        byte[] dataBytes = data.getBytes(StandardCharsets.UTF_8);
        comPort.writeBytes(dataBytes, dataBytes.length);
        System.out.println("Sent data: " + data);
    }

    public String readAvailableText() {
        int availableBytes = comPort.bytesAvailable();
        if (availableBytes <= 0) {
            return "";
        }

        byte[] readBuffer = new byte[availableBytes];
        int bytesRead = comPort.readBytes(readBuffer, readBuffer.length);
        if (bytesRead <= 0) {
            return "";
        }
        return new String(readBuffer, 0, bytesRead, StandardCharsets.UTF_8);
    }

    public boolean isOpen() {
        return comPort.isOpen();
    }

    public void close() {
        comPort.closePort();
    }

    public String getSystemPortName() {
        return comPort.getSystemPortName();
    }

    public String getDescriptivePortName() {
        return comPort.getDescriptivePortName();
    }

    @Override
    public String toString() {
        return getSystemPortName() + " - " + getDescriptivePortName();
    }
}
