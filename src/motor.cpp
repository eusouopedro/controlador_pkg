#include "motor.h"

/*class Motor{
public:
    Motor(double K_, double tau_, double dt_){
        K = K_;
        tau = tau_;
        dt = dt_;
        w_vel = 0.0;
    }
    double simula(double controle){
        w_vel = w_vel + dt * ((-w_vel + K * controle) / tau);
        return w_vel;
    }
private:
    double K; //ganho
    double tau; //constante de tempo
    double dt;
    double w_vel;
};*/

Motor::Motor(double K_, double tau_, double dt_)
    : K(K_), tau(tau_), dt(dt_), w_vel(0.0) {}

double Motor::simula(double controle) {
    w_vel = w_vel + dt * ((-w_vel + K * controle) / tau);
    return w_vel;
}