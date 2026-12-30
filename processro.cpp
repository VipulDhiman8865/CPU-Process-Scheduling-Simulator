
#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <iomanip>
#include <unordered_set>
#include <tuple>
#include <fstream>

using namespace std;

class Process
{
private:
    int processID;
    int arrivalTime;
    int burstTime;
    int waitingTime;
    int turnaroundTime;
    int startTime;
    int completionTime;
    int remainingBurstTime;
    bool hasStarted;

public:

  Process(int p, int aT, int bT)
    : processID(p),
      arrivalTime(aT),
      burstTime(bT),
      waitingTime(0),
      turnaroundTime(0),
      startTime(0),
      completionTime(0),
      remainingBurstTime(bT),
      hasStarted(false)
{
}

    int getProcessID() const
    {
        return processID;
    }

    int getArrivalTime() const
    {
        return arrivalTime;
    }

    int getBurstTime() const
    {
        return burstTime;
    }

    int getWaitingTime() const
    {
        return waitingTime;
    }

    int getTurnAroundTime() const
    {
        return turnaroundTime;
    }

    int getStartTime() const
    {
        return startTime;
    }

    int getCompletionTime() const
    {
        return completionTime;
    }

    int getRemainingBurstTime() const
    {
        return remainingBurstTime;
    }

    void executeFor(int time)
    {
        if(time > 0 && time <= remainingBurstTime)
        {
            remainingBurstTime -= time;
        }
    }

    void startProcess(int time)
    {
        if(!hasStarted)
        {
            startTime = time;
            hasStarted = true;
        }
    }
    
    void completeProcess(int time)
    {
        completionTime = time;

        turnaroundTime = completionTime - arrivalTime;

        waitingTime = turnaroundTime - burstTime;
    }

};

int main()
{
    vector<Process> processes;

    // Read input file
    ifstream fin("processes.txt");

    if(!fin)
    {
        cout << "File could not be opened!";
        return 0;
    }

    int n, timeQuantum;

    if(!(fin >> n) || n <= 0)
    {
        cout << "Invalid number of processes!";
        return 0;
    }

    if(!(fin >> timeQuantum) || timeQuantum <= 0)
    {
        cout << "Invalid Time Quantum!";
        return 0;
    }

    // Read process details
    for(int i = 0; i < n; i++)
    {
        int id, arrival, burst;

        if(!(fin >> id >> arrival >> burst))
        {
            cout << "Invalid file data!";
            return 0;
        }

        processes.emplace_back(id, arrival, burst);
    }

    // Check for extra data
    char extra;

    if(fin >> extra)
    {
        cout << "Extra data found in file!";
        return 0;
    }

    fin.close();

    // Validate process details
    unordered_set<int> processIDs;

    for(const Process& p : processes)
    {
        if(p.getProcessID() <= 0 ||
           !processIDs.insert(p.getProcessID()).second)
        {
            cout << "Invalid Process ID!";
            return 0;
        }

        if(p.getArrivalTime() < 0)
        {
            cout << "Invalid Arrival Time!";
            return 0;
        }

        if(p.getBurstTime() <= 0)
        {
            cout << "Invalid Burst Time!";
            return 0;
        }
    }

    // Display original processes
    cout << "Time Quantum: " << timeQuantum << "\n\n";

    cout << "Original Processes:\n";

    for(const Process& p : processes)
    {
        cout << "ProcessID: " << p.getProcessID()
             << " | ArrivalTime: " << p.getArrivalTime()
             << " | BurstTime: " << p.getBurstTime() << "\n";
    }

    // Sort by arrival time
    stable_sort(processes.begin(), processes.end(),
        [](const Process& a, const Process& b)
        {
            return a.getArrivalTime() < b.getArrivalTime();
        });

    // Round Robin Scheduling
    queue<int> readyQueue;

    int currentTime = 0;
    int completed = 0;
    int i = 0;

    double totalWaitingTime = 0;
    double totalTurnAroundTime = 0;

    vector<tuple<int, int, int>> ganttChart;

    while(completed < n)
    {
        // Add arrived processes
        while(i < n && processes[i].getArrivalTime() <= currentTime)
        {
            readyQueue.push(i);
            i++;
        }

        // CPU idle handling
        if(readyQueue.empty())
        {
            if(i < n)
            {
                int idleStart = currentTime;

                currentTime = processes[i].getArrivalTime();

                ganttChart.push_back(
                    make_tuple(-1, idleStart, currentTime)
                );
            }

            continue;
        }

        // Select process
        int index = readyQueue.front();
        readyQueue.pop();

        Process& p = processes[index];

      p.startProcess(currentTime);

        // Execute process
        int executionTime = min(
            p.getRemainingBurstTime(),
            timeQuantum
        );

        int sliceStart = currentTime;

        currentTime += executionTime;

        p.executeFor(executionTime);

        ganttChart.push_back(
            make_tuple(index, sliceStart, currentTime)
        );

        // Add newly arrived processes before re-queueing
        while(i < n && processes[i].getArrivalTime() <= currentTime)
        {
            readyQueue.push(i);
            i++;
        }

        // Check completion
        if(p.getRemainingBurstTime() == 0)
        {
            p.completeProcess(currentTime);

            completed++;
        }
        else
        {
            readyQueue.push(index);
        }
    }

    // Display scheduling results
    cout << "\nRound Robin Scheduling Results:\n\n";

    for(const Process& p : processes)
    {
        cout << "ProcessID: " << p.getProcessID()
             << " | ST: " << p.getStartTime()
             << " | CT: " << p.getCompletionTime()
             << " | WT: " << p.getWaitingTime()
             << " | TAT: " << p.getTurnAroundTime() << "\n";

        totalWaitingTime += p.getWaitingTime();
        totalTurnAroundTime += p.getTurnAroundTime();
    }

    cout << fixed << setprecision(2);

    cout << "\nAverage Waiting Time = "
         << totalWaitingTime / n;

    cout << "\nAverage TurnAround Time = "
         << totalTurnAroundTime / n;

    // Display Gantt Chart
    cout << "\n\nGantt Chart:\n";

    for(const auto& block : ganttChart)
    {
        int index = get<0>(block);

        if(index == -1)
        {
            cout << "| Idle ";
        }
        else
        {
            cout << "| P" << processes[index].getProcessID() << " ";
        }
    }

    cout << "|\n";

    if(!ganttChart.empty())
    {
        cout << get<1>(ganttChart.front());

        for(const auto& block : ganttChart)
        {
            cout << "      " << get<2>(block);
        }
    }

    // CPU Utilization
    int busyTime = 0;

    for(const auto& block : ganttChart)
    {
        if(get<0>(block) != -1)
        {
            busyTime += get<2>(block) - get<1>(block);
        }
    }

    int totalTime = get<2>(ganttChart.back());

    double cpuUtilization =
        (static_cast<double>(busyTime) / totalTime) * 100;

    cout << "\n\nCPU Utilization Percentage = "
         << cpuUtilization << "%";

    return 0;
}
