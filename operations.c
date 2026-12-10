/*
 * Group 7
 * Members:
 * 1. Mikail Adisena - 2606779230
 * 2. Haekal Keiji - 2606778783 
 * 3. Doni Silaban - 2606792724
 * 4. Lyu Haoran - 2606899115 
 * Assignment: PA - Final Project
 * Description: Juicing, reverse, timer, stop, and jam operations.
 */

#include "juicer.h"

#include <stdio.h>

void startRun(Juicer *j, Mode direction)
{
    if (j == NULL) {
        return;
    }

    if (j->mode != READY) {
        printf("The juicer must be READY before starting an operation.\n");
        return;
    }

    if (direction != JUICING && direction != REVERSE) {
        printf("Invalid operation direction.\n");
        return;
    }

    if (j->chute_open || j->pulp_full) {
        j->mode = SAFETY;
        printf("Start blocked: check that the chute is closed and the pulp container is not full.\n");
        return;
    }

    if (j->history_count >= HISTORY_CAPACITY) {
        printf("Start blocked: usage history is full. No more runs can be recorded.\n");
        return;
    }

    if (direction == JUICING && j->jammed) {
        printf("Start blocked: fruit is jammed. Use Reverse before juicing again.\n");
        return;
    }

    if (direction == REVERSE && !j->jammed) {
        printf("Reverse is only available when a jam has been detected.\n");
        return;
    }

    j->mode = direction;
    j->elapsed_s = 0;
    j->remaining_s = (direction == REVERSE) ? 2 : j->duration_s;

    if (direction == JUICING) {
        printf("Juicing started: %s fruit at %s speed for %d second(s).\n",
               fruit_names[j->fruit], speed_names[j->speed], j->remaining_s);
    } else {
        printf("Reverse started. The 2-second reverse cycle is running.\n");
    }
}

void runSecond(Juicer *j)
{
    Mode activeMode;

    if (j == NULL) {
        return;
    }

    if (j->mode != JUICING && j->mode != REVERSE) {
        printf("No active motor operation. Start juicing or reverse first.\n");
        return;
    }

    if (j->chute_open || j->pulp_full) {
        setSafety(j, j->chute_open, j->pulp_full);
        return;
    }

    activeMode = j->mode;
    if (j->remaining_s <= 0) {
        if (activeMode == REVERSE) {
            j->jammed = false;
        }
        stopRun(j);
        return;
    }

    j->elapsed_s++;
    j->remaining_s--;

    printf("%s: %d second(s) elapsed, %d second(s) remaining.\n",
           (activeMode == JUICING) ? "Juicing" : "Reverse",
           j->elapsed_s,
           j->remaining_s);

    if (j->remaining_s == 0) {
        if (activeMode == REVERSE) {
            j->jammed = false;
        } else {
            printf("Juicing process completed.\n");
        }
        stopRun(j);
    }
}

void stopRun(Juicer *j)
{
    Mode stoppedMode;

    if (j == NULL) {
        return;
    }

    if (j->mode != JUICING && j->mode != REVERSE) {
        printf("There is no active operation to stop.\n");
        return;
    }

    stoppedMode = j->mode;

    if (j->elapsed_s >= 1 && j->history_count < HISTORY_CAPACITY) {
        UsageRecord *record = &j->history[j->history_count];
        record->mode = stoppedMode;
        record->speed = (stoppedMode == REVERSE) ? SPEED_COUNT : j->speed;
        record->fruit = j->fruit;
        record->duration_s = j->elapsed_s;
        j->history_count++;
        printf("Usage record saved (%d second(s)).\n", j->elapsed_s);
    } else if (j->elapsed_s == 0) {
        printf("No usage record saved because the motor did not run for a full second.\n");
    }

    j->remaining_s = 0;
    j->elapsed_s = 0;
    j->mode = READY;

    if (stoppedMode == JUICING) {
        printf("Juicing stopped. Juicer returned to READY.\n");
    } else if (j->jammed) {
        printf("Reverse stopped before completion. The jam remains flagged. Juicer returned to READY.\n");
    } else {
        printf("Reverse completed and the jam is cleared. Juicer returned to READY.\n");
    }
}

void simulateJam(Juicer *j)
{
    if (j == NULL) {
        return;
    }

    if (j->mode != JUICING) {
        printf("A jam can only be simulated while JUICING.\n");
        return;
    }

    j->jammed = true;
    printf("Jam detected. The motor is stopping.\n");
    stopRun(j);
    printf("The juicer is READY but remains JAMMED. Select Reverse to clear the jam.\n");
}
