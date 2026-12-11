#include <vector>

using std::vector;

class TemaperatureEquation{
    int n; // количество узлов
    double h; //ширина сетки
    int gu_type; // тип граничного условия
    vector<double> ai, di, phi, v; // массивы аргументов
    double mu1, mu2, M1, M2, gamma1, gamma2, theta1, theta2, a, b;// параметры
public:
    TemaperatureEquation(double (*k)(double), double (*k_int)(double), double (*q)(double), double (*q_int)(double), 
                        double (*f)(double),
                        double (*f_int)(double), double a, double b, int n, int gu_type, double mu1=0, double mu2=0, 
                        double M1=0, double M2=0, double gamma1=0, double gamma2=0, double theta1=0, double theta2=0);
};