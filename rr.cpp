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

#include <queue>

int main() {
    vector<Process> p = readProcesses();
    int quantum;
    cout << "\nEnter Time Quantum: ";
    cin >> quantum;

    while (quantum <= 0) {
        cout << "Time quantum must be positive. Enter again: ";
        cin >> quantum;
    }

    int n = (int)p.size(), completed = 0, time = 0;
    for (auto& x : p) x.remaining = x.bt;

    vector<int> order(n);
    for (int i = 0; i < n; i++) order[i] = i;
    stable_sort(order.begin(), order.end(), [&](int a, int b) {
        return p[a].at < p[b].at;
    });

    queue<int> ready;
    int next = 0;

    while (completed < n) {
        if (ready.empty() && next < n && time < p[order[next]].at) {
            time = p[order[next]].at;
        }

        while (next < n && p[order[next]].at <= time) {
            ready.push(order[next]);
            next++;
        }

        if (ready.empty()) continue;

        int current = ready.front();
        ready.pop();

        int runTime = min(quantum, p[current].remaining);
        p[current].remaining -= runTime;
        time += runTime;

        while (next < n && p[order[next]].at <= time) {
            ready.push(order[next]);
            next++;
        }

        if (p[current].remaining > 0) {
            ready.push(current);
        } else {
            p[current].ct = time;
            p[current].tat = p[current].ct - p[current].at;
            p[current].wt = p[current].tat - p[current].bt;
            completed++;
        }
    }

    cout << "\n===== Round Robin Scheduling =====\n";
    displayResults(p);
    return 0;
}
