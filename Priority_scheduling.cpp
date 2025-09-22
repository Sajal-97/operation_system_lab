#include<bits/stdc++.h>
using namespace std;

class Process {
public:
    int ProcessID;
    int priority;
    float arrival_time;
    float burst_time;
    bool isCompleted = false;
    float waiting_time;
    float turnaround_time;

    Process(int ProcessID, float arrival_time, float burst_time, int priority) {
        this->ProcessID = ProcessID;
        this->arrival_time = arrival_time;
        this->burst_time = burst_time;
        this->priority = priority;
    }
};

int main() {
    cout << "Enter number of processes: ";
    int n;
    cin >> n;

    vector<Process> processes;
    int total_burst_time = 0;
    for(int i=0; i<n; i++) {
        float at, bt;
        int priority;
        cout << "Enter arrival time for process " << i + 1 << ": ";
        cin >> at;
        cout << "Enter burst time for process " << i + 1 << ": ";
        cin >> bt;
        cout << "Enter priority for process " << i + 1 << ": ";
        cin >> priority;

        total_burst_time += bt;
        Process p(i + 1, at, bt, priority);
        processes.push_back(p);
    }

    int time = 0;
    float total_waiting_time = 0;
    float total_turnaround_time = 0;
    vector<float> gantt_chart;
    gantt_chart.push_back(0);
    vector<Process> executed_processes;

    while(time < total_burst_time) {
        int idx = -1;
        float highest_priority = FLT_MAX; // Lowest value has highest priority

        for(int i = 0; i < n; i++) {
            if(processes[i].arrival_time <= time && processes[i].isCompleted == false && processes[i].priority < highest_priority) {
                highest_priority = processes[i].priority;
                idx = i;
            }
        }

        if(idx != -1) {
            time += processes[idx].burst_time;
            processes[idx].isCompleted = true;
            processes[idx].turnaround_time = time - processes[idx].arrival_time;
            processes[idx].waiting_time = processes[idx].turnaround_time - processes[idx].burst_time;
            total_waiting_time += processes[idx].waiting_time;
            total_turnaround_time += processes[idx].turnaround_time;
            gantt_chart.push_back(time);
            executed_processes.push_back(processes[idx]);
        }
    }

    float avg_waiting_time = total_waiting_time / float(n);
    float avg_turnaround_time = total_turnaround_time / float(n);

    cout << "Gannt Chart:\n";
    for(int i=0; i<2*total_burst_time+(n*2)+n+1; i++) {
        cout << "-";
    } cout << "\n";

    for(int i = 0; i < n; i++) {
        int temp = executed_processes[i].burst_time;
        cout << "|";
        for(int j=0; j<temp; j++) {
            cout << " ";
        }
        cout << "P" << executed_processes[i].ProcessID;
        for(int j=0; j<temp; j++) {
            cout << " ";
        }
    }
    cout << "|\n";
    for(int i=0; i<2*total_burst_time+(n*2)+n+1; i++) {
        cout << "-";
    } cout << "\n";

    for(int i = 0; i <= n; i++) {
        cout << gantt_chart[i];
        if(i != n) {
            if(gantt_chart[i] < 10) {
                for(int j=0; j<2*executed_processes[i].burst_time+2; j++) {
                    cout << " ";
                }
            } else {
                for(int j=0; j<2*executed_processes[i].burst_time+1; j++) {
                    cout << " ";
                }
            }
        }
    } cout << "\n\n";

    cout << "Process \tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << processes[i].ProcessID << "\t\t" 
             << processes[i].arrival_time << "\t\t"  
             << processes[i].burst_time << "\t\t" 
             << processes[i].waiting_time << "\t\t" 
             << processes[i].turnaround_time << "\n";
    }

    cout << "Average Waiting Time: " << total_waiting_time / n << "\n";
    cout << "Average Turnaround Time: " << total_turnaround_time / n << "\n";
    cout << "Throughput: " << float(n) / total_burst_time << "\n";

    return 0;
}