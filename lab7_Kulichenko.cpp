#include <iostream>
#include <stack>
#include <cstdlib>
#include <ctime>
using namespace std;

bool chance(double p){
    return rand() / (double)RAND_MAX < p;
}


class StackModel{
    private:
    double mu;
    double eta;
    int steps;

    public:
    StackModel(double m, double e, int s){
        if(m < 0 || e > 1 || m > e){
            throw "Nekorektni imovirnosti: potribno 0 <= mu <= eta <= 1";
        }
        if(s <= 0){
            throw "Kilkist krokiv maie buty dodatnoiu";
        }
        mu = m;
        eta = e;
        steps = s;
    }

    double getMu() const{
        return mu;
    }

    double getEta() const{
        return eta;
    }

    int getSteps() const{
        return steps;
    }

    int runOnce() const{
        stack<int> st;
        int maxSize = 0;
        for(int i = 0; i < steps; i++){
            if(chance(mu)){
                st.push(rand() % 100);
                if((int)st.size() > maxSize){
                    maxSize = (int)st.size();
                }
            }
            if(chance(eta) && !st.empty()){
                st.pop();
            }
        }
        return maxSize;
    }

    double averageMax(int runs) const{
        long sum = 0;
        for(int i = 0; i < runs; i++){
            sum += runOnce();
        }
        return (double)sum / runs;
    }
};


void report(const StackModel& model, int runs){
    cout << "mu = " << model.getMu() << ", eta = " << model.getEta()
         << ", krokiv u kozhnomu eksperymenti = " << model.getSteps()
         << ", eksperymentiv = " << runs << endl;
    cout << "Serednii maksymalno neobkhidnyi rozmir steka = " << model.averageMax(runs) << endl;
}


int main(){
    srand((unsigned)time(0));

    cout << "===== Komplekt danykh 1 =====" << endl;
    try{
        StackModel m1(0.3, 0.5, 1000);
        report(m1, 1000);
    }
    catch(const char* msg){
        cout << "Pomylka: " << msg << endl;
    }

    cout << "\n===== Komplekt danykh 2 =====" << endl;
    try{
        StackModel m2(0.4, 0.4, 1000);
        report(m2, 1000);
    }
    catch(const char* msg){
        cout << "Pomylka: " << msg << endl;
    }

    cout << "\n===== Perevirka nekorektnykh danykh (mu > eta) =====" << endl;
    try{
        StackModel m3(0.7, 0.3, 1000);
        report(m3, 1000);
    }
    catch(const char* msg){
        cout << "Pomylka: " << msg << endl;
    }
}