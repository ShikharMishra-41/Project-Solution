#include <bits/stdc++.h>
using namespace std;

vector<vector<string>> minimizeCashFlow(vector<vector<string>>& transactions) {

    unordered_map<string, long long> balance;

    // Calculate net balance
    for (auto &t : transactions) {

        string from = t[0];
        string to = t[1];
        long long amount = stoll(t[2]);

        balance[from] -= amount;
        balance[to] += amount;
    }

    // Store debtors and creditors
    queue<pair<string, long long>> debtors;
    queue<pair<string, long long>> creditors;

    for (auto &person : balance) {

        if (person.second < 0) {
            debtors.push({person.first, -person.second});
        }
        else if (person.second > 0) {
            creditors.push({person.first, person.second});
        }
    }

    vector<vector<string>> result;

    // Greedy settlement
    while (!debtors.empty() && !creditors.empty()) {

        auto debtor = debtors.front();
        debtors.pop();

        auto creditor = creditors.front();
        creditors.pop();

        string debtorName = debtor.first;
        long long debtorAmount = debtor.second;

        string creditorName = creditor.first;
        long long creditorAmount = creditor.second;

        long long settledAmount = min(debtorAmount, creditorAmount);

        result.push_back({
            debtorName,
            creditorName,
            to_string(settledAmount)
        });

        debtorAmount -= settledAmount;
        creditorAmount -= settledAmount;

        if (debtorAmount > 0) {
            debtors.push({debtorName, debtorAmount});
        }

        if (creditorAmount > 0) {
            creditors.push({creditorName, creditorAmount});
        }
    }

    return result;
}

int main() {

    int n;

    cout << "Enter number of transactions: ";
    cin >> n;

    vector<vector<string>> transactions;

    cout << "\nEnter transactions in format:\n";
    cout << "Person1 Person2 Amount\n\n";

    for (int i = 0; i < n; i++) {

        string from, to;
        long long amount;

        cin >> from >> to >> amount;

        transactions.push_back({
            from,
            to,
            to_string(amount)
        });
    }

    vector<vector<string>> answer = minimizeCashFlow(transactions);

    cout << "\nOptimized Transactions:\n\n";

    for (auto &t : answer) {

        cout << t[0]
             << " pays "
             << t[1]
             << " Rs."
             << t[2]
             << endl;
    }

    return 0;
}
