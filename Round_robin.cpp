#include<bits/stdc++.h>
using namespace std;

class Process {
public:
    int ProcessID;
    float arrival_time;
    float burst_time;
    bool isCompleted = false;
    float waiting_time;
    float turnaround_time;
    float remaining_time;
    float last_executed_time;

    Process(int ProcessID, float arrival_time, float burst_time) {
        this->ProcessID = ProcessID;
        this->arrival_time = arrival_time;
        this->burst_time = burst_time;
        this->remaining_time = burst_time;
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
        cout << "Enter arrival time for process " << i + 1 << ": ";
        cin >> at;
        cout << "Enter burst time for process " << i + 1 << ": ";
        cin >> bt;

        total_burst_time += bt;
        Process p(i + 1, at, bt);
        processes.push_back(p);
    }

    float time_quantum;
    cout << "Enter time quantum: ";
    cin >> time_quantum;

    int time = 0;
    float total_waiting_time = 0;
    float total_turnaround_time = 0;
    vector<pair<Process, float>> gantt_chart;
    gantt_chart.push_back({Process(0, 0, 0), 0});

    while(time < total_burst_time) {
        for(int i = 0; i < n; i++) {
            if(processes[i].arrival_time <= time && processes[i].isCompleted == false) {
                if(processes[i].remaining_time > time_quantum) {
                    processes[i].remaining_time -= time_quantum;
                    time += time_quantum;
                    // gantt_chart.push_back({processes[i], time});
                } else {
                    time += processes[i].remaining_time;
                    processes[i].remaining_time = 0;
                    processes[i].isCompleted = true;
                    processes[i].turnaround_time = time - processes[i].arrival_time;
                    processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
                    total_waiting_time += processes[i].waiting_time;
                    total_turnaround_time += processes[i].turnaround_time;
                }
                gantt_chart.push_back({processes[i], time});
            }
        }
    }

    float avg_waiting_time = total_waiting_time / float(n);
    float avg_turnaround_time = total_turnaround_time / float(n);

    cout << "Gannt Chart:\n";
    for(int i=0; i<total_burst_time+((gantt_chart.size()-1)*2)+gantt_chart.size(); i++) {
        cout << "-";
    } cout << "\n";

    for(int i = 1; i < gantt_chart.size(); i++) {
        int temp = (gantt_chart[i].second-gantt_chart[i-1].second)/2;
        cout << "|";
        for(int j=0; j<temp; j++) {
            cout << " ";
        }
        cout << "P" << gantt_chart[i].first.ProcessID;
        for(int j=temp; j<(gantt_chart[i].second-gantt_chart[i-1].second); j++) {
            cout << " ";
        }
    }
    cout << "|\n";
    for(int i=0; i<total_burst_time+((gantt_chart.size()-1)*2)+gantt_chart.size(); i++) {
        cout << "-";
    } cout << "\n";

    for(int i = 0; i < gantt_chart.size(); i++) {
        if(i == 0) {
            cout << gantt_chart[i].second;
            for(int j=0; j<gantt_chart[i+1].second+2; j++) {
                cout << " ";
            }
        } else {
            cout << gantt_chart[i].second;
            if(i != gantt_chart.size()-1) {
                if(gantt_chart[i+1].second < 10) {
                    for(int j=0; j<(gantt_chart[i+1].second-gantt_chart[i].second)+2; j++) {
                        cout << " ";
                    }
                } else if(gantt_chart[i+1].second < 100) {
                    for(int j=0; j<(gantt_chart[i+1].second-gantt_chart[i].second)+1; j++) {
                        cout << " ";
                    }
                } else {
                    for(int j=0; j<(gantt_chart[i+1].second-gantt_chart[i].second); j++) {
                        cout << " ";
                    }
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