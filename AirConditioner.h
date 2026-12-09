#pragma once
#include<iostream>
#include<string>
#include<stdexcept>
#include "ElectricalDevice.h"
using namespace std;
class AirConditioner : public ElectricalDevice {
    private:
        double Temperature, co2Index;
        string mode;
        double sleepTime;

        static const int acPriority = 2;
        static const int minTemp = 16;
        static const int maxTemp = 30;
        static const int tempFloor = 18;

        static double checkTemperature (double t) {
            if (t < minTemp || t > maxTemp)
                throw invalid_argument("AC: temperature must be between 16 and 30");
            return t;
        }

        static string checkMode (const string& m) {
            if (m != "cool" && m != "fan" && m != "auto")
                throw invalid_argument("AC: mode must be cool, fan or auto");
            return m;
        }

    public:
        AirConditioner (int id, int rID, const string& name, double watts, bool isOn,
                        double temp, const string& m, double co2)
            : ElectricalDevice(id, rID, acPriority, name, watts, isOn),
              Temperature(checkTemperature(temp)), co2Index(co2),
              mode(checkMode(m)), sleepTime(0.0) {
            if (co2 < 0.0)
                throw invalid_argument("AC: CO2 index cannot be negative");
        }

        AirConditioner (int id, int rID, const string& name, double watts, bool isOn,
                        double temp)
            : AirConditioner(id, rID, name, watts, isOn, temp, "cool", 0.45) {
        }

        void setTemperature (double t) {
            setSetting(t);
        }

        void setMode (const string& m) {
            mode = checkMode(m);
        }

        void setSleepTime (double hours) {
            if (hours < 0.0)
                throw invalid_argument("AC: sleep time cannot be negative");
            sleepTime = hours;
        }

        double getTemperature () const {
            return Temperature;
        }

        double calculateCarbonEmission (double hours) {
            return powerConsumtion(hours) * co2Index;
        }

        // Pure virtuals
        double powerCalc () const override {
            if (!getStatus())
                return 0.0;
            double factor = (maxTemp - Temperature) / (maxTemp - minTemp);
            return getRating() * (0.5 + 0.5 * factor);
        }

        void updateDeviceBehaviour () override {
            if (getStatus() && Temperature < tempFloor)
                setSetting(tempFloor);
        }

        void display () const override {
            cout<<"------------- AC -------------"<<endl;
            cout<<"ID: "<<getdeviceID()<<"   Room: "<<getroomID()<<endl;
            cout<<"Name: "<<getdeviceName()<<endl;
            cout<<"Status: "<<(getStatus() ? "ON" : "OFF")<<endl;
            cout<<"Rating: "<<getRating()<<" W"<<endl;
            cout<<"Mode: "<<mode<<endl;
            cout<<"Temperature: "<<Temperature<<" C"<<endl;
            cout<<"Sleep time: "<<sleepTime<<" hours"<<endl;
            cout<<"Current draw: "<<powerCalc()<<" W"<<endl;
            cout<<"------------------------------"<<endl;
        }

        string getType () const override {
            return "AC";
        }

        string getSettingName () const override {
            return "targetTemperatureC";
        }

        double getSettingValue () const override {
            return Temperature;
        }

        void setSetting (double value) override {
            Temperature = checkTemperature(value);
        }
};