#include <bits/stdc++.h>
using namespace std;

struct Record {
    string gender, bank, location, deposit;
};

// Function to calculate conditional probability
double condProb(vector<Record> &data, string attr, string val, string target) {
    int match = 0, total = 0;
    for (auto &r : data) {
        if (r.deposit == target) {
            total++;
            if ((attr == "gender" && r.gender == val) ||
                (attr == "bank" && r.bank == val) ||
                (attr == "location" && r.location == val))
                match++;
        }
    }
    if (total == 0) return 0;
    return (double)match / total;
}

int main() {
    vector<Record> data = {
        {"male","sbi","pune","yes"},
        {"female","hdfc","mumbai","no"},
        {"male","icici","nagpur","yes"},
        {"male","boi","nashik","yes"},
        {"female","sbi","mumbai","no"},
        {"male","boi","pune","yes"},
        {"female","rbi","mumbai","yes"},
        {"female","hdfc","sangli","no"},
        {"male","icici","sangli","yes"},
        {"male","boi","mumbai","no"},
        {"female","rbi","sangli","yes"},
        {"male","sbi","mumbai","yes"},
        {"female","rbi","nagpur","no"},
        {"male","hdfc","nashik","yes"},
        {"female","icici","nashik","no"}
    };

    // take test input
    string gender, bank, location;
    cout << "Enter Gender (male/female): ";
    cin >> gender;
    cout << "Enter Bank (sbi/hdfc/icici/boi/rbi): ";
    cin >> bank;
    cout << "Enter Location (pune/mumbai/nagpur/nashik/sangli): ";
    cin >> location;

    // count prior probabilities
    int yesCnt = 0, noCnt = 0;
    for (auto &r : data) {
        if (r.deposit == "yes") yesCnt++;
        else noCnt++;
    }

    double pYes = (double)yesCnt / data.size();
    double pNo = (double)noCnt / data.size();

    // conditional probabilities
    double pGYes = condProb(data, "gender", gender, "yes");
    double pBYes = condProb(data, "bank", bank, "yes");
    double pLYes = condProb(data, "location", location, "yes");

    double pGNo = condProb(data, "gender", gender, "no");
    double pBNo = condProb(data, "bank", bank, "no");
    double pLNo = condProb(data, "location", location, "no");

    // final probabilities
    double probYes = pYes * pGYes * pBYes * pLYes;
    double probNo = pNo * pGNo * pBNo * pLNo;

    cout << fixed << setprecision(6);
    cout << "\nP(Yes) = " << probYes << "  P(No) = " << probNo << endl;
    cout << "Predicted Deposit: " << (probYes > probNo ? "YES" : "NO") << endl;

    return 0;
}
