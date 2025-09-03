#include "PID.h"

#include "PID.h"

PID::PID(double Kp_, double Ki_, double Kd_, double dt_)
    : Kp(Kp_), Ki(Ki_), Kd(Kd_), dt(dt_), integral(0.0), erro_anterior(0.0) {}

double PID::calcula(double setpoint, double medida) {
    double erro = setpoint - medida;

    integral += erro * dt;
    double derivada = (erro - erro_anterior) / dt;

    double saida = (Kp * erro) + (Ki * integral) + (Kd * derivada);

    erro_anterior = erro;
    return saida;
}



/*class PID{
public:
    PID(double Kp_, double Ki_, double Kd_, double dt_){
        Kp = Kp_;
        Ki = Ki_;
        Kd = Kd_;
        dt = dt_;
        integral = 0.0;
        erro_anterior = 0.0;
    }
    double calcula(double setpoint, double medida){
        double erro = setpoint - medida;
        integral += erro * dt;
        double saida = (Kp*erro)+(integral*Ki)+(((erro-erro_anterior)/dt)*Kd);
        erro_anterior = erro;
        return saida;
    }
        
private:
    double Kp, Ki, Kd;
    double dt;
    double integral;
    double erro_anterior;

};*/

// double PID(double Kp, double Ki, double Kd, double erro, double dt){
//     static double erro_acumulado = 0.0;
//     static double erro_anterior = 0.0;
    
//     double P = Kp * erro;

//     erro_acumulado += erro * dt;
//     double I = Ki * erro_acumulado;

//     double D = (erro-erro_anterior) * Kd;

//     erro_anterior = erro;

//     return (P+I+D);
// }