#ifndef BUZZER_H
#define BUZZER_H

class Buzzer : public Actuator {
private:
    int pin;
public:
    explicit Buzzer(int pin = D1);

    void initialize() override;
    float Turn_ON();
    int Turn_OFF();
    void beep (unisgned int duration);
    int getPin() const;

    ~Buzzer() override = default;
};

#endif // BUZZR_H