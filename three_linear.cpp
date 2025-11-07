#include <iostream>
#include <vector>

using namespace std;

// Compute mean of a vector
double mean(const vector<double>& v) {
    double sum = 0;
    for (auto val : v) sum += val;
    return sum / v.size();
}

int main() {
    // Dataset: Age (x) and Salary in thousands (y)
    vector<double> age = {25, 27, 27, 28, 29, 30, 29, 30, 35, 35, 48};
    vector<double> salary = {10, 15, 17, 17, 20, 25, 25, 20, 32, 35, 32}; // salary in thousands
    
    double x_mean = mean(age);
    double y_mean = mean(salary);
    
    double numerator = 0, denominator = 0;
    for (size_t i = 0; i < age.size(); ++i) {
        numerator += (age[i] - x_mean) * (salary[i] - y_mean);
        denominator += (age[i] - x_mean) * (age[i] - x_mean);
    }
    
    // slope (m)
    double m = numerator / denominator;
    // intercept (c)
    double c = y_mean - m * x_mean;
    
    cout << "Linear Regression Equation: Salary = " << m << " * Age + " << c << endl;
    
    // // Predict salary for each age in dataset
    // cout << "Age\tActual Salary\tPredicted Salary" << endl;
    // for (size_t i = 0; i < age.size(); ++i) {
    //     double predicted_salary = m * age[i] + c;
    //     cout << age[i] << "\t" << salary[i] << "k\t\t" << predicted_salary << "k" << endl;
    // }
    
    // Example: Predict salary for new age value

    double new_age;
    cout<< "enter new age: \n";
    cin>> new_age;
    double predicted_salary = m * new_age + c;
    cout << "Predicted salary for Age " << new_age << " is: " << predicted_salary * 1000 << endl;
    
    return 0;
}
