#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<double> total = {334, 332, 321, 290, 326, 287};
    int k = 2;
    vector<double> cent = {total[0], total[3]};
    cout<< "Initial Centroids: " <<cent[0]<< ", " <<cent[1];
    vector<int> label(total.size());

    // cout << fixed << setprecision(2);

    for (int iter = 0; iter < 100; iter++) {
        // Step 1: Assign points to nearest cluster
        for (int i = 0; i < total.size(); i++) {
            double d1 = abs(total[i] - cent[0]);
            double d2 = abs(total[i] - cent[1]);
            label[i] = (d1 < d2 ? 0 : 1);
        }

        // Step 2: Update cluster centers
        vector<double> sum(k, 0);
        vector<int> cnt(k, 0);
        for (int i = 0; i < total.size(); i++) {
            sum[label[i]] += total[i];
            cnt[label[i]]++;
        }

        vector<double> new_cent = cent;
        for (int j = 0; j < k; j++) {
            if (cnt[j]) new_cent[j] = sum[j] / cnt[j];
        }

        // Step 3: Print iteration details
        cout << "\n--- Iteration " << iter + 1 << " ---" << endl;
        cout << "Centers: ";
        for (int j = 0; j < k; j++) cout << "C" << j + 1 << "=" << new_cent[j] << " ";
        cout << "\nAssignments:" << endl;
        for (int i = 0; i < total.size(); i++) {
            cout << "Student " << i + 1 << " (Total=" << total[i] << ") -> Cluster " << label[i] + 1 << endl;
        }

        // Check for convergence
        if (new_cent == cent) {
            cout << "\n✅ Converged at iteration " << iter + 1 << "!" << endl;
            break;
        }

        cent = new_cent;
    }

    cout << "\n--- Final Results ---" << endl;
    for (int j = 0; j < k; j++)
        cout << "Final Center " << j + 1 << ": " << cent[j] << endl;
}
