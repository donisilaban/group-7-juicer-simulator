/*
 * Group 7
 * Members:
 * 1. Mikail Adisena - 2606779230
 * 2. Haekal Keiji - 2606778783 
 * 3. Doni Silaban - 2606792724
 * 4. Lyu Haoran - 2606899115 
 * Assignment: PA - Final Project
 * Description: Main menu and control loop for the Automatic Juicer Simulator.
 */

#include "juicer.h"

#include <stdio.h>

int main(void)
{
    Juicer juicer;
    int choice;
    int subChoice;
    bool running = true;

    initJuicer(&juicer);

    printf("============================================================\n");
    printf("                 AUTOMATIC JUICER SIMULATOR\n");
    printf("============================================================\n");
    printf("Group 7 | PA Final Project\n");
    printf("Motor estimate: %d W | Default timer: %d seconds\n", juicer.watts, juicer.duration_s);
    printf("\n1. Power ON\n0. Exit\n");

    while (running) {
        choice = readChoice("Choose an option: ", 0, 1);

        if (choice == INPUT_EOF || choice == 0) {
            printf("Simulator closed.\n");
            return 0;
        }

        if (choice == 1) {
            togglePower(&juicer);
            running = false;
        } else if (choice == INPUT_BLANK) {
            printf("Please enter 1 to Power ON or 0 to Exit.\n");
        }
    }

    while (juicer.mode != OFF) {
        showPanel(&juicer);
        choice = readChoice("Choose an option (Enter = run one second): ", 0, 11);

        if (choice == INPUT_EOF) {
            printf("End of input detected. Shutting down safely.\n");
            togglePower(&juicer);
            break;
        }

        if (choice == INPUT_BLANK) {
            runSecond(&juicer);
            continue;
        }

        if (choice == INPUT_INVALID) {
            continue;
        }

        switch (choice) {
            case 0:
                togglePower(&juicer);
                break;

            case 1:
                printf("\nSelect fruit:\n1. Apple\n2. Orange\n3. Pineapple\n");
                subChoice = readChoice("Fruit: ", 1, 3);
                if (subChoice >= 1 && subChoice <= 3) {
                    configure(&juicer,
                              (Fruit)(subChoice - 1),
                              juicer.speed,
                              juicer.duration_s);
                } else if (subChoice == INPUT_EOF) {
                    togglePower(&juicer);
                } else {
                    printf("Fruit selection cancelled.\n");
                }
                break;

            case 2:
                printf("\nSelect speed:\n1. LOW\n2. HIGH\n");
                subChoice = readChoice("Speed: ", 1, 2);
                if (subChoice >= 1 && subChoice <= 2) {
                    configure(&juicer,
                              juicer.fruit,
                              (Speed)(subChoice - 1),
                              juicer.duration_s);
                } else if (subChoice == INPUT_EOF) {
                    togglePower(&juicer);
                } else {
                    printf("Speed selection cancelled.\n");
                }
                break;

            case 3:
                subChoice = readChoice("Enter juicing duration (1-120 seconds): ", 1, 120);
                if (subChoice >= 1 && subChoice <= 120) {
                    configure(&juicer, juicer.fruit, juicer.speed, subChoice);
                } else if (subChoice == INPUT_EOF) {
                    togglePower(&juicer);
                } else {
                    printf("Duration update cancelled.\n");
                }
                break;

            case 4:
                startRun(&juicer, JUICING);
                break;

            case 5:
                startRun(&juicer, REVERSE);
                break;

            case 6:
                runSecond(&juicer);
                break;

            case 7:
                stopRun(&juicer);
                break;

            case 8:
                simulateJam(&juicer);
                break;

            case 9:
                printf("\nChute setting:\n1. OPEN\n2. CLOSED\n");
                subChoice = readChoice("Select chute state: ", 1, 2);
                if (subChoice == 1) {
                    setSafety(&juicer, true, juicer.pulp_full);
                } else if (subChoice == 2) {
                    setSafety(&juicer, false, juicer.pulp_full);
                } else if (subChoice == INPUT_EOF) {
                    togglePower(&juicer);
                } else {
                    printf("Chute setting cancelled.\n");
                }
                break;

            case 10:
                printf("\nPulp container setting:\n1. FULL\n2. EMPTY\n");
                subChoice = readChoice("Select pulp container state: ", 1, 2);
                if (subChoice == 1) {
                    setSafety(&juicer, juicer.chute_open, true);
                } else if (subChoice == 2) {
                    setSafety(&juicer, juicer.chute_open, false);
                } else if (subChoice == INPUT_EOF) {
                    togglePower(&juicer);
                } else {
                    printf("Pulp container setting cancelled.\n");
                }
                break;

            case 11:
                showHistory(juicer.history, juicer.history_count, juicer.watts);
                break;

            default:
                printf("Unknown menu option.\n");
                break;
        }
    }

    return 0;
}
