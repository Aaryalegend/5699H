#include <bits/stdc++.h>
using namespace std;

struct Row {
    double temp;
    double hum;
    string outlook;
    bool wind;
    string label;
};

struct Summary {
    double temp_mean, temp_var;
    double hum_mean, hum_var;
    map<string, int> outlook_counts;
    map<bool, int> wind_counts;
    int total;
};

double mean(const vector<double>& v) {
    return accumulate(v.begin(), v.end(), 0.0) / v.size();
}

double variance(const vector<double>& v) {
    double m = mean(v);
    double sum = 0.0;
    for (double x : v) sum += (x - m) * (x - m);
    return v.empty() ? 0 : sum / v.size();
}

double gaussian(double x, double m, double var) {
    if (var == 0) return 1.0;
    double exponent = exp(-pow(x - m, 2) / (2 * var));
    return (1.0 / sqrt(2 * M_PI * var)) * exponent;
}

int main() {
    vector<Row> data = {
        {65.0, 60.0, "rainy", true, "no"},
        {64.4, 75.7, "overcast", false, "yes"},
        {82.0, 86.8, "sunny", true, "no"},
        {94.0, 75.0, "sunny", false, "yes"},
        {67.4, 60.7, "overcast", true, "no"},
        {73.6, 66.8, "sunny", false, "yes"},
        {50.5, 86.7, "rainy", true, "no"},
        {68.0, 0.6, "rainy", false, "yes"},
        {79.0, 64.5, "sunny", false, "yes"},
        {65.0, 96.0, "rainy", false, "yes"}
    };

    // Split by class
    map<string, vector<Row>> class_data;
    for (auto& d : data)
        class_data[d.label].push_back(d);

    // Priors
    map<string, double> priors;
    for (auto& [c, v] : class_data)
        priors[c] = (double)v.size() / data.size();

    // Compute summaries
    map<string, Summary> summary;
    for (auto& [c, rows] : class_data) {
        vector<double> temps, hums;
        map<string, int> outlook_counts;
        map<bool, int> wind_counts;

        for (auto& r : rows) {
            temps.push_back(r.temp);
            hums.push_back(r.hum);
            outlook_counts[r.outlook]++;
            wind_counts[r.wind]++;
        }

        summary[c] = {
            mean(temps),
            variance(temps),
            mean(hums),
            variance(hums),
            outlook_counts,
            wind_counts,
            (int)rows.size()
        };
    }

    auto predict = [&](const Row& x) {
        map<string, double> probs;
        for (auto& [c, s] : summary) {
            double logp = log(priors[c]);

            // Continuous
            logp += log(gaussian(x.temp, s.temp_mean, s.temp_var));
            logp += log(gaussian(x.hum, s.hum_mean, s.hum_var));

            // Categorical with Laplace smoothing
            double outlook_prob = (s.outlook_counts[x.outlook] + 1.0) / (s.total + s.outlook_counts.size());
            double wind_prob = (s.wind_counts[x.wind] + 1.0) / (s.total + s.wind_counts.size());

            logp += log(outlook_prob);
            logp += log(wind_prob);

            probs[c] = logp;
        }

        // Return class with max probability
        string best_class;
        double best_prob = -1e18;
        for (auto& [c, p] : probs) {
            if (p > best_prob) {
                best_prob = p;
                best_class = c;
            }
        }
        return best_class;
    };

    // Test accuracy
    int correct = 0;
    for (auto& d : data)
        if (predict(d) == d.label) correct++;

    double accuracy = (double)correct / data.size() * 100.0;
    cout << "Accuracy: " << fixed << setprecision(2) << accuracy << "%\n";

    // Predict for a new sample
    Row test = {72.0, 70.0, "sunny", false, ""};
    cout << "Prediction for [72.0, 70.0, sunny, false] => " << predict(test) << endl;

    return 0;
}
