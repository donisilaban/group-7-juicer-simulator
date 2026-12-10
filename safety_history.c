/*
 * Group 7
 * Members:
 * 1. Mikail Adisena - 2606779230
 * 2. Haekal Keiji - 2606778783 
 * 3. Doni Silaban - 2606792724
 * 4. Lyu Haoran - 2606899115 
 * Assignment: PA - Final Project
 * Description: Mandatory safety lockout and usage history statistics.
 */

#include "juicer.h"

#include <stdio.h>

void setSafety(Juicer *j, bool chuteOpen, bool pulpFull)
{
    bool unsafe;

    if (j == NULL) {
        return;
    }

    if (j->mode == OFF) {
        printf("Safety settings can only be changed while the juicer is powered on.\n");
        return;
    }

    j->chute_open = chuteOpen;
    j->pulp_full = pulpFull;
    unsafe = j->chute_open || j->pulp_full;

    if (unsafe) {
        if (j->mode == JUICING || j->mode == REVERSE) {
            printf("SAFETY CONDITION DETECTED. Motor stops immediately.\n");
            stopRun(j);
        }

        j->mode = SAFETY;
        printf("SAFETY LOCKOUT: %s; pulp container is %s.\n",
               j->chute_open ? "chute OPEN" : "chute CLOSED",
               j->pulp_full ? "FULL" : "not full");
        printf("Close the chute and empty the pulp container to recover.\n");
        return;
    }

    if (j->mode == SAFETY) {
        j->mode = READY;
        printf("Safety conditions cleared. Juicer returned to READY.\n");
    } else {
        printf("Safety settings updated. Both mandatory safety conditions are clear.\n");
    }
}

void showHistory(const UsageRecord history[], int count, int watts)
{
    int i;
    int totalSeconds = 0;
    double energyKWh;

    printf("\n==================== USAGE HISTORY ====================\n");

    if (count < 0) {
        count = 0;
    }
    if (count > HISTORY_CAPACITY) {
        count = HISTORY_CAPACITY;
    }
    if (count > 0 && history == NULL) {
        printf("History data is unavailable.\n");
        printf("=======================================================\n");
        return;
    }

    if (count <= 0) {
        printf("No completed motor runs have been recorded yet.\n");
        printf("=======================================================\n");
        printf("Number of uses : 0\n");
        printf("Total time     : 0 second(s)\n");
        printf("Estimated energy: 0.000000 kWh\n");
        return;
    }

    printf("No.  Operation  Fruit       Speed  Duration\n");
    printf("-------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        const char *modeText;
        const char *fruitText;
        const char *speedText;

        modeText = (history[i].mode == REVERSE) ? "REVERSE" : "JUICING";
        fruitText = (history[i].fruit >= APPLE && history[i].fruit < FRUIT_COUNT)
                        ? fruit_names[history[i].fruit]
                        : "Unknown";

        if (history[i].mode == REVERSE) {
            speedText = "N/A";
        } else {
            speedText = (history[i].speed >= LOW && history[i].speed < SPEED_COUNT)
                            ? speed_names[history[i].speed]
                            : "N/A";
        }

        printf("%-4d %-10s %-11s %-6s %d s\n",
               i + 1,
               modeText,
               fruitText,
               speedText,
               history[i].duration_s);
        totalSeconds += history[i].duration_s;
    }

    energyKWh = ((double)watts * (double)totalSeconds) / 3600000.0;

    printf("-------------------------------------------------------\n");
    printf("Number of uses  : %d\n", count);
    printf("Total usage time: %d second(s)\n", totalSeconds);
    printf("Estimated energy: %.6f kWh\n", energyKWh);
    printf("=======================================================\n");
}
