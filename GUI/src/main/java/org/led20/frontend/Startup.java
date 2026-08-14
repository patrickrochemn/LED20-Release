package org.led20.frontend;

import com.fazecast.jSerialComm.SerialPort;
import com.formdev.flatlaf.FlatDarkLaf;
import org.led20.backend.ArduinoManager;
import org.led20.backend.DataStringBuilder;

import javax.swing.*;
import javax.swing.border.EmptyBorder;
import java.awt.*;
import java.time.LocalTime;
import java.time.format.DateTimeFormatter;

public class Startup {

    private static final int PLAYER_COUNT = 4;
    private static final DateTimeFormatter LOG_TIME = DateTimeFormatter.ofPattern("HH:mm:ss");
    private static JFrame frame;

    private final int[][] playerHp = {
            {40, 40},
            {40, 40},
            {40, 40},
            {40, 40}
    };
    private final int[][] deathSaves = {
            {0, 0},
            {0, 0},
            {0, 0},
            {0, 0}
    };

    private final DefaultComboBoxModel<SerialPort> portModel = new DefaultComboBoxModel<>();
    private final JComboBox<SerialPort> portSelector = new JComboBox<>(portModel);
    private final JTextArea logArea = new JTextArea(8, 40);
    private final PlayerCard[] playerCards = new PlayerCard[PLAYER_COUNT];
    private Timer serialPollTimer;

    public static void main(String[] args) {
        FlatDarkLaf.setup();
        show();
    }

    public static void show() {
        SwingUtilities.invokeLater(() -> {
            if (frame == null) {
                frame = new JFrame("LED20 Control Panel");
                frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
                frame.setMinimumSize(new Dimension(1120, 780));
            }

            Startup startup = new Startup();
            frame.setContentPane(startup.createContentPane());
            frame.pack();
            frame.setLocationRelativeTo(null);
            frame.setVisible(true);
        });
    }

    private JPanel createContentPane() {
        JPanel root = new JPanel(new BorderLayout(12, 12));
        root.setBorder(new EmptyBorder(16, 16, 16, 16));

        JLabel title = new JLabel("LED20 Local Control");
        title.setFont(title.getFont().deriveFont(Font.BOLD, 24f));
        root.add(title, BorderLayout.NORTH);

        JPanel center = new JPanel(new BorderLayout(12, 12));
        center.add(createConnectionPanel(), BorderLayout.NORTH);
        center.add(createControlTabs(), BorderLayout.CENTER);
        root.add(center, BorderLayout.CENTER);

        logArea.setEditable(false);
        logArea.setLineWrap(true);
        logArea.setWrapStyleWord(true);
        root.add(new JScrollPane(logArea), BorderLayout.SOUTH);

        refreshPorts();
        startSerialPolling();
        log("Ready. Upload NanoCombatTest 2026-08-02.1+ before recording demos.");
        return root;
    }

    private JPanel createConnectionPanel() {
        JPanel panel = new JPanel(new BorderLayout(8, 8));
        panel.setBorder(BorderFactory.createTitledBorder("Arduino"));

        portSelector.setRenderer((list, value, index, isSelected, cellHasFocus) -> {
            JLabel label = new JLabel(value == null ? "No serial ports found" :
                    value.getSystemPortName() + " - " + value.getDescriptivePortName());
            label.setOpaque(true);
            label.setBackground(isSelected ? list.getSelectionBackground() : list.getBackground());
            label.setForeground(isSelected ? list.getSelectionForeground() : list.getForeground());
            label.setBorder(new EmptyBorder(4, 8, 4, 8));
            return label;
        });

        JButton refreshButton = new JButton("Refresh");
        refreshButton.addActionListener(event -> refreshPorts());

        JButton connectButton = new JButton("Connect");
        connectButton.addActionListener(event -> connectSelectedPort());

        JButton disconnectButton = new JButton("Disconnect");
        disconnectButton.addActionListener(event -> {
            ArduinoManager.disconnectAll();
            log("Disconnected all serial ports.");
        });

        JButton pingButton = new JButton("Ping");
        pingButton.addActionListener(event -> sendCommand("#PING#"));

        JPanel controls = new JPanel(new FlowLayout(FlowLayout.LEFT, 8, 4));
        controls.add(new JLabel("Port"));
        controls.add(portSelector);
        controls.add(refreshButton);
        controls.add(connectButton);
        controls.add(disconnectButton);
        controls.add(pingButton);
        panel.add(controls, BorderLayout.CENTER);

        return panel;
    }

    private JTabbedPane createControlTabs() {
        JTabbedPane tabs = new JTabbedPane();
        tabs.addTab("Combat", createCombatPanel());
        tabs.addTab("Ambient", createAmbientPanel());
        tabs.addTab("Raw", createRawPanel());
        return tabs;
    }

    private JPanel createCombatPanel() {
        JPanel panel = new JPanel(new BorderLayout(12, 12));

        JPanel commandPanel = new JPanel(new FlowLayout(FlowLayout.LEFT, 8, 4));
        commandPanel.add(createCommandButton("Combat On", DataStringBuilder.combatModeString(true)));
        commandPanel.add(createCommandButton("Combat Off", DataStringBuilder.combatModeString(false)));
        commandPanel.add(createCommandButton("4 Players", DataStringBuilder.playerCountString(PLAYER_COUNT)));
        commandPanel.add(createCommandButton("Presentation Demo", "#DEMO#"));
        commandPanel.add(createCommandButton("Combat Test", "#TEST#"));
        commandPanel.add(createCommandButton("Death Demo", "#DSTEST#"));
        commandPanel.add(createCommandButton("Overheal", "#OH#"));
        JButton clearSavesButton = new JButton("Clear Saves");
        clearSavesButton.addActionListener(event -> {
            for (PlayerCard card : playerCards) {
                if (card != null) {
                    card.clearDeathSaves();
                }
            }
            sendCommand("#DSCLEAR#");
        });
        commandPanel.add(clearSavesButton);
        commandPanel.add(createCommandButton("Index Test", "#A:?#"));
        panel.add(commandPanel, BorderLayout.NORTH);

        JPanel cardPanel = new JPanel(new GridLayout(2, 2, 10, 10));
        cardPanel.setBorder(BorderFactory.createTitledBorder("Players"));
        for (int player = 0; player < PLAYER_COUNT; player++) {
            playerCards[player] = new PlayerCard(player);
            cardPanel.add(playerCards[player].panel);
        }
        panel.add(cardPanel, BorderLayout.CENTER);

        JPanel bottom = new JPanel(new FlowLayout(FlowLayout.RIGHT, 8, 4));
        JButton sendHpButton = new JButton("Send HP");
        sendHpButton.addActionListener(event -> sendHpUpdate());
        JButton sendDeathSavesButton = new JButton("Send Saves");
        sendDeathSavesButton.addActionListener(event -> sendDeathSaveUpdate());
        JButton fullPartyButton = new JButton("Full Party");
        fullPartyButton.addActionListener(event -> {
            for (PlayerCard card : playerCards) {
                card.setCurrent(card.getMax());
                card.clearDeathSaves();
            }
            sendHpUpdate();
            sendDeathSaveUpdate();
        });
        JButton downPartyButton = new JButton("Drop Party");
        downPartyButton.addActionListener(event -> {
            for (PlayerCard card : playerCards) {
                card.setCurrent(0);
            }
            sendHpUpdate();
        });
        bottom.add(fullPartyButton);
        bottom.add(downPartyButton);
        bottom.add(sendHpButton);
        bottom.add(sendDeathSavesButton);
        panel.add(bottom, BorderLayout.SOUTH);

        return panel;
    }

    private JPanel createAmbientPanel() {
        JPanel panel = new JPanel(new BorderLayout(12, 12));

        String[] labels = {
                "Water", "Fire", "Day", "Night", "Forest",
                "Candles", "Rain", "Snow", "Morning", "Evening",
                "Cherry", "Cyber", "Winter", "Typhoon", "Divine",
                "Thunder", "Purple", "Flashbang", "Off"
        };
        char[] effects = {
                'w', 'F', 'd', 'n', 't',
                'c', 'r', 's', 'm', 'e',
                'h', 'b', 'W', 'T', 'V',
                'U', 'u', 'f', 'X'
        };

        JPanel grid = new JPanel(new GridLayout(0, 4, 8, 8));
        for (int i = 0; i < labels.length; i++) {
            grid.add(createCommandButton(labels[i], DataStringBuilder.ambientString(effects[i])));
        }
        panel.add(grid, BorderLayout.CENTER);

        return panel;
    }

    private JPanel createRawPanel() {
        JPanel panel = new JPanel(new BorderLayout(8, 8));
        JTextField commandField = new JTextField("#PING#");
        JButton sendButton = new JButton("Send");
        sendButton.addActionListener(event -> sendCommand(commandField.getText().trim()));
        commandField.addActionListener(event -> sendCommand(commandField.getText().trim()));

        JPanel top = new JPanel(new BorderLayout(8, 8));
        top.add(commandField, BorderLayout.CENTER);
        top.add(sendButton, BorderLayout.EAST);
        panel.add(top, BorderLayout.NORTH);

        JTextArea examples = new JTextArea();
        examples.setEditable(false);
        examples.setText(String.join(System.lineSeparator(),
                "#PING#",
                "#A:w#",
                "#C:1#",
                "#C:0#",
                "#HP:40/40,60/40,18/40,0/40#",
                "#DS:1/0,0/2,3/0,0/3#",
                "#DSCLEAR#",
                "#DEMO#",
                "#DSTEST#",
                "#IDX:0-60,62-122,173-235,237-299#",
                "#OH#",
                "#TEST#"));
        panel.add(new JScrollPane(examples), BorderLayout.CENTER);
        return panel;
    }

    private JButton createCommandButton(String label, String command) {
        JButton button = new JButton(label);
        button.addActionListener(event -> sendCommand(command));
        return button;
    }

    private void refreshPorts() {
        portModel.removeAllElements();
        for (SerialPort port : ArduinoManager.getAvailablePorts()) {
            portModel.addElement(port);
        }
        log("Found " + portModel.getSize() + " serial port(s).");
    }

    private void connectSelectedPort() {
        SerialPort selectedPort = (SerialPort) portSelector.getSelectedItem();
        if (selectedPort == null) {
            log("No serial port selected.");
            return;
        }

        boolean connected = ArduinoManager.connectToBoard(selectedPort.getSystemPortName());
        log((connected ? "Connected to " : "Failed to connect to ") + selectedPort.getSystemPortName() + ".");
    }

    private void sendHpUpdate() {
        for (int player = 0; player < PLAYER_COUNT; player++) {
            playerHp[player][0] = playerCards[player].getCurrent();
            playerHp[player][1] = playerCards[player].getMax();
        }
        sendCommand(DataStringBuilder.hpString(playerHp, PLAYER_COUNT));
    }

    private void sendDeathSaveUpdate() {
        for (int player = 0; player < PLAYER_COUNT; player++) {
            deathSaves[player][0] = playerCards[player].getSuccesses();
            deathSaves[player][1] = playerCards[player].getFailures();
        }
        sendCommand(DataStringBuilder.deathSaveString(deathSaves, PLAYER_COUNT));
    }

    private void applyDeathSaveChange(PlayerCard card) {
        if (card.getCurrent() > 0) {
            card.setCurrent(0);
            sendHpUpdate();
        }
        sendDeathSaveUpdate();
    }

    private void sendCommand(String command) {
        if (command == null || command.isBlank()) {
            return;
        }
        if (!command.startsWith("#") || !command.endsWith("#")) {
            log("Skipped invalid command: " + command);
            return;
        }
        if (!ArduinoManager.hasConnections()) {
            log("No Arduino connected. Command not sent: " + command);
            return;
        }

        ArduinoManager.sendData(command);
        log("Sent " + command);
    }

    private void startSerialPolling() {
        if (serialPollTimer != null && serialPollTimer.isRunning()) {
            return;
        }

        serialPollTimer = new Timer(400, event -> {
            String incoming = ArduinoManager.readAvailableText();
            if (!incoming.isBlank()) {
                log("Arduino " + incoming.trim());
            }
        });
        serialPollTimer.start();
    }

    private void log(String message) {
        logArea.append(LocalTime.now().format(LOG_TIME) + "  " + message + System.lineSeparator());
        logArea.setCaretPosition(logArea.getDocument().getLength());
    }

    private class PlayerCard {
        private final JPanel panel = new JPanel(new GridBagLayout());
        private final JTextField nameField;
        private final JSpinner currentSpinner = new JSpinner(new SpinnerNumberModel(40, 0, 999, 1));
        private final JSpinner maxSpinner = new JSpinner(new SpinnerNumberModel(40, 1, 999, 1));
        private final JSpinner amountSpinner = new JSpinner(new SpinnerNumberModel(5, 1, 999, 1));
        private final JSpinner successSpinner = new JSpinner(new SpinnerNumberModel(0, 0, 3, 1));
        private final JSpinner failureSpinner = new JSpinner(new SpinnerNumberModel(0, 0, 3, 1));
        private final JLabel statusLabel = new JLabel("100%");
        private final JLabel saveStatusLabel = new JLabel("No saves");

        PlayerCard(int playerIndex) {
            panel.setBorder(BorderFactory.createTitledBorder("Player " + (playerIndex + 1)));

            nameField = new JTextField("Player " + (playerIndex + 1), 12);

            GridBagConstraints c = new GridBagConstraints();
            c.insets = new Insets(4, 4, 4, 4);
            c.anchor = GridBagConstraints.WEST;

            c.gridy = 0;
            add(c, 0, new JLabel("Name"));
            c.gridwidth = 3;
            add(c, 1, nameField);
            c.gridwidth = 1;
            add(c, 4, statusLabel);
            add(c, 5, saveStatusLabel);

            c.gridy = 1;
            add(c, 0, new JLabel("Current"));
            add(c, 1, currentSpinner);
            add(c, 2, new JLabel("Max"));
            add(c, 3, maxSpinner);
            add(c, 4, new JLabel("Amount"));
            add(c, 5, amountSpinner);

            c.gridy = 2;
            add(c, 0, createHpButton("Damage", () -> setCurrent(Math.max(0, getCurrent() - getAmount()))));
            add(c, 1, createHpButton("Heal", () -> {
                setCurrent(getCurrent() + getAmount());
                if (getCurrent() > 0) {
                    clearDeathSaves();
                    sendDeathSaveUpdate();
                }
            }));
            add(c, 2, createHpButton("Full", () -> {
                setCurrent(getMax());
                clearDeathSaves();
                sendDeathSaveUpdate();
            }));
            add(c, 3, createHpButton("Down", () -> setCurrent(0)));

            c.gridy = 3;
            add(c, 0, new JLabel("Passes"));
            add(c, 1, successSpinner);
            add(c, 2, new JLabel("Fails"));
            add(c, 3, failureSpinner);

            c.gridy = 4;
            add(c, 0, createDeathSaveButton("Pass Save", () -> setSuccesses(getSuccesses() + 1)));
            add(c, 1, createDeathSaveButton("Fail Save", () -> setFailures(getFailures() + 1)));
            add(c, 2, createDeathSaveButton("Stable", () -> {
                setSuccesses(3);
                setFailures(0);
            }));
            add(c, 3, createDeathSaveButton("Dead", () -> {
                setSuccesses(0);
                setFailures(3);
            }));
            JButton clearSavesButton = new JButton("Clear Saves");
            clearSavesButton.addActionListener(event -> {
                clearDeathSaves();
                sendDeathSaveUpdate();
            });
            add(c, 4, clearSavesButton);

            currentSpinner.addChangeListener(event -> updateStatus());
            maxSpinner.addChangeListener(event -> updateStatus());
            successSpinner.addChangeListener(event -> updateSaveStatus());
            failureSpinner.addChangeListener(event -> updateSaveStatus());
            updateStatus();
            updateSaveStatus();
        }

        private JButton createHpButton(String label, Runnable update) {
            JButton button = new JButton(label);
            button.addActionListener(event -> {
                update.run();
                sendHpUpdate();
            });
            return button;
        }

        private JButton createDeathSaveButton(String label, Runnable update) {
            JButton button = new JButton(label);
            button.addActionListener(event -> {
                update.run();
                applyDeathSaveChange(this);
            });
            return button;
        }

        private void add(GridBagConstraints c, int x, Component component) {
            c.gridx = x;
            panel.add(component, c);
        }

        int getCurrent() {
            return ((Number) currentSpinner.getValue()).intValue();
        }

        int getMax() {
            return ((Number) maxSpinner.getValue()).intValue();
        }

        int getAmount() {
            return ((Number) amountSpinner.getValue()).intValue();
        }

        int getSuccesses() {
            return ((Number) successSpinner.getValue()).intValue();
        }

        int getFailures() {
            return ((Number) failureSpinner.getValue()).intValue();
        }

        void setCurrent(int current) {
            currentSpinner.setValue(Math.max(0, current));
            updateStatus();
        }

        void setSuccesses(int successes) {
            successSpinner.setValue(Math.max(0, Math.min(3, successes)));
            updateSaveStatus();
        }

        void setFailures(int failures) {
            failureSpinner.setValue(Math.max(0, Math.min(3, failures)));
            updateSaveStatus();
        }

        void clearDeathSaves() {
            setSuccesses(0);
            setFailures(0);
        }

        private void updateStatus() {
            int max = Math.max(1, getMax());
            int current = getCurrent();
            int percent = (int) Math.floor((current * 100.0) / max);
            statusLabel.setText(percent + "%");
            statusLabel.setForeground(current > max ? new Color(64, 190, 255) : UIManager.getColor("Label.foreground"));
        }

        private void updateSaveStatus() {
            int successes = getSuccesses();
            int failures = getFailures();
            if (successes >= 3) {
                saveStatusLabel.setText("Stable");
                saveStatusLabel.setForeground(new Color(120, 255, 160));
            } else if (failures >= 3) {
                saveStatusLabel.setText("Dead");
                saveStatusLabel.setForeground(new Color(255, 80, 80));
            } else if (successes > 0 || failures > 0) {
                saveStatusLabel.setText(successes + " pass / " + failures + " fail");
                saveStatusLabel.setForeground(UIManager.getColor("Label.foreground"));
            } else {
                saveStatusLabel.setText("No saves");
                saveStatusLabel.setForeground(UIManager.getColor("Label.disabledForeground"));
            }
        }
    }
}
