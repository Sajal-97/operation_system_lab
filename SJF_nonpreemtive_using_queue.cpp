#include<bits/stdc++.h>
using namespace std;

class Process {
public: 
    int ProcessID;
    float arrival_time;
    float burst_time;
    float waiting_time;
    float turnaround_time;
    bool isCompleted = false;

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

    priority_queue<Process, vector<Process>, function<bool(Process, Process)>> shortest_process(
        [](Process a, Process b) {
            return a.burst_time > b.burst_time;
        });

    for(int i = 0; i < n - 1; i++) {
        if(processes[i].arrival_time == 0) {
            shortest_process.push(processes[i]);
            processes[i].isCompleted = true;
        }
    }

    vector<float> gantt_chart;
    vector<Process> executed_processes;

    gantt_chart.push_back(0);
    while(!shortest_process.empty()) {
        Process current_process = shortest_process.top();
        executed_processes.push_back(current_process);
        shortest_process.pop();
        gantt_chart.push_back(gantt_chart.back() + current_process.burst_time);

        for(int i = 0; i < n; i++) {
            if(processes[i].isCompleted == false && processes[i].arrival_time <= gantt_chart.back()) { 
                shortest_process.push(processes[i]);
                processes[i].isCompleted = true;
            }
        }
    }

    float total_waiting_time = 0;
    float total_turnaround_time = 0;

    for(int i = 0; i < n; i++) {
        if(i == 0) {
            executed_processes[i].waiting_time = 0;
            executed_processes[i].turnaround_time = executed_processes[i].burst_time;
        } else {
            executed_processes[i].waiting_time = gantt_chart[i] - executed_processes[i].arrival_time;
            executed_processes[i].turnaround_time = executed_processes[i].waiting_time + executed_processes[i].burst_time;
        }

        total_waiting_time += executed_processes[i].waiting_time;
        total_turnaround_time += executed_processes[i].turnaround_time;
    }

    // Display results
    // sort(executed_processes.begin(), executed_processes.end(), [](const Process &a, const Process &b) {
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
        for(int j=0; j<processes[i].burst_time+2; j++) {
            cout << " ";
        }
    } cout << "\n\n";

    cout << "Process \tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << executed_processes[i].ProcessID << "\t\t" 
             << executed_processes[i].arrival_time << "\t\t"  
             << executed_processes[i].burst_time << "\t\t" 
             << executed_processes[i].waiting_time << "\t\t" 
             << executed_processes[i].turnaround_time << "\n";
    }

    cout << "Average Waiting Time: " << total_waiting_time / n << "\n";
    cout << "Average Turnaround Time: " << total_turnaround_time / n << "\n";
    cout << "Throughput: " << n / total_burst_time << "\n";

    return 0;
}