# SimOS - Operating System Simulation

A C++ simulation of several core operating system concepts including CPU scheduling, process management, memory management, and disk scheduling.

---

## Overview

SimOS simulates how an operating system manages processes, CPU scheduling, memory, and disk I/O. Rather than interacting with real hardware, the project models the behavior of an operating system using C++ data structures.

The simulator supports:

- Round-Robin CPU Scheduling
- Process creation and termination
- Parent-child process relationships
- Zombie processes
- Cascading process termination
- Process waiting
- FIFO Disk Scheduling
- Paging-based memory management
- Least Recently Used (LRU) page replacement

The implementation follows the assignment specification and uses standard C++ containers such as:

- `std::vector`
- `std::deque`
- `std::unordered_map`

---

# Features

## CPU Scheduling

The simulator implements Round-Robin scheduling.

- One process may use the CPU at a time.
- Newly created processes enter the ready queue if the CPU is busy.
- The ready queue follows First-In First-Out (FIFO) ordering.
- When a timer interrupt occurs, the current process moves to the back of the ready queue.

---

## Process Management

Each process receives a unique Process ID (PID).

The simulator supports:

- Creating new processes
- Forking child processes
- Parent-child relationships
- Waiting for child processes
- Zombie processes
- Cascading termination

PIDs begin at 1 and are never reused.

---

## Memory Management

Memory is simulated using paging.

Features include:

- Logical addresses converted into page numbers
- Pages loaded into RAM frames
- Lowest numbered free frame selected first
- Least Recently Used (LRU) replacement when memory is full

Each frame stores:

- PID
- Page Number
- Last access timestamp

---

## Disk Scheduling

Each disk operates independently.

Disk scheduling uses First Come First Served (FIFO).

A process requesting disk I/O:

1. Leaves the CPU immediately.
2. Starts using the disk if it is idle.
3. Otherwise joins the disk queue.

When a disk finishes a job, the completed process returns to the ready queue.

---

# Public Interface

The `SimOS` class provides the following functions.

| Function | Description |
|----------|-------------|
| `SimOS()` | Initializes the simulator with a specified number of disks, RAM size, and page size. |
| `NewProcess()` | Creates a new process. |
| `SimFork()` | Forks the currently running process. |
| `SimExit()` | Terminates the running process and performs cascading termination when necessary. |
| `SimWait()` | Makes the running process wait for one of its children. |
| `TimerInterrupt()` | Simulates expiration of a CPU time slice. |
| `DiskReadRequest()` | Sends the current process to perform disk I/O. |
| `DiskJobCompleted()` | Finishes a disk request and returns the process to the ready queue. |
| `AccessMemoryAddress()` | Simulates access to a logical memory address. |
| `GetCPU()` | Returns the PID currently using the CPU. |
| `GetReadyQueue()` | Returns the current ready queue. |
| `GetMemory()` | Returns all occupied memory frames. |
| `GetDisk()` | Returns the process currently using a disk. |
| `GetDiskQueue()` | Returns the waiting queue for a disk. |

---

# Internal Data Structures

The simulator internally maintains:

### Process Table

Stores information about every process:

- PID
- Parent PID
- Child processes
- Waiting state
- Zombie state

Implemented using:

```cpp
std::unordered_map<int, Process>
```

---

### Ready Queue

Stores runnable processes waiting for the CPU.

Implemented using:

```cpp
std::deque<int>
```

---

### Disk Queues

Each disk contains:

- Current disk request
- FIFO waiting queue

Implemented using:

```cpp
std::vector<Disk>
```

---

### Memory Frames

Represents physical memory.

Each frame stores:

- PID
- Page Number
- LRU timestamp

Implemented using:

```cpp
std::vector<Frame>
```

---

# Exception Handling

The simulator follows the assignment specification by throwing exceptions when invalid operations occur.

### std::logic_error

Thrown when an operation requires a running process but the CPU is idle.

Examples include:

- `SimFork()`
- `SimExit()`
- `SimWait()`
- `TimerInterrupt()`
- `DiskReadRequest()`
- `AccessMemoryAddress()`

---

### std::out_of_range

Thrown when an invalid disk number is requested.

---

# Example

```cpp
#include "SimOS.hpp"

int main()
{
    SimOS os(2, 16000000000ULL, 4000);

    os.NewProcess();
    os.NewProcess();

    os.DiskReadRequest(0, "example.txt");

    std::cout << os.GetCPU() << std::endl;

    return 0;
}
```

---

# Building

Compile using g++ with C++20:

```bash
g++ -std=c++20 *.cpp -o runme
```

Run:

```bash
./runme
```

---

# Testing

The project includes a custom test driver that verifies:

- Process creation
- Round-robin scheduling
- Forking
- Waiting
- Zombie processes
- Cascading termination
- Disk requests
- Disk completion
- Memory allocation
- LRU page replacement
- Exception handling

---

# Concepts Demonstrated

This project demonstrates practical implementations of:

- Object-Oriented Programming
- Process Scheduling
- Operating System Process Management
- Paging
- Virtual Memory
- Least Recently Used (LRU) Algorithms
- FIFO Scheduling
- Trees (Parent/Child Processes)
- Hash Tables
- Queues
- Deques
- Exception Handling
- Recursive Algorithms

---

# Author

-Ishfar Mannan

Computer Science Student  
Hunter College (CUNY)