#pragma once
#include<iostream>
#include<string>
#include<stdexcept>
#include "ElectricalDevice.h"
using namespace std;
class Light : public ElectricalDevice {
    private:
        double brightness;

        static const int lightPriority = 1;
        static const int brightnessCap = 50;

    public:
        Light (int id, int rID, const string& name, double watts, bool isOn, double bright)
            : ElectricalDevice(id, rID, lightPriority, name, watts, isOn), brightness(bright) {
            if (bright < 0.0 || bright > 100.0)
                throw invalid_argument("Light: brightness must be between 0 and 100");
        }

        void setBrightness (double b) {
            setSetting(b);
        }
        double getBrightness () const {
            return brightness;
        }

        // Pure virtuals
        double powerCalc () const override {
            if (!getStatus())
                return 0.0;
            return getRating() * (brightness / 100.0);
        }

        void updateDeviceBehaviour () override {
            if (getStatus() && brightness > brightnessCap)
                setSetting(brightnessCap);
        }

        void display () const override {
            cout<<"----------- LIGHT -----------"<<endl;
            cout<<"ID: "<<getdeviceID()<<"   Room: "<<getroomID()<<endl;
            cout<<"Name: "<<getdeviceName()<<endl;
            cout<<"Status: "<<(getStatus() ? "ON" : "OFF")<<endl;
            cout<<"Rating: "<<getRating()<<" W"<<endl;
            cout<<"Brightness: "<<brightness<<" %"<<endl;
            cout<<"Current draw: "<<powerCalc()<<" W"<<endl;
            cout<<"-----------------------------"<<endl;
        }

        string getType () const override {
            return "LIGHT";
        }
        string getSettingName () const override {
            return "brightnessPercent";
        }
        double getSettingValue () const override {
            return brightness;
        }

        void setSetting (double value) override {
            if (value < 0.0 || value > 100.0)
                throw invalid_argument("Light: brightness must be between 0 and 100");
            brightness = value;
        }
};