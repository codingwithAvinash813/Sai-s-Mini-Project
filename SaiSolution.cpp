#include <bits/stdc++.h>
using namespace std;

struct Transaction {
    string type; // credit / debit
    int value;
    bool committed;
    bool aborted;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int initialBalance, N;
    cin >> initialBalance >> N;

    int balance = initialBalance;
    vector<Transaction> history;   // all txns (for abort reference)
    vector<int> checkpoints;       // committed balance snapshots

    for (int i = 0; i < N; i++) {
        string op;
        cin >> op;

        if (op == "read") {
            cout << balance << "\n";
        }
        else if (op == "credit" || op == "debit") {
            int val; cin >> val;
            if (op == "credit") balance += val;
            else balance -= val;
            history.push_back({op, val, false, false});
        }
        else if (op == "abort") {
            int idx; cin >> idx;
            if (idx >= 1 && idx <= (int)history.size()) {
                Transaction &t = history[idx-1];
                if (!t.committed && !t.aborted) {
                    if (t.type == "credit") balance -= t.value;
                    else if (t.type == "debit") balance += t.value;
                    t.aborted = true;
                }
            }
        }
        else if (op == "rollback") {
            int idx; cin >> idx;
            if (idx >= 1 && idx <= (int)checkpoints.size()) {
                balance = checkpoints[idx-1];
                // remove all uncommitted txns after that checkpoint
                for (auto &t : history) {
                    if (!t.committed && !t.aborted) t.aborted = true;
                }
            }
        }
        else if (op == "commit") {
            checkpoints.push_back(balance);
            for (auto &t : history) {
                if (!t.committed && !t.aborted) t.committed = true;
            }
        }
    }
    return 0;
}
