// Banker's Algorithm - simple version (Available, Need, Safety check)
#include <bits/stdc++.h>
#define endl '\n'

using namespace std;

int main() {
    int n, m;
    cout << "Number of processes and number of resource types: ";
    cin >> n >> m;

    vector<int> total(m), avail(m);
    vector<vector<int>> alloc(n, vector<int>(m));
    vector<vector<int>> mx(n, vector<int>(m));
    vector<vector<int>> need(n, vector<int>(m));

    cout << "Total instances of each resource (" << m << " values): ";
    for (int j = 0; j < m; j++) {
        cin >> total[j];
    }

    cout << "Allocation matrix (" << n << " rows x " << m << " cols):" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> alloc[i][j];
        }
    }

    cout << "Max matrix (" << n << " rows x " << m << " cols):" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> mx[i][j];
        }
    }

    // (a) Available = Total - sum of Allocation
    for (int j = 0; j < m; j++) {
        avail[j] = total[j];
        for (int i = 0; i < n; i++) {
            avail[j] -= alloc[i][j];
        }
        if (avail[j] < 0) {
            cout << "Invalid input: allocated more than the total of resource " << j << endl;
            return 1;
        }
    }

    cout << endl << "Available = ";
    for (int j = 0; j < m; j++) {
        cout << avail[j] << " ";
    }
    cout << endl;

    // (b) Need = Max - Allocation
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
    vector<int> work = avail;  // Work = Available
    vector<bool> finish(n, false);
    vector<int> seq;

    while ((int)seq.size() < n) {
        bool found = false;

        for (int i = 0; i < n; i++) {
            if (finish[i]) continue;  // skip finished process

            bool can_run = true;
            for (int j = 0; j < m; j++) {
                if (need[i][j] > work[j]) {  // is Need <= Work?
                    can_run = false;
                    break;
                }
            }

            if (can_run) {
                for (int j = 0; j < m; j++) {
                    work[j] += alloc[i][j];  // process finishes, releases resources
                }
                finish[i] = true;
                seq.push_back(i);
                found = true;
            }
        }

        if (!found) break;  // nobody can finish -> stop
    }

    cout << endl;
    if ((int)seq.size() == n) {
        cout << "State is SAFE. Safe sequence: ";
        for (int k = 0; k < n; k++) {
            cout << "P" << seq[k] + 1 << " ";
        }
        cout << endl;
    } else {
        cout << "State is UNSAFE." << endl;
    }

    return 0;
}