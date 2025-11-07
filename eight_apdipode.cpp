#include <bits/stdc++.h>
using namespace std;

// Helper: check if all items of pattern exist in transaction
bool isSubset(const vector<string>& trans, const vector<string>& pattern) {
    for (auto &item : pattern)
        if (find(trans.begin(), trans.end(), item) == trans.end()) return false;
    return true;
}

// Helper: compute support count
int countSupport(const vector<vector<string>>& data, const vector<string>& pattern) {
    int count = 0;
    for (auto &t : data)
        if (isSubset(t, pattern)) count++;
    return count;
}

int main() {
    vector<vector<string>> transactions = {
        {"citrus fruit","semi-finished bread","margarine","ready soups"},
        {"tropical fruit","yogurt","coffee"},
        {"whole milk"},
        {"pip fruit","yogurt","cream cheese","meat spreads"},
        {"other vegetables","whole milk","condensed milk","long life bakery product"},
        {"whole milk","butter","yogurt","rice","abrasive cleaner"},
        {"rolls/buns"},
        {"other vegetables","UHT-milk","rolls/buns","bottled beer","liquor (appetizer)"},
        {"potted plants"},
        {"whole milk","cereals"},
        {"tropical fruit","other vegetables","white bread","bottled water","chocolate"},
        {"citrus fruit","tropical fruit","whole milk","butter","curd","yogurt","flour","bottled water","dishes"},
        {"frankfurter","rolls/buns","soda"},
        {"chicken","tropical fruit"},
        {"butter","sugar","fruit/vegetable juice","newspapers"},
        {"fruit/vegetable juice"},
        {"packaged fruit/vegetables"},
        {"chocolate"},
        {"specialty bar"},
        {"other vegetables"},
        {"butter milk","pastry"},
        {"whole milk"},
        {"tropical fruit","cream cheese","processed cheese","detergent","newspapers"},
        {"tropical fruit","root vegetables","other vegetables","frozen dessert","rolls/buns","flour","sweet spreads","salty snack","waffles","candy","bathroom cleaner"},
        {"bottled water","canned beer"},
        {"yogurt"},
        {"sausage","rolls/buns","soda","chocolate"}
    };

    int total = transactions.size();
    double minSupport = 0.05; // 5%
    cout << "Total Transactions: " << total << "\n\n";

    // Step 1: Generate L1 (frequent 1-itemsets)
    map<vector<string>, double> L1;
    map<string, int> count1;

    for (auto &t : transactions)
        for (auto &item : t) count1[item]++;

    cout << "L1 (1-itemsets with support):\n";
    for (auto &p : count1) {
        double sup = (double)p.second / total;
        if (sup >= minSupport) {
            L1[{p.first}] = sup;
            cout << "{" << p.first << "} -> Support: " << fixed << setprecision(2) << sup*100 << "%" << endl;
        }
    }

    // Step 2: Generate L2 (frequent 2-itemsets)
    cout << "\nL2 (2-itemsets with support):\n";
    map<vector<string>, double> L2;
    vector<string> items;
    for (auto &p : L1) items.push_back(p.first[0]);

    for (int i = 0; i < items.size(); i++) {
        for (int j = i + 1; j < items.size(); j++) {
            vector<string> pair = {items[i], items[j]};
            int count = countSupport(transactions, pair);
            double sup = (double)count / total;
            if (sup >= minSupport) {
                L2[pair] = sup;
                cout << "{" << items[i] << ", " << items[j] << "} -> Support: " << sup*100 << "%" << endl;
            }
        }
    }

    // Step 3: Generate L3 (frequent 3-itemsets)
    cout << "\nL3 (3-itemsets with support):\n";
    map<vector<string>, double> L3;
    vector<vector<string>> pairs;
    for (auto &p : L2) pairs.push_back(p.first);

    for (int i = 0; i < pairs.size(); i++) {
        for (int j = i + 1; j < pairs.size(); j++) {
            set<string> merged(pairs[i].begin(), pairs[i].end());
            merged.insert(pairs[j].begin(), pairs[j].end());
            if (merged.size() == 3) {
                vector<string> triplet(merged.begin(), merged.end());
                int count = countSupport(transactions, triplet);
                double sup = (double)count / total;
                if (sup >= minSupport && !L3.count(triplet)) {
                    L3[triplet] = sup;
                    cout << "{";
                    for (int k = 0; k < triplet.size(); k++) {
                        cout << triplet[k] << (k+1<triplet.size()? ", ":"");
                    }
                    cout << "} -> Support: " << sup*100 << "%" << endl;
                }
            }
        }
    }
}
