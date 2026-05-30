# MANET Network Controller & Nodes

A lightweight simulation of a centralized network controller that manages ad‑hoc nodes, computes shortest paths (BFS) over a given topology, and updates routes dynamically when nodes fail.

## Features
- Reads network topology from `topology.txt`
- Finds shortest path from node **A** to **D** using BFS
- Sends route updates to all active nodes via **Unix message queues**
- User can query any node for its current route
- Simulate node failure (battery low) – controller recomputes route excluding dead nodes
- All nodes receive the new route automatically

## Files
| File           | Description |
|----------------|-------------|
| `controller.c` | Central controller: loads topology, runs BFS, sends messages, handles user input |
| `node.c`       | Node process: receives route updates, prints route, exits on command |
| `network.h`    | Shared header with message queue structures |
| `topology.txt` | Graph definition (edges between nodes) |
| `run.sh`       | Bash script to compile and start all components |

## Requirements
- **Linux / Unix** (message queues require POSIX IPC) – also works on WSL
- GCC compiler
- Standard C libraries (no extra dependencies)

## Compilation & Execution

### 1. Compile manually
```bash
gcc node.c -o node
gcc controller.c -o controller
