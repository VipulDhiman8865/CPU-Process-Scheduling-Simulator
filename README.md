# CPU Process Scheduling Simulator

A C++ based CPU Process Scheduling Simulator that implements the **Round Robin (RR) Scheduling Algorithm** with file-based process input, CPU performance metrics, input validation, and Gantt chart visualization.

## Features

- **Round Robin Scheduling:** Preemptive CPU scheduling using a FIFO ready queue.
- **File Handling:** Reads process details and time quantum from `processes.txt`.
- **Arrival Time Management:** Handles processes arriving at different times.
- **CPU Idle Time:** Detects and displays idle periods when no process is available.
- **Gantt Chart:** Displays the execution sequence and timeline of processes.
- **Performance Metrics:** Calculates:
  - Start Time (ST)
  - Completion Time (CT)
  - Waiting Time (WT)
  - Turnaround Time (TAT)
  - Average Waiting Time
  - Average Turnaround Time
  - CPU Utilization Percentage
- **Input Validation:** Handles invalid process counts, time quantum, duplicate process IDs, invalid arrival/burst times, missing records, and extra input data.
- **Object-Oriented Design:** Uses a `Process` class with encapsulated process attributes and member functions.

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

The simulator reads process information from `processes.txt`.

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

Where:
- `3` = Number of processes
- `2` = Time quantum
- Each subsequent row contains Process ID, Arrival Time, and Burst Time.

## How to Compile and Run

### Prerequisites
- C++ compiler (GCC / MinGW)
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

Make sure `processes.txt` is present in the same directory as the executable.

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

## Scheduling Logic

The Round Robin algorithm works as follows:

1. Processes are arranged according to their arrival times.
2. Processes that have arrived are added to the ready queue.
3. The CPU executes the process at the front of the queue for at most one time quantum.
4. If the process is not completed, it is added to the back of the ready queue.
5. Newly arrived processes are added to the queue as they become available.
6. The execution continues until all processes are completed.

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

Overall time complexity: **O(n log n + S)**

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

*Developed as a C++ project to understand CPU scheduling, process management, and operating system concepts through practical implementation.*
