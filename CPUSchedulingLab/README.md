# CPU Scheduling Simulation

A C++ implementation of five classic CPU scheduling algorithms.

## Algorithms

| Algorithm | Type |
|---|---|
| FCFS | Non-preemptive |
| SJF | Shortest burst time first |
| SRTN | Preemptive SJF |
| Round Robin | Fixed time quantum |
| Lottery | Ticket-based probabilistic |

## Setup & Run

**Requirements:** G++ and Ubuntu/WSL

```bash
# Install build tools
sudo apt update && sudo apt install build-essential

# Compile
g++ -o scheduler scheduler.cpp

# Run
./scheduler
```
