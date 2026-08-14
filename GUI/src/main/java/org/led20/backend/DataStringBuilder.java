package org.led20.backend;

public class DataStringBuilder {
    // Data strings start and end with '#'

    public static String nonCombatString(char currentEffect) {
        String dataString = ambientString(currentEffect);
        System.out.println("Data string: " + dataString);
        return dataString;
    }

    public static String ambientString(char currentEffect) {
        return "#A:" + currentEffect + "#";
    }

    public static String combatModeString(boolean enabled) {
        return enabled ? "#C:1#" : "#C:0#";
    }

    public static String playerCountString(int playerCount) {
        return "#N:" + playerCount + "#";
    }

    public static String hpString(int[][] playerHp, int playerCount) {
        StringBuilder dataString = new StringBuilder("#HP:");
        for (int player = 0; player < playerCount; player++) {
            if (player > 0) {
                dataString.append(',');
            }
            dataString.append(playerHp[player][0]).append('/').append(playerHp[player][1]);
        }
        dataString.append('#');
        return dataString.toString();
    }

    public static String deathSaveString(int[][] deathSaves, int playerCount) {
        StringBuilder dataString = new StringBuilder("#DS:");
        for (int player = 0; player < playerCount; player++) {
            if (player > 0) {
                dataString.append(',');
            }
            dataString.append(deathSaves[player][0]).append('/').append(deathSaves[player][1]);
        }
        dataString.append('#');
        return dataString.toString();
    }

    public static String indexString(String ranges) {
        return "#IDX:" + ranges + "#";
    }

    public String combatString() {
        return combatModeString(true);
    }
}

// OLD:
// String portWriteString = "";

// // TODO: remove dev variables
// char numPlayers = 8;
// byte[] playerHPPercentage = { 100, 100, 100, 100, 100, 100, 100, 100 };
// byte[][] deathSaves = {{}};
// int[] separatorIndices = {0,0,0,44,45,89,90,134,185,218,219,252,253,286,287,320}; // NEW FOR TABLE V3 (NO END HEALTH BAR)

// portWriteString += "S";
// portWriteString += "*";

// // combat mode?
// if (combatMode) {
//     portWriteString += "C" + "t" + "*";
// } else {
//     portWriteString += "C" + "f" + "*";
// }

// // current effect
// portWriteString += "E" + effect + "*";

// portWriteString += "N";
// portWriteString += numPlayers;
// portWriteString += "*";

// // player hp percentages
// portWriteString += "P";
// for (int i = 0; i < numPlayers; i++) {
//     portWriteString += playerHPPercentage[i] + ",";
// }
// portWriteString += "*";

// // death saving throws
// portWriteString += "D";
// for (int i = 0; i < numPlayers; i++) {
//     portWriteString += deathSaves[i][0];
//     portWriteString += deathSaves[i][1];
//     portWriteString += ",";
// }
// portWriteString += "*";

// // white separator led indices
// portWriteString += "I";
// // is numPlayers+1 to include future DM health bar
// // for (int i = 0; i < 2 * (numPlayers + 1); i++) {
// //     portWriteString += separatorIndices[i];
// //     portWriteString += ",";
// // }
// // portWriteString += separatorString;
// portWriteString += "";
// portWriteString += "*";

// // player conditions
// portWriteString += "T0,";
// // for (int i = 1; i <= numPlayers; i++) {
// //     portWriteString += playerConditions[i] + ",";
// // }

// portWriteString += "*";

// // delimiters
// portWriteString += "#";
// portWriteString += '\0';
// // print and write to port
// System.out.print("DATA:\t");
// System.out.println(portWriteString);
// System.out.println("Writing to port...");
