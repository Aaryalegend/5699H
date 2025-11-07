#include <bits/stdc++.h>
using namespace std;

struct Record {
    string outlook;
    double temp;
    double humidity;
    string windy;
    string play;
};

int main() {
    vector<Record> data = {
        {"sunny",85,85,"FALSE","no"},
        {"sunny",80,90,"TRUE","no"},
        {"overcast",83,86,"FALSE","yes"},
        {"rainy",70,96,"FALSE","yes"},
        {"rainy",68,80,"FALSE","yes"},
        {"rainy",65,70,"TRUE","no"},
        {"overcast",64,65,"TRUE","yes"},
        {"sunny",72,95,"FALSE","no"},
        {"sunny",69,70,"FALSE","yes"},
        {"rainy",75,80,"FALSE","yes"},
        {"sunny",75,70,"TRUE","yes"},
        {"overcast",72,90,"TRUE","yes"},
        {"overcast",81,75,"FALSE","yes"},
        {"rainy",71,91,"TRUE","no"}
    };

    // input test case
    string outlook, windy;
    double temp, humidity;
    cout << "Enter Outlook (sunny/overcast/rainy): "; cin >> outlook;
    cout << "Enter Temperature: "; cin >> temp;
    cout << "Enter Humidity: "; cin >> humidity;
    cout << "Enter Windy (TRUE/FALSE): "; cin >> windy;

    vector<double> tempYes, tempNo, humYes, humNo;
    int yesCount=0, noCount=0;
    map<string,int> outlookYes, outlookNo, windyYes, windyNo;

    // separate data by class
    for(auto &r:data){
        if(r.play=="yes"){
            yesCount++;
            tempYes.push_back(r.temp);
            humYes.push_back(r.humidity);
            outlookYes[r.outlook]++;
            windyYes[r.windy]++;
        } else {
            noCount++;
            tempNo.push_back(r.temp);
            humNo.push_back(r.humidity);
            outlookNo[r.outlook]++;
            windyNo[r.windy]++;
        }
    }

    auto meanVar=[&](vector<double> v){
        double m=accumulate(v.begin(),v.end(),0.0)/v.size();
        double var=0; for(double x:v) var+=pow(x-m,2); var/=v.size();
        return pair<double,double>(m,var);
    };

    auto gaussian=[&](double x,double mean,double var){
        return (1/sqrt(2*M_PI*var))*exp(-pow(x-mean,2)/(2*var));
    };

    auto [meanTy,varTy]=meanVar(tempYes);
    auto [meanNy,varNy]=meanVar(tempNo);
    auto [meanHy,varHy]=meanVar(humYes);
    auto [meanHN,varHN]=meanVar(humNo);

    double pYes=(double)yesCount/data.size();
    double pNo =(double)noCount/data.size();

    double pOutYes=(double)outlookYes[outlook]/yesCount;
    double pOutNo =(double)outlookNo[outlook]/noCount;
    double pWinYes=(double)windyYes[windy]/yesCount;
    double pWinNo =(double)windyNo[windy]/noCount;

    double pTempYes=gaussian(temp,meanTy,varTy);
    double pTempNo =gaussian(temp,meanNy,varNy);
    double pHumYes =gaussian(humidity,meanHy,varHy);
    double pHumNo  =gaussian(humidity,meanHN,varHN);

    double probYes=pYes*pOutYes*pWinYes*pTempYes*pHumYes;
    double probNo =pNo *pOutNo *pWinNo *pTempNo *pHumNo;

    cout << "\nP(Play=Yes)="<<probYes<<"\nP(Play=No)="<<probNo<<endl;
    cout << "Predicted Play: " << (probYes>probNo?"YES":"NO") << endl;
}
