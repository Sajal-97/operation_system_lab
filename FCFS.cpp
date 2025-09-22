#include<bits/stdc++.h>
using namespace std;

class Process {
public: 
    int ProcessID;
    float arrival_time;
    float burst_time;
    float waiting_time;
    float turnaround_time;

    Process(int ProcessID, float arrival_time, float burst_time) {
        this->ProcessID = ProcessID;
        this->arrival_time = arrival_time;
        this->burst_time = burst_time;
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
        processes.emplace_back(i + 1, at, bt);
        total_burst_time += bt;
    }

    // Sort processes by arrival time
    sort(processes.begin(), processes.end(), [](const Process &a, const Process &b) {
        return a.arrival_time < b.arrival_time;
    });

    vector<float> gantt_chart;
    gantt_chart.push_back(0);
    for(int i = 0; i < n; i++) {
        gantt_chart.push_back(gantt_chart.back() + processes[i].burst_time);
    }

    float total_waiting_time = 0;
    float total_turnaround_time = 0;

    for(int i = 0; i < n; i++) {
        if(i == 0) {
            processes[i].waiting_time = 0;
            processes[i].turnaround_time = processes[i].burst_time;
        } else {
            processes[i].waiting_time = gantt_chart[i] - processes[i].arrival_time;
            processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
        }

        total_waiting_time += processes[i].waiting_time;
        total_turnaround_time += processes[i].turnaround_time;
    }

    // Display results
    // sort(processes.begin(), processes.end(), [](const Process &a, const Process &b) {
    //     return a.ProcessID < b.ProcessID;
    // });

    cout << "Gannt Chart:\n";
    for(int i=0; i<total_burst_time+(n*2)+n+1; i++) {
        cout << "-";
    } cout << "\n";

    for(int i = 0; i < n; i++) {
        int temp = processes[i].burst_time/2;
        cout << "|";
        for(int j=0; j<temp; j++) {
            cout << " ";
        }
        cout << "P" << processes[i].ProcessID;
        for(int j=temp; j<processes[i].burst_time; j++) {
            cout << " ";
        }
    }
    cout << "|\n";
    for(int i=0; i<total_burst_time+(n*2)+n+1; i++) {
        cout << "-";
    } cout << "\n";

    for(int i = 0; i <= n; i++) {
        cout << gantt_chart[i];
        for(int j=0; j<processes[i].burst_time+1; j++) {
            cout << " ";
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
    cout << "Throughput: " << n / total_burst_time << "\n";

    return 0;
}