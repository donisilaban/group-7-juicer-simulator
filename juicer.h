/*
 * Group 7
 * Members:
 * 1. Mikail Adisena - 2606779230
 * 2. Haekal Keiji - 2606778783 
 * 3. Doni Silaban - 2606792724
 * 4. Lyu Haoran - 2606899115 
 * Assignment: PA - Final Project
 * Description: Shared declarations for the Automatic Juicer Simulator.
 */

#ifndef JUICER_H
#define JUICER_H

#include <stdbool.h>

#define HISTORY_CAPACITY 100
#define INPUT_EOF (-1)
#define INPUT_BLANK (-2)
#define INPUT_INVALID (-3)

typedef enum {
    OFF,
    READY,
    JUICING,
    REVERSE,
    SAFETY,
    MODE_COUNT
} Mode;

typedef enum {
    LOW,
    HIGH,
    SPEED_COUNT
} Speed;

typedef enum {
    APPLE,
    ORANGE,
    PINEAPPLE,
    FRUIT_COUNT
} Fruit;

typedef struct {
    Mode mode;
    Speed speed;
    Fruit fruit;
    int duration_s;
} UsageRecord;

typedef struct {
    char name[16];
    int watts;
    Mode mode;
    Speed speed;
    Fruit fruit;
    int duration_s;
    int remaining_s;
    int elapsed_s;
    bool chute_open;
    bool pulp_full;
    bool jammed;
    int history_count;
    UsageRecord history[HISTORY_CAPACITY];
} Juicer;

extern const char *const mode_names[MODE_COUNT];
extern const char *const speed_names[SPEED_COUNT];
extern const char *const fruit_names[FRUIT_COUNT];

void initJuicer(Juicer *j);
void showPanel(const Juicer *j);
int readChoice(const char *prompt, int min, int max);
void togglePower(Juicer *j);
void configure(Juicer *j, Fruit fruit, Speed speed, int seconds);
void startRun(Juicer *j, Mode direction);
void runSecond(Juicer *j);
void stopRun(Juicer *j);
void setSafety(Juicer *j, bool chuteOpen, bool pulpFull);
void simulateJam(Juicer *j);
void showHistory(const UsageRecord history[], int count, int watts);

#endif
