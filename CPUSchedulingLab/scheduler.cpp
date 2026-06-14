#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <iomanip>
#include <ctime>

using namespace std;

struct Process {
    int id, arrival, burst, remaining, completion, waiting, turnaround, tickets;
};

void printResults(const string& name, const vector<Process>& p) {
    cout << "\n--- " << name << " Results ---\n";
    cout << "ID\tArr\tBurst\tComp\tWait\t\tTAT\n";
    double avgWait = 0, avgTAT = 0;
    for (const auto& proc : p) {
        cout << "P" << proc.id << "\t" << proc.arrival << "\t" << proc.burst << "\t" 
             << proc.completion << "\t" << proc.waiting << "\t" << proc.turnaround << endl;
        avgWait += proc.waiting; avgTAT += proc.turnaround;
    }
    cout << "Avg Wait: " << avgWait/p.size() << " | Avg TAT: " << avgTAT/p.size() << endl;
}

void runFCFS(vector<Process> p) {
    sort(p.begin(), p.end(), [](Process a, Process b) { return a.arrival < b.arrival; });
    int time = 0;
    for (auto& proc : p) {
        if (time < proc.arrival) time = proc.arrival;
        proc.completion = time + proc.burst;
        proc.turnaround = proc.completion - proc.arrival;
        proc.waiting = proc.turnaround - proc.burst;
        time = proc.completion;
    }
    printResults("FCFS", p);
}

void runSJF(vector<Process> p) {
    sort(p.begin(), p.end(), [](Process a, Process b) { return a.burst < b.burst; });
    int time = 0;
    for (auto& proc : p) {
        proc.completion = time + proc.burst;
        proc.turnaround = proc.completion - proc.arrival;
        proc.waiting = proc.turnaround - proc.burst;
        time = proc.completion;
    }
    printResults("SJF", p);
}

void runSRTN(vector<Process> p) {
    int n = p.size(), complete = 0, time = 0, min_idx = -1;
    while (complete != n) {
        int min_rem = 1e9;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && p[i].remaining > 0 && p[i].remaining < min_rem) {
                min_rem = p[i].remaining; min_idx = i;
            }
        }
        if (min_idx == -1) { time++; continue; }
        p[min_idx].remaining--; time++;
        if (p[min_idx].remaining == 0) {
            complete++;
            p[min_idx].completion = time;
            p[min_idx].turnaround = p[min_idx].completion - p[min_idx].arrival;
            p[min_idx].waiting = p[min_idx].turnaround - p[min_idx].burst;
        }
    }
    printResults("SRTN", p);
}

void runRR(vector<Process> p, int quantum) {
    queue<int> q; int time = 0, complete = 0, n = p.size();
    vector<bool> in_queue(n, false);
    while (complete != n) {
        for (int i = 0; i < n; i++) 
            if (p[i].arrival <= time && !in_queue[i] && p[i].remaining > 0) { q.push(i); in_queue[i] = true; }
        if (q.empty()) { time++; continue; }
        int i = q.front(); q.pop();
        int run = min(p[i].remaining, quantum);
        p[i].remaining -= run; time += run;
        if (p[i].remaining == 0) {
            complete++; p[i].completion = time;
            p[i].turnaround = p[i].completion - p[i].arrival;
            p[i].waiting = p[i].turnaround - p[i].burst;
        } else {
            for (int j = 0; j < n; j++) 
                if (p[j].arrival <= time && !in_queue[j] && p[j].remaining > 0) { q.push(j); in_queue[j] = true; }
            q.push(i);
        }
    }
    printResults("Round Robin (q=" + to_string(quantum) + ")", p);
}

void runLottery(vector<Process> p, int quantum) {
    int total_remaining = 0; for (auto& proc : p) total_remaining += proc.remaining;
    int time = 0;
    while (total_remaining > 0) {
        int total_tickets = 0;
        for (auto& proc : p) if (proc.remaining > 0) total_tickets += proc.tickets;
        int win = rand() % total_tickets, count = 0;
        for (auto& proc : p) {
            if (proc.remaining > 0) {
                count += proc.tickets;
                if (win < count) {
                    int run = min(proc.remaining, quantum);
                    proc.remaining -= run; time += run; total_remaining -= run;
                    if (proc.remaining == 0) {
                        proc.completion = time;
                        proc.turnaround = proc.completion - proc.arrival;
                        proc.waiting = proc.turnaround - proc.burst;
                    }
                    break;
                }
            }
        }
    }
    printResults("Lottery", p);
}

int main() {
    srand(time(0));
    vector<Process> data = {{1,0,8,8,0,0,0,10}, {2,1,4,4,0,0,0,20}, {3,2,9,9,0,0,0,5}, {4,3,5,5,0,0,0,10}, {5,4,2,2,0,0,0,5}};
    runFCFS(data); runSJF(data); runSRTN(data); runRR(data, 2); runLottery(data, 2);
    return 0;
}