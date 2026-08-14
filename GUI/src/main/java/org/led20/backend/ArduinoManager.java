package org.led20.backend;

import java.util.List;
import java.util.ArrayList;
import com.fazecast.jSerialComm.*;

public class ArduinoManager {
    
    private static List<ArduinoBoard> connectedBoards = new ArrayList<>(5);

    public static SerialPort[] getAvailablePorts() {
        return SerialPort.getCommPorts();
    }

    public static boolean connectToBoard(String portName) {
        for (ArduinoBoard board : connectedBoards) {
            if (board.getSystemPortName().equals(portName) && board.isOpen()) {
                System.out.println("Already connected to board at port " + portName + ".");
                return true;
            }
        }

        SerialPort comPort = SerialPort.getCommPort(portName);
        comPort.setBaudRate(9600);
        comPort.setComPortTimeouts(SerialPort.TIMEOUT_READ_SEMI_BLOCKING, 250, 250);
        if (comPort.openPort()) {
            connectedBoards.add(new ArduinoBoard(comPort));
            System.out.println("Successfully connected to board at port " + portName + ".");
            System.out.println("Connected boards: " + connectedBoards.size());
            return true;
        } else {
            System.err.println("Failed to connect to board at port " + portName + ".");
            return false;
        }
    }

    public static void sendData(String data) {
        System.out.println("Connected boards: " + connectedBoards.size());
        for (ArduinoBoard board : connectedBoards) {
            System.out.println("Sending data to board at port " + board + ".");
            board.sendData(data);
        }
    }

    public static String readAvailableText() {
        StringBuilder text = new StringBuilder();
        for (ArduinoBoard board : connectedBoards) {
            if (board.isOpen()) {
                String boardText = board.readAvailableText();
                if (!boardText.isBlank()) {
                    text.append(board.getSystemPortName()).append(": ").append(boardText);
                }
            }
        }
        return text.toString();
    }

    public static boolean hasConnections() {
        return connectedBoards.stream().anyMatch(ArduinoBoard::isOpen);
    }

    public static void disconnectAll() {
        for (ArduinoBoard board : connectedBoards) {
            board.close();
        }
        connectedBoards.clear();
    }

}
