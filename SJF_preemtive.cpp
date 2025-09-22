#include<bits/stdc++.h>
using namespace std;

class Process {
public: 
    int ProcessID;
    float arrival_time;
    float burst_time;
    float waiting_time;
    float remaining_time;
    float turnaround_time;
    bool isCompleted = false;

    Process(int ProcessID, float arrival_time, float burst_time) {
        this->ProcessID = ProcessID;
        this->arrival_time = arrival_time;
        this->burst_time = burst_time;
        this->remaining_time = burst_time;
    }
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes;
    float total_burst_time = 0;

    for(int i = 0; i < n; i++) {
        float at, bt;
        cout << "Enter arrival time for process " << i + 1 << ": ";
        cin >> at;
        cout << "Enter burst time for process " << i + 1 << ": ";
        cin >> bt;
        total_burst_time += bt;
        processes.emplace_back(i + 1, at, bt);
    }

    vector<int> gantt_chart;
    int time = 0;
    float total_waiting_time = 0;
    float total_turnaround_time = 0;

    while(time < total_burst_time) {
        int idx = -1;
        float min_remaining_time = FLT_MAX;

        for(int i = 0; i < n; i++) {
            if(processes[i].arrival_time <= time && processes[i].isCompleted == false && processes[i].remaining_time < min_remaining_time) {
                min_remaining_time = processes[i].remaining_time;
                idx = i;
            }
        }

        if(idx != -1) {
            gantt_chart.push_back(processes[idx].ProcessID);
            processes[idx].remaining_time--;
            time++;
            if(processes[idx].remaining_time == 0) {
                processes[idx].isCompleted = true;
                processes[idx].turnaround_time = time - processes[idx].arrival_time;
                processes[idx].waiting_time = processes[idx].turnaround_time - processes[idx].burst_time;
                total_waiting_time += processes[idx].waiting_time;
                total_turnaround_time += processes[idx].turnaround_time;
            }
        } else {
            break;
        }
    }

    // Display results
    cout << "Gantt Chart:\n";
    for(int i = 0; i < gantt_chart.size(); i++) {
        cout << "P" << gantt_chart[i] << " ";
    }
    cout << "\n";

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
    cout << "Throughput: " << n / total_burst_time << "\n";

    return 0;
}