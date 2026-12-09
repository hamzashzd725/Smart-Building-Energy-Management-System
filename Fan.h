#pragma once
#include<iostream>
#include<string>
#include<stdexcept>
#include "ElectricalDevice.h"

class Fan : public ElectricalDevice {
    private:
        int speed;

        static const int fanPriority = 1;
        static const int minSpeed = 1;
        static const int maxSpeed = 3;
        static const int speedCap = 1;

        static int checkSpeed (double value) {
            if (value < minSpeed || value > maxSpeed ||
                value != static_cast<int>(value))
                throw invalid_argument("Fan: speed level must be a whole number from 1 to 3");
            return static_cast<int>(value);
        }

    public:
        Fan (int id, int rID, const string& name, double watts, bool isOn, double level)
            : ElectricalDevice(id, rID, fanPriority, name, watts, isOn),
              speed(checkSpeed(level)) {
        }

        void controlSpeed (int s) {
            setSetting(s);
        }
        int getSpeed () const {
            return speed;
        }

        // Pure virtuals
        double powerCalc () const override {
            if (!getStatus())
                return 0.0;
            return (getRating() * speed) / maxSpeed;
        }

        void updateDeviceBehaviour () override {
            if (getStatus() && speed > speedCap)
                setSetting(speedCap);
        }

        void display () const override {
            cout<<"------------ FAN ------------"<<endl;
            cout<<"ID: "<<getdeviceID()<<"   Room: "<<getroomID()<<endl;
            cout<<"Name: "<<getdeviceName()<<endl;
            cout<<"Status: "<<(getStatus() ? "ON" : "OFF")<<endl;
            cout<<"Rating: "<<getRating()<<" W"<<endl;
            cout<<"Speed level: "<<speed<<endl;
            cout<<"Current draw: "<<powerCalc()<<" W"<<endl;
            cout<<"-----------------------------"<<endl;
        }

        string getType () const override {
            return "FAN";
        }
        string getSettingName () const override {
            return "speedLevel";
        }
        double getSettingValue () const override {
            return speed;
        }

        void setSetting (double value) override {
            speed = checkSpeed(value);
        }
};