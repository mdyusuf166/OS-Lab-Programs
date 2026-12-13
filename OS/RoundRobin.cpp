#include <bits/stdc++.h>
#define endl '\n'
using namespace std;

int main() {
    int n, tq;
    cout << "Number of processes: ";
    cin >> n;

    vector<int> pid(n), arr(n), bt(n), rt(n), ct(n), tat(n), wt(n);
    vector<bool> added(n, false);  // Tracks if a process already joined the line

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        cout << "P" << pid[i] << " arrival time and burst time: ";
        cin >> arr[i] >> bt[i];
        rt[i] = bt[i];             // Remaining time starts equal to burst time
    }

    cout << "Time quantum: ";
    cin >> tq;
    if (tq <= 0) {
        cout << "Time quantum must be positive." << endl;
        return 1;
    }

    // 1. Sort by arrival time so earlier arrivals always enter the queue first
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swap(bt[j], bt[j + 1]);
                swap(rt[j], rt[j + 1]);
                swap(pid[j], pid[j + 1]);
            }
        }
    }

    queue<int> q;                  // The waiting line (stores process indices)
    int time = 0, count = 0;

    while (count < n) {
        // 2. Add any process that has arrived by now
        for (int i = 0; i < n; i++) {
            if (!added[i] && arr[i] <= time) {
                q.push(i);
                added[i] = true;
            }
        }

        // If nobody is in line, tick the clock forward
        if (q.empty()) {
            time++;
            continue;
        }

        // 3. Take the person at the front of the line
        int p = q.front();
        q.pop();

        // Run for either TQ minutes, or whatever little time they have left
        int run = min(tq, rt[p]);
        time += run;
        rt[p] -= run;

        // 4. IMPORTANT: New arrivals enter the line BEFORE p goes back in
        for (int i = 0; i < n; i++) {
            if (!added[i] && arr[i] <= time) {
                q.push(i);
                added[i] = true;
            }
        }

        // 5. Still has work? Go to back of line. Done? Record finish time.
        if (rt[p] > 0) {
            q.push(p);
        } else {
            ct[p] = time;
            tat[p] = ct[p] - arr[p];
            wt[p] = tat[p] - bt[p];
            count++;
        }
    }

    double total_tat = 0, total_wt = 0;
    cout << endl << "Process\tAT\tBT\tCT\tTAT\tWT" << endl;
    for (int i = 0; i < n; i++) {
        cout << "P" << pid[i] << "\t" << arr[i] << "\t" << bt[i] << "\t"
             << ct[i] << "\t" << tat[i] << "\t" << wt[i] << endl;
        total_tat += tat[i];
        total_wt += wt[i];
    }

    cout << fixed << setprecision(2);
    cout << endl << "Average TAT = " << total_tat / n << endl;
    cout << "Average WT = " << total_wt / n << endl;
    return 0;
}