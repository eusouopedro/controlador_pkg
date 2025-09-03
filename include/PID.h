#pragma once

class PID{
public:
    PID(double Kp_, double Ki_, double Kd_, double dt_);
    double calcula(double setpoint, double medida);
private:
    double Kp, Ki, Kd;
    double dt;
    double integral;
    double erro_anterior;
};

//double PID(double Kp, double Ki, double Kd, double erro, double dt);