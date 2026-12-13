#include <bits/stdc++.h>
#define endl '\n'
using namespace std;

int main() {
    int n, m;
    cout << "Number of processes and number of resource types: ";
    cin >> n >> m;

    vector<int> total(m), avail(m);
    vector<vector<int>> alloc(n, vector<int>(m)),mx(n, vector<int>(m)),need(n, vector<int>(m));

    cout << "Total instances of each resource (" << m << " values): ";
    for (int j = 0; j < m; j++) cin >> total[j];

    cout << "Allocation matrix (" << n << " rows x " << m << " cols):" << endl;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cin >> alloc[i][j];

    cout << "Max matrix (" << n << " rows x " << m << " cols):" << endl;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cin >> mx[i][j];

    // (a) Available = Total - sum of Allocation in each column
    for (int j = 0; j < m; j++) {
        avail[j] = total[j];
        for (int i = 0; i < n; i++)
            avail[j] -= alloc[i][j];

        if (avail[j] < 0) {
            cout << "Invalid input: allocated more than the total of resource " << j << endl;
            return 1;
        }
    }

    cout << endl << "Available = ";
    for (int j = 0; j < m; j++) cout << avail[j] << " ";
    cout << endl;

    // (b) Need = Max - Allocation for every cell
    cout << endl << "Need matrix:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << ": ";
        for (int j = 0; j < m; j++) {
            need[i][j] = mx[i][j] - alloc[i][j];
            if (need[i][j] < 0) {
                cout << endl << "Invalid input: Allocation exceeds Max for P" << i + 1 << endl;
                return 1;
            }
            cout << need[i][j] << " ";
        }
        cout << endl;
    }

    // (c) Safety algorithm
    vector<int> work = avail;      // Changing copy of free resources
    vector<bool> finish(n, false); // Who has finished?
    vector<int> seq;               // Stores the safe order

    while ((int)seq.size() < n) {
        bool found = false;

        for (int i = 0; i < n; i++) {
            if (finish[i]) continue;

            // Check if ALL resource needs of process i fit in work
            bool can_run = true;
            for (int j = 0; j < m; j++) {
                if (need[i][j] > work[j]) {
                    can_run = false;
                    break;
                }
            }

            if (can_run) {
                // Process i finishes and hands back everything it held
                for (int j = 0; j < m; j++)
                    work[j] += alloc[i][j];

                finish[i] = true;
                seq.push_back(i);
                found = true;
            }
        }

        // If a full scan couldn't finish even ONE process, we are stuck!
        if (!found) break;
    }

    cout << endl;
    if ((int)seq.size() == n) {
        cout << "State is SAFE. Safe sequence: ";
        for (int k = 0; k < n; k++)
            cout << "P" << seq[k] + 1 << " ";
        cout << endl;
    } else {
        cout << "State is UNSAFE." << endl;
    }

    return 0;
}