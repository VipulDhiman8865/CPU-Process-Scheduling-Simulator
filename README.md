# CPU Process Scheduling Simulator

A C++ based CPU Process Scheduling Simulator implementing the **Round Robin (RR) Scheduling Algorithm** with file-based input, process management, CPU performance metrics, input validation, and Gantt chart visualization.

## Features

- **Round Robin Scheduling:** Implements preemptive CPU scheduling using a FIFO ready queue.
- **File Handling:** Reads process information and time quantum from `processes.txt`.
- **Arrival Time Management:** Handles processes arriving at different times.
- **CPU Idle Time:** Detects and displays CPU idle periods when no process is available.
- **Gantt Chart:** Displays the process execution sequence with a timeline.
- **Performance Metrics:** Calculates:
  - Start Time (ST)
  - Completion Time (CT)
  - Waiting Time (WT)
  - Turnaround Time (TAT)
  - Average Waiting Time
  - Average Turnaround Time
  - CPU Utilization Percentage
- **Input Validation:** Handles invalid process counts, time quantum, duplicate process IDs, invalid arrival and burst times, missing records, and extra input data.
- **Object-Oriented Design:** Uses a `Process` class with encapsulated attributes and member functions.

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- Standard Template Library (STL)
- Queue
- Vector
- File Handling

## Project Structure

```text
CPU-Process-Scheduling-Simulator/
│
├── processro.cpp
├── processes.txt
├── .gitignore
└── README.md
```

## Input Format

The simulator reads process details from `processes.txt`.

**Format:**

```text
Number_of_Processes
Time_Quantum
Process_ID Arrival_Time Burst_Time
```

**Example:**

```text
3
2
1 0 5
2 2 3
3 4 2
```

**Explanation:**
- `3` represents the number of processes.
- `2` represents the time quantum.
- Each subsequent line contains Process ID, Arrival Time, and Burst Time.

## How to Compile and Run

### Prerequisites

- GCC / MinGW C++ compiler
- C++14 or later

### Windows (MinGW)

```bash
g++ processro.cpp -o processro -std=c++14
.\processro.exe
```

### Linux / macOS

```bash
g++ processro.cpp -o processro -std=c++14
./processro
```

**Note:** Make sure `processes.txt` is present in the same directory as the executable.

## Sample Output

For the example input above:

```text
Time Quantum: 2

Original Processes:
ProcessID: 1 | ArrivalTime: 0 | BurstTime: 5
ProcessID: 2 | ArrivalTime: 2 | BurstTime: 3
ProcessID: 3 | ArrivalTime: 4 | BurstTime: 2

Round Robin Scheduling Results:

ProcessID: 1 | ST: 0 | CT: 10 | WT: 5 | TAT: 10
ProcessID: 2 | ST: 2 | CT: 9 | WT: 4 | TAT: 7
ProcessID: 3 | ST: 6 | CT: 8 | WT: 2 | TAT: 4

Average Waiting Time = 3.67
Average TurnAround Time = 7.00

Gantt Chart:
| P1 | P2 | P1 | P3 | P2 | P1 |
0      2      4      6      8      9      10

CPU Utilization Percentage = 100.00%
```

## Scheduling Algorithm

The Round Robin scheduling algorithm works as follows:

1. Processes are sorted according to their arrival times.
2. Processes that have arrived are inserted into the ready queue.
3. The process at the front of the queue gets CPU execution for at most one time quantum.
4. If the process is not completed, it is placed at the back of the ready queue.
5. Newly arrived processes are added to the ready queue as they become available.
6. If the ready queue is empty, the CPU remains idle until the next process arrives.
7. Execution continues until all processes are completed.

## Complexity Analysis

Let:
- `n` = Number of processes
- `S` = Total number of CPU time slices

| Operation | Time Complexity |
|---|---|
| Sorting processes | O(n log n) |
| Scheduling | O(S + n) |
| Gantt chart generation | O(S) |
| Additional storage | O(n + S) |

**Overall Time Complexity:** O(n log n + S)

**Space Complexity:** O(n + S)

## Concepts Demonstrated

- Round Robin CPU Scheduling
- Preemptive Scheduling
- Queue-based Process Management
- Object-Oriented Programming
- STL Containers
- File Input and Validation
- CPU Performance Analysis
- Gantt Chart Representation

## Author

**Vipul Dhiman**

- GitHub: [VipulDhiman8865](https://github.com/VipulDhiman8865)
- LinkedIn: [Vipul Dhiman](https://www.linkedin.com/in/vipul-dhiman-472a78377/)
- LeetCode: [vipuldhiman_7](https://leetcode.com/u/vipuldhiman_7/)

---

*Developed as a C++ project to explore CPU scheduling, process management, and operating system concepts through practical implementation.*
