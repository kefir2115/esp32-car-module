#include "State.h"
#include <cmath>

float load = 0, fuel = 0;
long epoch = -1;
int deg = 0, carDeg = 0, speed = 0, rpm = 0;
bool bt = false;
static State *instance = nullptr;

State &State::getState()
{
    if (!instance)
        instance = new State();
    return *instance;
}

float State::getLoad() const { return load; }
float State::getFuel() const { return fuel; }
long State::getEpoch() const { return epoch; }
int State::getDeg() const { return deg; }
int State::getCarDeg() const { return carDeg; }
int State::getSpeed() const { return speed; }
int State::getRpm() const { return rpm; }
bool State::getBluetooth() const { return bt; }

void State::setLoad(float v)
{
    if (std::fabs(load - v) > 1e-6f)
    {
        load = v;
    }
}

void State::setFuel(float v)
{
    if (std::fabs(fuel - v) > 1e-6f)
    {
        fuel = v;
    }
}

void State::setEpoch(long v)
{
    if (epoch != v)
    {
        epoch = v;
    }
}

void State::setDeg(int v)
{
    if (deg != v)
    {
        deg = v;
    }
}

void State::setCarDeg(int v)
{
    if (carDeg != v)
    {
        carDeg = v;
    }
}

void State::setSpeed(int v)
{
    if (speed != v)
    {
        speed = v;
    }
}

void State::setRpm(int v)
{
    if (rpm != v)
    {
        rpm = v;
    }
}

void State::setBluetooth(bool v)
{
    if (bt != v)
    {
        bt = v;
    }
}