#include <bits/stdc++.h>
using namespace std;

struct Expense {
    string date;
    string category;
    double amount;
    string note;
};

class ExpenseTracker {
private:
    vector<Expense> expenses;
    string filename = "expenses.csv";

public:
    ExpenseTracker() { loadFromFile(); }

    void addExpense() {
        Expense e;
        cout << "Date (YYYY-MM-DD): ";
        cin >> e.date;
        cout << "Category: ";
        cin >> e.category;
        cout << "Amount: ";
        cin >> e.amount;
        cout << "Note: ";
        cin.ignore();
        getline(cin, e.note);

        expenses.push_back(e);
        saveToFile();
        cout << "Added!\n";
    }

    void viewAll() {
        if (expenses.empty()) {
            cout << "No expenses found.\n";
            return;
        }
        cout << "\n--- All Expenses ---\n";
        for (auto &e : expenses) {
            cout << e.date << " | " << e.category 
                 << " | ₹" << e.amount << " | " << e.note << "\n";
        }
    }

    void filterCategory() {
        string cat;
        cout << "Enter category: ";
        cin >> cat;

        cout << "\n--- " << cat << " Expenses ---\n";
        double total = 0;

        for (auto &e : expenses) {
            if (e.category == cat) {
                cout << e.date << " | ₹" << e.amount 
                     << " | " << e.note << "\n";
                total += e.amount;
            }
        }

        cout << "Total: ₹" << total << "\n";
    }

    void stats() {
        if (expenses.empty()) {
            cout << "No data.\n";
            return;
        }

        double sum = 0, mn = 1e18, mx = 0;
        for (auto &e : expenses) {
            sum += e.amount;
            mn = min(mn, e.amount);
            mx = max(mx, e.amount);
        }

        cout << "\n--- Statistics ---\n";
        cout << "Total: ₹" << sum << "\n";
        cout << "Average: ₹" << sum / expenses.size() << "\n";
        cout << "Min: ₹" << mn << "\n";
        cout << "Max: ₹" << mx << "\n";
    }

private:
    void saveToFile() {
        ofstream out(filename);
        for (auto &e : expenses) {
            out << e.date << "," 
                << e.category << "," 
                << e.amount << "," 
                << e.note << "\n";
        }
    }

    void loadFromFile() {
        ifstream in(filename);
        if (!in.good()) return;

        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            Expense e;
            string amt;

            getline(ss, e.date, ',');
            getline(ss, e.category, ',');
            getline(ss, amt, ',');
            getline(ss, e.note);

            e.amount = stod(amt);
            expenses.push_back(e);
        }
    }
};

int main() {
    ExpenseTracker t;
    int choice;

    while (true) {
        cout << "\n===== Expense Tracker =====\n";
        cout << "1. Add Expense\n";
        cout << "2. View All\n";
        cout << "3. Filter by Category\n";
        cout << "4. Statistics\n";
        cout << "5. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: t.addExpense(); break;
            case 2: t.viewAll(); break;
            case 3: t.filterCategory(); break;
            case 4: t.stats(); break;
            case 5: return 0;
            default: cout << "Invalid\n";
        }
    }
}
