#include "sweep.h"
#include "temperature_equation.h"
#include <vector>

using std::vector;


TemaperatureEquation::TemaperatureEquation(double (*k)(double), double (*k_int)(double), double (*q)(double), double (*q_int)(double), 
                        double (*f)(double),
                        double (*f_int)(double), double a, double b, int n, int gu_type, double mu1=0, double mu2=0, 
                        double M1=0, double M2=0, double gamma1=0, double gamma2=0, double theta1=0, double theta2=0):
                        mu1{mu1}, mu2{mu2},M1{M1},M2{M2},gamma1{gamma1},gamma2{gamma2},theta1{theta1}, theta2{theta2}, gu_type{gu_type}, n{n},
                        a{a}, b{b}{
        ai.resize(n+1);
        di.resize(n+1);
        phi.resize(n+1);
        h = (b-a)/n;
        double phi_prev = (double)1/h*f_int(a+h/2);
        double d_prev = 1/h*q_int(a+h/2);
        double a_next, phi_next, d_next;
        for (int i = 1; i < n-1; i++){
            double xi = a + h*i;
            ai[i] = h/(k_int(xi)-k_int(xi-h));
            phi_next = 1/h*f_int(xi+h/2);
            phi[i] = phi_next - phi_prev;
            phi_prev = phi_next;
            d_next = 1/h*q_int(xi+h/2);
            di[i] = d_next - d_prev;
            d_prev = d_next;
        }
        ai[n] = h/(k_int(b)-k_int(b-h));
        TridiagonalSystem ts = TridiagonalSystem(n);
        for(int i = 1; i < n-1; i++){
            ts.A[i] = ai[i]/(h*h);
            ts.B[i] = ai[i+1]/(h*h);
            ts.C[i] = ai[i]/(h*h) + ai[i+1]/(h*h) + di[i];
            ts.phi[i] = phi[i];
        }
        if(gu_type == 1){
            ts.kp1 = 0.0;
            ts.mu1 = mu1;
            ts.kp2 = 0.0;
            ts.mu2 = mu2;
        } else if( gu_type == 2){
            ts.kp1 = 1.0;
            ts.mu1 = M1 * h / ai[1];
            ts.kp2 = 1.0;
            ts.mu2 = M2 * h / ai[n];
        }else if( gu_type == 3){
            ts.kp1 = ai[1] / (ai[1] + gamma1 * h);
            ts.mu1 = gamma1 * h * theta1 / (ai[1] + gamma1 * h);
            ts.kp1 = ai[n] / (ai[n] + gamma2 * h);
            ts.mu1 = gamma2 * h * theta2 / (ai[n] + gamma2 * h);
        }
        GeneralSweepStrategy sweep;
        v = sweep.sweep(ts);

    }

