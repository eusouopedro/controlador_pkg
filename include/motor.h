#pragma once

class Motor{
public:
    Motor(double K_, double tau_, double dt_);
    double simula(double controle);
private:
    double K;
    double tau;
    double dt;
    double w_vel;
};