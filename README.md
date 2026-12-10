# Group 7 — Automatic Juicer Simulator

## Project Description

The Automatic Juicer Simulator is a text-based application developed using the C programming language. It simulates the main operations of an automatic cold-press juicer, including power control, fruit selection, speed adjustment, juicing, reverse operation, safety conditions, and usage history.

## Group Members

1. Mikail Adisena — 2606779230
2. Haekal Keiji — 2606778783
3. Doni Silaban — 2606792724
4. Lyu Haoran — 2606899115

## Source Files

| File | Description |
|---|---|
| `main.c` | Main program and menu control. |
| `juicer.h` | Structures, enumerations, constants, and function prototypes. |
| `juicer.c` | Appliance initialization, display, power, and configuration. |
| `input.c` | User input handling and validation. |
| `operations.c` | Juicing, reverse, countdown, and stopping operations. |
| `safety_history.c` | Safety handling, jam simulation, and usage history. |

## Compilation

Compile the program using GCC from the project root directory:

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c juicer.c input.c operations.c safety_history.c -o juicer_simulator.exe
```

## Running the Program

For Windows PowerShell:

```powershell
.\juicer_simulator.exe
```

## Main Features

- Power ON and OFF control.
- Fruit selection: Apple, Orange, and Pineapple.
- Motor speed selection: LOW and HIGH.
- Adjustable juicing duration.
- One-second time simulation.
- Reverse operation for simulated fruit jams.
- Feed chute and pulp container safety conditions.
- Usage history and energy consumption statistics.
- Input validation.

## Demo Video

Video link (3–5 minutes): 

## GitHub Repository

https://github.com/donisilaban/group-7-juicer-simulator

## Final Version

Git tag: `v1.0`