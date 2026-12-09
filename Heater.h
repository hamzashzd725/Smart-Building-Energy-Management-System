#pragma once
#include<iostream>
#include<string>
#include<stdexcept>
#include "ElectricalDevice.h"
class Heater : public ElectricalDevice {
    private:
        double temperature;
        double timer;

        static const int heaterPriority = 2;
        static const int minTemp = 15;
        static const int maxTemp = 35;
        static const int tempCap = 30;

        static double checkTemperature (double t) {
            if (t < minTemp || t > maxTemp)
                throw invalid_argument("Heater: temperature must be between 15 and 35");
            return t;
        }

    public:
        Heater (int id, int rID, const string& name, double watts, bool isOn, double temp)
            : ElectricalDevice(id, rID, heaterPriority, name, watts, isOn),
              temperature(checkTemperature(temp)), timer(0.0) {
        }

        void setTemperature (double t) {
            setSetting(t);
        }
        void setTime (double hours) {
            if (hours < 0)
                throw invalid_argument("Heater: timer cannot be negative");
            timer = hours;
        }

        // Pure virtuals
        double powerCalc () const override {
            if (!getStatus())
                return 0.0;
            return getRating() * (temperature / maxTemp);
        }

        void updateDeviceBehaviour () override {
            if (getStatus() && temperature > tempCap)
                setSetting(tempCap);
        }

        void display () const override {
            cout<<"----------- HEATER -----------"<<endl;
            cout<<"ID: "<<getdeviceID()<<"   Room: "<<getroomID()<<endl;
            cout<<"Name: "<<getdeviceName()<<endl;
            cout<<"Status: "<<(getStatus() ? "ON" : "OFF")<<endl;
            cout<<"Rating: "<<getRating()<<" W"<<endl;
            cout<<"Temperature: "<<temperature<<" C"<<endl;
            cout<<"Current draw: "<<powerCalc()<<" W"<<endl;
            cout<<"------------------------------"<<endl;
        }

        string getType () const override {
            return "HEATER";
        }
        string getSettingName () const override {
            return "targetTemperatureC";
        }
        double getSettingValue () const override {
            return temperature;
        }

        void setSetting (double value) override {
            temperature = checkTemperature(value);
        }
};