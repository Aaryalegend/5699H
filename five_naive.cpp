#include <bits/stdc++.h>
using namespace std;

struct Record {
    string age, income, studying, credit, buys;
};

int main() {
    vector<Record> data = {
        {"15-20","high","no","fair","yes"},
        {"20-40","low","yes","fair","yes"},
        {"40-55","medium","yes","fair","yes"},
        {"15-20","low","no","fair","no"},
        {"40-55","high","no","excellent","yes"},
        {"15-20","low","yes","fair","yes"},
        {"20-40","high","yes","excellent","no"},
        {"40-55","low","no","fair","yes"},
        {"15-20","high","yes","excellent","yes"},
        {"40-55","high","no","fair","yes"},
        {"15-20","low","yes","excellent","no"},
        {"40-55","high","yes","excellent","no"},
        {"20-40","medium","yes","excellent","yes"},
        {"15-20","medium","yes","fair","yes"},
        {"40-55","high","yes","excellent","yes"}
    };

    string age, income, studying, credit;
    cout << "Enter Age (15-20/20-40/40-55): "; cin >> age;
    cout << "Enter Income (low/medium/high): "; cin >> income;
    cout << "Enter Studying (yes/no): "; cin >> studying;
    cout << "Enter CreditRate (fair/excellent): "; cin >> credit;

    int yesCount = 0, noCount = 0;
    for (auto &r : data) (r.buys == "yes" ? yesCount : noCount)++;

    auto prob = [&](string attr, string val, string target){
        int match = 0, total = 0;
        for (auto &r : data)
            if (r.buys == target) {
                total++;
                if ((attr == "age" && r.age == val) ||
                    (attr == "income" && r.income == val) ||
                    (attr == "studying" && r.studying == val) ||
                    (attr == "credit" && r.credit == val))
                    match++;
            }
        return total ? (double)match / total : 0;
    };

    double pYes = (double)yesCount / data.size();
    double pNo = (double)noCount / data.size();

    double pAgeYes = prob("age", age, "yes"), pIncYes = prob("income", income, "yes");
    double pStuYes = prob("studying", studying, "yes"), pCreYes = prob("credit", credit, "yes");
    double pAgeNo  = prob("age", age, "no"),  pIncNo  = prob("income", income, "no");
    double pStuNo  = prob("studying", studying, "no"), pCreNo  = prob("credit", credit, "no");

    double yesProb = pYes * pAgeYes * pIncYes * pStuYes * pCreYes;
    double noProb  = pNo  * pAgeNo  * pIncNo  * pStuNo  * pCreNo;

    cout << "\nP(Yes) = " << yesProb << "\nP(No) = " << noProb << endl;
    cout << "\nPredicted Class: " << (yesProb > noProb ? "YES (Buys PC)" : "NO (Doesn't Buy PC)") << endl;
}
