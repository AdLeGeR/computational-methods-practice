#include "temperature_equation.h"
#include <iostream> 
using std::cin;
using std::cout;
using std::endl;

int main(){
    int type;
    cout << "Введите вариант: 1 - тестовая, 2 - не тестовая"<<endl;
    cin >> type;
    if (type == 1){
        cout << "Введите коэффициенты: "<<endl;
        double k1, k2, q1, q2, f1, f2, ksi, b=1, a=0;
        cout << "k1: "; cin >> k1;
        cout << "k2: "; cin >> k2;
        cout << "q1: "; cin >> q1;
        cout << "q2: "; cin >> q2;
        cout << "f1: "; cin >> f1;
        cout << "f2: "; cin >> f2;
        cout << "ksi: "; cin >> ksi;
        TemaperatureEquation te( [=](double x) [=](double x) -> double {return k1*x;}, );

    }
}