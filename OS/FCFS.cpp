#include <bits/stdc++.h>
#define endl '\n'
using namespace std;

int main() {
    int n;
    cout << "Number of processes: ";
    cin >> n;

    // Separate lists for each piece of info about the processes
    vector<int> pid(n), arr(n), bt(n), ct(n), tat(n), wt(n);

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        cout << "P" << pid[i] << " arrival time and burst time: ";
        cin >> arr[i] >> bt[i];
    }

    // 1. Sort processes by arrival time (Bubble Sort)
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swap(bt[j], bt[j + 1]);
                swap(pid[j], pid[j + 1]);
            }
        }
    }

    // 2. Run each process in order
    int time = 0;
    double total_tat = 0, total_wt = 0;

    for (int i = 0; i < n; i++) {
        if (time < arr[i])
            time = arr[i];      // CPU waits if nobody has arrived yet

        time = time + bt[i];    // Run this process to the end
        ct[i] = time;           // Finish time
        tat[i] = ct[i] - arr[i];
        wt[i] = tat[i] - bt[i];

        total_tat += tat[i];
        total_wt += wt[i];
    }

    // 3. Print results
    cout << endl << "Process\tAT\tBT\tCT\tTAT\tWT" << endl;
    for (int i = 0; i < n; i++) {
        cout << "P" << pid[i] << "\t" << arr[i] << "\t" << bt[i] << "\t"
             << ct[i] << "\t" << tat[i] << "\t" << wt[i] << endl;
    }

    cout << fixed << setprecision(2);
    cout << endl << "Average TAT = " << total_tat / n << endl;
    cout << "Average WT = " << total_wt / n << endl;
    return 0;
}