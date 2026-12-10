# Car Service Center: Phase 2 + Bonus

CMPS103 Data Structures and Algorithms, Fall 2026, Team T14

The full simulation: cars are loaded from an input file, go through the real rules of the
center, and an output file with all cars and statistics is created at the end.

## How to run

**Visual Studio:** open `CarServiceCenter.sln` and press **Ctrl+F5**.
**Other compilers:** `g++ -std=c++17 *.cpp -o CarServiceCenter`

The program asks for:
1. **Input file name**, e.g. `TestFiles/input1_small.txt`. If the file can't be opened, it asks again.
2. **Output file name**, e.g. `output1.txt`.
3. **Mode:** `1` = Interactive, `2` = Silent.

- **Interactive:** prints all lists each timestep. **N** = next timestep, **E** = go to the end.
- **Silent:** prints only `Simulation Starts in Silent mode ...` and `Simulation ends, Output file created`.
- The output file is **always** created, in both modes.

In Visual Studio, file names are relative to the project folder (where the `.sln` is).

## Input file format

```
N_DU N_MU N_EU N_WU      bays in each unit (each must be at least 1)
WB_Cap                   capacity of each wash bay
Pcancel Presc            cancel / reschedule probabilities (0..100)
M                        number of cars
VT CID PT DD             one line per car, sorted by VT  (CID may be 12 or C12)
```

`TestFiles/` has the 6 sample inputs `File1.txt` .. `File6.txt` (100, 150, 200, 250, 300, 350 cars),
their output files `File1_output.txt` .. `File6_output.txt`, and `Test_description.txt`, which says
what each file tests. File1 illustrates cancellation and rescheduling; File6 tests the most scenarios.

## Output file format

One line per car, sorted **descending by finish time**: `FT CID PT VT TW TS State`
(`F` = finished, `C` = cancelled), then the statistics block.

## Each timestep, in this order

1. **Finish services:** cars whose service ended leave their bay. If services remain, they go to
   the next waiting list; if not, they go to **FNSH**.
2. **Finish diagnosis:** cars leave their diagnosis bay and get random services (1–3 different types,
   durations 1–10) and a random **SS/FS** type. With probability **Pcancel** they cancel; otherwise
   they go to a waiting list.
3. **Arrivals:** cars with `VT = current timestep` leave **IDLE**: `VT < PT` → **ERLY**, `VT > PT` →
   **LATE**, `VT = PT` → **REDY** (on-time).
4. **Rescheduling:** with probability **Presc**, a random **ERLY** car gets a new PT (later than the
   old one) and a new VT (after the current timestep) and goes back to **IDLE** in VT order.
5. **Late cancellation:** with probability **Pcancel**, a random **LATE** car (any position) cancels.
6. **Early cars:** ERLY cars whose PT has come move to REDY. If REDY is empty and no on-time car
   arrived this timestep, up to **3** cars from the top of ERLY move to REDY.
7. **Late cars:** a late car moves to REDY after **3 on-time cars** entered REDY while it was waiting.
   At most **2** late cars move per timestep.
8. **Diagnosis:** each free diagnosis bay takes a car from REDY for **DD** timesteps.
9. **Services:** each free bay takes the first car from its waiting list (FCFS) for that service's
   duration. A wash bay takes cars until it is full.
10. **Bay busy time** is updated for utilization.

**Waiting list choice:** an **SS** car joins the list of its next service in order. An **FS** car joins,
among its remaining services, the list with the **minimum total service time**.

## Choices where the description leaves room

- **Probabilities:** a random number 1–100 is drawn; the event happens if it is ≤ the probability.
  So 0 means never and 100 means always.
- **On-time cars for the late rule:** on-time arrivals and early cars that reach their PT. Early cars
  moved by the "REDY is empty" exception don't count.
- **No more on-time cars:** once IDLE and ERLY are both empty, no on-time car can ever arrive again,
  so late cars move without the 3-car condition (still at most 2 per timestep). Otherwise they would
  wait forever and the simulation would never end.
- **TW / TS:** TS = time inside service bays. TW = FT − VT − TS, so diagnosis time counts as
  waiting, as the definition says ("not in a service bay"). For a rescheduled car, VT is its new VT.
- **Averages** (TW, TS, SS/FS WT) are over **finished** cars. Cancelled cars are in the rates.
- **Bay utilization:** a bay is busy in a timestep if at least one car is inside it (for wash bays
  too). Utilization = busy timesteps / (total simulation time × number of bays).

## Project rules followed

- Every data structure is the **lab code** (`DS/`) or a class **derived** from it (`Lists/`).
- The only edits to the lab code are the ones Appendix A allows: a counter, `getCount()` and `print()`.
- The lab `ArrayStack` holds at most 100 items, so **CNCL** and **FNSH** use `CarStack`, a stack
  derived from the lab `LinkedQueue` (push at the front, pop from the front).
- The UI prints the whole timestep screen in one function, `PrintTimestepScreen`, which takes the
  lists as references. The UI never reads or writes files; `Center` does.
- **No STL, no global variables, no `friend`.** Constants are enum values in `Defs.h`.
- **Lists of pointers:** each car and bay is allocated once.
- The lists match the instructors' Recommended DS sheet.

## Bonus features (branch `phase2-bonus`)

All 3 bonus features are implemented. Input files without bonus data still work exactly as before.

### Input file additions
```
N_DU N_MU N_EU N_WU
WB_Cap
Pcancel Presc
N_RB RB_Speed            OPTIONAL: number of rescue bays, km per timestep
M
VT CID PT DD [TYPE [VALUE]]
```
`TYPE` at the end of a car line: nothing or `N` = normal, `V level` = VIP (level 1..3),
`C` = combo, `R distance` = remote car (distance in km; its PT is set to its VT).
`TestFiles/File7_bonus.txt` uses all of them.

### VIP cars (3%)
- VIP cars skip ERLY/LATE: at arrival they go straight to the **VIP REDY** list. They are never
  cancelled or rescheduled.
- Dedicated lists `VIP_REDY`, `VIP_MU`, `VIP_EU`, `VIP_WU` (`VIPList`, derived from the lab priQueue).
  Bays always take VIP cars before normal cars.
- Priority from 3 factors: **VIP level** (from the input file), **time it entered the list**
  (earlier first, so no VIP car starves), and **job length** (DD or service duration, shorter first):
  `priority = level × 100000 − enterTime × 100 − duration`.
- FS VIP cars pick the VIP waiting list with the fewest cars.

### COMBO multi-bay overhaul (3%)
- A combo car goes through arrival and diagnosis like a normal car. Diagnosis gives it **one combo
  service** (random duration) instead of a service list.
- It waits in **COMBO_WAIT** (FCFS) and starts only when a **mechanical and an electrical bay are both
  free at the same timestep**. It holds both bays for the whole service, then finishes.
- Order at each timestep: VIP cars → combo cars → normal cars.

### Mobile Service Van & Rescue Unit (4%)
- A remote car (VT = PT = request time) waits in the **RMOT** list (FCFS) for a free rescue bay (RB).
- Travel time = ⌈distance / RB_Speed⌉. The RB drives to the car, serves it on the spot (random service
  time) and drives back. The car finishes when the service ends; the RB is free again after the
  return trip (**RB_RETURNING** list, ordered by return time).
- Remote cars never go through diagnosis, and never cancel or reschedule.

### Screen and output file
- The screen has a **BONUS** section: VIP lists (VIP cars are marked `*`), COMBO waiting list,
  RMOT list, free RBs and cars being rescued. A combo car in service prints both bays: `[C4, M1+E2]`.
- The output file has an extra **Type** column (`N`, `VIP1..3`, `COMBO`, `REMOTE`) and a
  **Bonus Statistics** block: average waiting time per car type, average rescue response time
  and RB utilization.
