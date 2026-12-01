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
    int n = (int)p.size(), completed = 0, time = 0;
    vector<bool> done(n, false);

    while (completed < n) {
        int index = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].at <= time) {
                if (index == -1 || p[i].priority < p[index].priority ||
                    (p[i].priority == p[index].priority && p[i].at < p[index].at)) {
                    index = i;
                }
            }
        }

        if (index == -1) {
            time++;
            continue;
        }

        time += p[index].bt;
        p[index].ct = time;
        p[index].tat = p[index].ct - p[index].at;
        p[index].wt = p[index].tat - p[index].bt;
        done[index] = true;
        completed++;
    }

    cout << "\n===== Priority Non-Preemptive Scheduling =====\n";
    displayResults(p);
    return 0;
}
