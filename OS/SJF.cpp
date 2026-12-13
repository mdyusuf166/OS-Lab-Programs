#include <bits/stdc++.h>
#define endl '\n'
using namespace std;

int main() {
    int n;
    cout << "Number of processes: ";
    cin >> n;

    vector<int> arr(n), bt(n), ct(n), tat(n), wt(n);
    vector<bool> done(n, false);   // Checklist: has this process finished?

    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << " arrival time and burst time: ";
        cin >> arr[i] >> bt[i];
    }

    int time = 0, finished = 0;
    double total_tat = 0, total_wt = 0;

    while (finished < n) {
        // 1. Find the shortest job among arrived, unfinished processes
        int idx = -1, minBurst = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!done[i] && arr[i] <= time && bt[i] < minBurst) {
                minBurst = bt[i];
                idx = i;
            }
        }

        // 2. If nobody has arrived yet, tick the clock forward by 1
        if (idx == -1) {
            time++;
            continue;
        }

        // 3. Run the chosen process completely
        time += bt[idx];
        ct[idx] = time;
        tat[idx] = ct[idx] - arr[idx];
        wt[idx] = tat[idx] - bt[idx];

        total_tat += tat[idx];
        total_wt += wt[idx];
        done[idx] = true;
        finished++;
    }

    cout << endl << "PID\tAT\tBT\tCT\tTAT\tWT" << endl;
    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << "\t" << arr[i] << "\t" << bt[i] << "\t"
             << ct[i] << "\t" << tat[i] << "\t" << wt[i] << endl;
    }

    cout << fixed << setprecision(2);
    cout << endl << "Average WT = " << total_wt / n << endl;
    cout << "Average TAT = " << total_tat / n << endl;
    return 0;
}