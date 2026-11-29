# OS Lab (AI52) — Exam Programs

#1 in Bash, #2–12 in C++. Written to be short and memorizable.

## Run

```bash
bash 01a_even_odd.sh                 # use bash, not sh (sh is dash on Ubuntu)
g++ 03_fcfs.cpp -o a && ./a          # any .cpp
```

## Learn these once, reuse everywhere

**Scheduling (#3–7)**: input and output blocks are identical in all five (Priority also reads `pr`, Round Robin also reads the quantum `tq`). The middle is a "pick the best process" loop:

```
pick p: rt[p] > 0 && at[p] <= t && smallest ___
```

| Program | Smallest ___ | Run step |
|---|---|---|
| FCFS | `at` (arrival) | whole burst: `t += bt[p]` |
| SJF | `bt` (burst) | whole burst |
| Priority | `pr` (lower = higher) | whole burst |
| SRTF | `rt` (remaining) | 1 unit: `t++; rt[p]--` |
| Round Robin | — uses a `queue` | `min(tq, rt[p])`, then re-queue |

Formulas: `TAT = CT - AT`, `WT = TAT - BT`.

**First Fit vs Best Fit (#11–12)**: differ by one condition: `b == -1` (take first) vs `(b == -1 || block[j] < block[b])` (take smallest).

**Banker's (#10)**: `need = max - alloc` (printed). Repeatedly find a process with `need <= avail`, add its `alloc` to `avail`, mark done. If a full pass finds none → unsafe.

**Producer–Consumer (#8)**: menu-driven, same as the manual. Textbook order:
producer `wait(empty) wait(mutex) … signal(mutex) signal(full)`, consumer `wait(full) wait(mutex) … signal(mutex) signal(empty)`.

## Sample inputs (expected answers)

| Program | Input | Expected |
|---|---|---|
| FCFS | `3` / `0 24` `0 3` `0 3` | avg WT 17 |
| SJF | `4` / `0 8` `1 4` `2 9` `3 5` | avg WT 7.75 |
| SRTF | same as SJF | avg WT 6.5 |
| Priority | `5` / `0 10 3` `0 1 1` `0 2 4` `0 1 5` `0 5 2` | avg WT 8.2 |
| Round Robin | `3` / `0 24` `0 3` `0 3` / q=`4` | avg WT 5.67 |
| Banker's | `5 3`; alloc rows `0 1 0` `2 0 0` `3 0 2` `2 1 1` `0 0 2`; max rows `7 5 3` `3 2 2` `9 0 2` `2 2 2` `4 3 3`; avail `3 3 2` | safe: P1 P3 P4 P0 P2 |
| First Fit | blocks `100 500 200 300 600`; procs `212 417 112 426` | B2 B5 B3, P4 not allocated |
| Best Fit | same | B4 B2 B3 B5 |

## Where the lab manual (Oct 2024 edition) is wrong — expect different output

| Program | Input | Manual says | Correct (these programs) |
|---|---|---|---|
| SRTF | `0 8` `1 4` `2 9` `3 5` | avg WT 18 | avg WT 6.5 |
| Round Robin | `0 5` `1 3` `2 1` `3 2` `4 3`, q=2 | avg WT 5.40 | avg WT 5.80 |
| Leap year | 1900 | leap year | not a leap year |

The manual's FCFS/SJF/Priority have no arrival times; enter `0` for every arrival to get the manual's numbers.

## Assumptions

- **1e**: splits a sentence into words, then joins them with `-` (same as the manual).
- **2**: asks for a directory name (enter `.` for the current one).
- **6**: non-preemptive; lower number = higher priority.
- **8**: menu-driven simulation with integer semaphores (as in the manual); buffer size 3.
- **9**: one file: child writes into shared memory, parent waits and reads (the manual uses one process, no fork).
- **10**: safety algorithm only (no resource-request part).
- **Ties** (equal burst / priority / remaining time): the process entered first wins.
- **Round Robin**: a process arriving exactly when a slice ends is queued *before* the preempted one.
- No Gantt chart printed.
- `#include <bits/stdc++.h>` needs g++ (standard on Linux labs).
