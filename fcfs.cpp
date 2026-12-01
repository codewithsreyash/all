#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Process {
    int pid, at, bt, priority;
    int ct = 0, tat = 0, wt = 0, remaining = 0;
};

void displayResults(const vector<Process>& p) {
    double avgWT = 0, avgTAT = 0;

    cout << "\nPID\tAT\tBT\tPriority\tCT\tTAT\tWT\n";
    for (const auto& x : p) {
        cout << "P" << x.pid << "\t" << x.at << "\t" << x.bt
             << "\t" << x.priority << "\t\t" << x.ct
             << "\t" << x.tat << "\t" << x.wt << "\n";
        avgWT += x.wt;
        avgTAT += x.tat;
    }

    cout << fixed << setprecision(2);
    cout << "\nAverage Waiting Time = " << avgWT / p.size();
    cout << "\nAverage Turnaround Time = " << avgTAT / p.size() << "\n";
}

vector<Process> readProcesses() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    while (n <= 0) {
        cout << "Enter a positive number of processes: ";
        cin >> n;
    }

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "\nProcess P" << i + 1 << "\n";
        cout << "Arrival Time: ";
        cin >> p[i].at;
        cout << "Burst Time: ";
        cin >> p[i].bt;
        while (p[i].bt <= 0) {
            cout << "Burst time must be positive. Enter again: ";
            cin >> p[i].bt;
        }
        cout << "Priority (smaller number = higher priority): ";
        cin >> p[i].priority;
    }
    return p;
}

int main() {
    vector<Process> p = readProcesses();

    stable_sort(p.begin(), p.end(), [](const Process& a, const Process& b) {
        return a.at < b.at;
    });

    int time = 0;
    for (auto& x : p) {
        if (time < x.at) time = x.at;
        time += x.bt;
        x.ct = time;
        x.tat = x.ct - x.at;
        x.wt = x.tat - x.bt;
    }

    cout << "\n===== FCFS Scheduling =====\n";
    displayResults(p);
    return 0;
}
