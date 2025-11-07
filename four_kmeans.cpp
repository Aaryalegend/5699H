// #include <iostream>
// #include <vector>
// #include <cmath>
// #include <limits>

// using namespace std;

// struct Employee {
//     string name;
//     int id;
//     double salary;     // use numeric salary
//     int exp;           // encode experience: low=1, medium=2, high=3 for example
//     string gender;
//     long phone;
//     int cluster;       // cluster assigned
// };

// // Euclidean distance between two points in 2D (salary, exp)
// double distance(const Employee& a, const Employee& b) {
//     return sqrt(pow(a.salary - b.salary, 2) + pow(a.exp - b.exp, 2));
// }

// int main() {
//     // Initialize dataset
//     vector<Employee> data = {
//         {"x", 101, 10000, 1, "male", 250311, -1},
//         {"y", 102, 55000, 3, "female", 251665, -1},
//         {"z", 103, 32000, 2, "male", 240238, -1},
//         {"a", 104, 12000, 3, "female", 200200, -1},
//         {"b", 105, 51500, 1, "male", 240240, -1}
//     };

//     int k = 3;  // Number of clusters
//     vector<Employee> centroids(k);

//     // Initialize centroids as first k points (simple initialization)
//     for (int i = 0; i < k; ++i) {
//         centroids[i] = data[i];
//     }

//     bool changed;
//     int iterations = 0;
//     do {
//         changed = false;
//         // Assign clusters
//         for (auto& emp : data) {
//             int bestCluster = 0;
//             double bestDist = distance(emp, centroids[0]);
//             for (int c = 1; c < k; ++c) {
//                 double d = distance(emp, centroids[c]);
//                 if (d < bestDist) {
//                     bestDist = d;
//                     bestCluster = c;
//                 }
//             }
//             if (emp.cluster != bestCluster) {
//                 emp.cluster = bestCluster;
//                 changed = true;
//             }
//         }

//         // Recalculate centroids
//         vector<double> sumSalary(k, 0);
//         vector<double> sumExp(k, 0);
//         vector<int> count(k, 0);

//         for (const auto& emp : data) {
//             int c = emp.cluster;
//             sumSalary[c] += emp.salary;
//             sumExp[c] += emp.exp;
//             count[c]++;
//         }

//         for (int c = 0; c < k; ++c) {
//             if (count[c] > 0) {
//                 centroids[c].salary = sumSalary[c] / count[c];
//                 centroids[c].exp = sumExp[c] / count[c];
//             }
//         }
//         iterations++;
//     } while (changed && iterations < 100);

//     // Output clusters
//     for (const auto& emp : data) {
//         cout << "Employee " << emp.name << " (ID " << emp.id << ") assigned to cluster " << emp.cluster << endl;
//     }

//     cout << endl << "Centroids after clustering:" << endl;
//     for (int i = 0; i < k; ++i) {
//         cout << "Cluster " << i << ": Salary = " << centroids[i].salary << ", Exp = " << centroids[i].exp << endl;
//     }
//     return 0;
// }

#include <bits/stdc++.h>
using namespace std;

double dist(pair<double,double> a, vector<double> c) {
    return sqrt(pow(a.first - c[0], 2) + pow(a.second - c[1], 2));
}

int main() {
    vector<pair<double,double>> data = {
        {10000,2}, {55000,3}, {32000,1}, {12000,5}, {51500,2}
    };

    int k = 3;
    vector<vector<double>> cent = { 
        {data[0].first, data[0].second}, 
        {data[1].first, data[1].second}, 
        {data[2].first, data[2].second} 
    };
    vector<int> label(data.size());

    for (int iter = 0; iter < 100; iter++) {
        for (int i = 0; i < data.size(); i++) {
            double mn = 1e18; int idx = 0;
            for (int j = 0; j < k; j++) {
                double d = dist(data[i], cent[j]);
                if (d < mn) mn = d, idx = j;
            }
            label[i] = idx;
        }

        vector<vector<double>> newC(k, vector<double>(2, 0));
        vector<int> cnt(k, 0);
        for (int i = 0; i < data.size(); i++) {
            cnt[label[i]]++;
            newC[label[i]][0] += data[i].first;
            newC[label[i]][1] += data[i].second;
        }
        for (int j = 0; j < k; j++)
            if (cnt[j]) {
                newC[j][0] /= cnt[j];
                newC[j][1] /= cnt[j];
            }
        cent = newC;
    }

    for (int i = 0; i < data.size(); i++)
        cout << "Employee " << i+1 << " (Salary=" << data[i].first 
             << ", Exp=" << data[i].second << ") -> Cluster " << label[i]+1 << endl;
}
