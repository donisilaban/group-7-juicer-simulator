/*
 * Group 7
 * Members:
 * 1. Mikail Adisena - 2606779230
 * 2. Haekal Keiji - 2606778783 
 * 3. Doni Silaban - 2606792724
 * 4. Lyu Haoran - 2606899115 
 * Assignment: PA - Final Project
 * Description: Initialization, status display, power control, and configuration.
 */

#include "juicer.h"

#include <stdio.h>
#include <string.h>

const char *const mode_names[MODE_COUNT] = {
    "OFF",
    "READY",
    "JUICING",
    "REVERSE",
    "SAFETY"
};

const char *const speed_names[SPEED_COUNT] = {
    "LOW",
    "HIGH"
};

const char *const fruit_names[FRUIT_COUNT] = {
    "Apple",
    "Orange",
    "Pineapple"
};

void initJuicer(Juicer *j)
{
    if (j == NULL) {
        return;
    }

    strcpy(j->name, "Juicer");
    j->watts = 150;
    j->mode = OFF;
    j->speed = LOW;
    j->fruit = APPLE;
    j->duration_s = 10;
    j->remaining_s = 0;
    j->elapsed_s = 0;
    j->chute_open = false;
    j->pulp_full = false;
    j->jammed = false;
    j->history_count = 0;
}

void showPanel(const Juicer *j)
{
    const char *modeText;
    const char *speedText;
    const char *fruitText;

    if (j == NULL) {
        return;
    }

    modeText = (j->mode >= OFF && j->mode < MODE_COUNT)
                   ? mode_names[j->mode]
                   : "UNKNOWN";
    speedText = (j->speed >= LOW && j->speed < SPEED_COUNT)
                    ? speed_names[j->speed]
                    : "UNKNOWN";
    fruitText = (j->fruit >= APPLE && j->fruit < FRUIT_COUNT)
                    ? fruit_names[j->fruit]
                    : "UNKNOWN";

    printf("\n============================================================\n");
    printf("                 AUTOMATIC JUICER SIMULATOR\n");
    printf("============================================================\n");
    printf("Appliance       : %s\n", j->name);
    printf("Power           : %d W\n", j->watts);
    printf("Mode            : %s\n", modeText);
    printf("Fruit           : %s\n", fruitText);
    printf("Speed           : %s\n", speedText);
    printf("Configured time : %d second(s)\n", j->duration_s);
    printf("Time remaining  : %d second(s)\n", j->remaining_s);
    printf("Elapsed time    : %d second(s)\n", j->elapsed_s);
    printf("Chute           : %s\n", j->chute_open ? "OPEN" : "CLOSED");
    printf("Pulp container  : %s\n", j->pulp_full ? "FULL" : "EMPTY / AVAILABLE");
    printf("Jam status      : %s\n", j->jammed ? "JAMMED" : "CLEAR");
    printf("Safety status   : %s\n",
           (j->mode == SAFETY || j->chute_open || j->pulp_full) ? "UNSAFE / LOCKED" : "SAFE");
    printf("History entries : %d / %d\n", j->history_count, HISTORY_CAPACITY);
    printf("------------------------------------------------------------\n");
    printf(" 0. Power OFF and exit\n");
    printf(" 1. Select fruit (Apple / Orange / Pineapple)\n");
    printf(" 2. Set speed (LOW / HIGH)\n");
    printf(" 3. Set juicing duration (1-120 seconds)\n");
    printf(" 4. Start juicing\n");
    printf(" 5. Reverse direction (only when jammed)\n");
    printf(" 6. Run one second\n");
    printf(" 7. Stop current operation\n");
    printf(" 8. Simulate fruit jam\n");
    printf(" 9. Set chute OPEN / CLOSED\n");
    printf("10. Set pulp container FULL / EMPTY\n");
    printf("11. Show usage history and statistics\n");
    printf("------------------------------------------------------------\n");
    printf("Tip: Press Enter without typing a number to run one second.\n");
}

void togglePower(Juicer *j)
{
    if (j == NULL) {
        return;
    }

    if (j->mode == OFF) {
        if (j->chute_open || j->pulp_full) {
            j->mode = SAFETY;
            printf("Power is ON, but the juicer is locked in SAFETY.\n");
        } else {
            j->mode = READY;
            printf("Power is ON. Juicer is READY.\n");
        }
        return;
    }

    if (j->mode == JUICING || j->mode == REVERSE) {
        stopRun(j);
    }

    j->remaining_s = 0;
    j->elapsed_s = 0;
    j->mode = OFF;
    printf("Power is OFF. Juicer simulator is shutting down.\n");
}

void configure(Juicer *j, Fruit fruit, Speed speed, int seconds)
{
    if (j == NULL) {
        return;
    }

    if (j->mode != READY) {
        printf("Settings can only be changed while the juicer is READY.\n");
        return;
    }

    if (fruit < APPLE || fruit >= FRUIT_COUNT) {
        printf("Invalid fruit selection. Settings were not changed.\n");
        return;
    }

    if (speed < LOW || speed >= SPEED_COUNT) {
        printf("Invalid speed selection. Settings were not changed.\n");
        return;
    }

    if (seconds < 1 || seconds > 120) {
        printf("Duration must be between 1 and 120 seconds.\n");
        return;
    }

    j->fruit = fruit;
    j->speed = speed;
    j->duration_s = seconds;

    printf("Settings updated: %s, %s speed, %d second(s).\n",
           fruit_names[j->fruit], speed_names[j->speed], j->duration_s);
}
