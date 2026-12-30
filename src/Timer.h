#pragma once

#include <utility>
#include <vector>

class Time {
protected:
    double lastTime = 0.0;
    double deltaTime = 0.0;
    std::vector<std::pair<double, double>> tempo;
    void InitializeTime();
    double SetDeltaTime();

public:
    Time();
    unsigned int SetMeasureTempo(double tempo_);
    bool MeasureTempo(unsigned int id);
    void ResetMeasureTempo(unsigned int id);
    bool Tempometer(unsigned int id);
    double getDeltaTime();
};
