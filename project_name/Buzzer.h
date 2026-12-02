#ifndef BUZZER_H
#define BUZZER_H

class Buzzer : public Sensor {
private: {
public:
    Buzzer(int pin);
    void buzz();
    void stopBuzz();
private:
    int _pin;
};

#endif // POTENTIOMETERSENSOR_H