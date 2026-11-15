#pragma once

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct tempRange {
    double lower;
    double upper;
};

struct t {
    int hours;
    int minutes;
    int seconds;
};

struct lightType {
    bool white;
    bool yellow;
    bool blue;
};

struct Power {
    double power;
    double consumtion;
    double rating;
};

class ElectricalDevice {
    // 
    private:
        // ID , Room ID, Scenario, time stamp, 
        string Scenario;
        t time;
    protected:
        // Name, Power Rating, Status, Energy, Cost
        int deviceID, RoomID, priority;
        string deviceName;
        double Energy, Cost;
        Power devicePower;
        bool status;
    public:
        // Power Calculation, Power Consumption, Updating Device Behaviour, Display
        ElectricalDevice () {
            
        }
        virtual double powerCalc () {

        }

        virtual double powerConsumtion () {

        }
        virtual void updateDeviceBehaviour() {

        }
        virtual void display () {

        }
        virtual void deviceOnOff () {

        }
        virtual ~ElectricalDevice () {
            cout<<"DELETING DEVICE WITH ID: "<<deviceID<<endl;
        } 
};

class AirConditioner : public ElectricalDevice {
    //
    private:
        // Temp, Mode, Co2 Index, ID
        double Temperature, co2Index;
        string mode;
    public:
        // Sleep, Temperature Set, Display, Carbon emission calculation
        void setSleepTime() {

        }
        void setTemperature() {

        }
        void display() {

        }
        void calculateCarbonEmission() {

        }
        double powerCalc() {

        }
        void updateDeviceBehaviour() {

        }
        double powerConsumtion() {

        }
};

class Light : public ElectricalDevice {
    //
    private:
        // WHite, Yellow, Blue, Type, ID, brightness
        lightType light;
        float brightness;
    public:
        // display, sleep
        void setBrightness() {

        }
        void setMode() {

        }
        void display() {

        }
        double powerCalc() {

        }
        void updateDeviceBehaviour() {

        }
        double powerConsumtion() {
            
        }
};

class Fan : public ElectricalDevice {
    private:
        // Motor Type, Mode, Speed, ID
        string motorType;
        int speed;

    protected:
    //
    public:
        // Control speed, change mode, display
        void controlSpeed() {

        }
        void changeMode() {
            
        }
        double powerCalc() {

        }
        void updateDeviceBehaviour() {

        }
        double powerConsumtion() {
            
        }
        void display() {

        }
};

class Heater : public ElectricalDevice {
    //
    private:
        // temp, ID
        double temperature;
    public:
        // temp control, timer,
        double setTemperature() {

        }
        void setTime() {

        }
        double powerCalc() {

        }
        void updateDeviceBehaviour() {

        }
        double powerConsumtion() {
            
        } 
};

class Room {
    //
    private:
        // room ID, Electrical device, comfort range, acceptable temp, power consumption
        int roomID, numDevices;
        ElectricalDevice *device;
        double acceptableTemperature;
        tempRange range;
        Power roomPower;
    public:
        // display, set Range, Set temperature, Calc power consumtion
        void display() {

        }
        void setRangeTemp() {

        }
        void calculateRoomPower() {

        }
        void setRoomTemp() {

        }
};

class Building {
    //
    private:
        // Room, Total power consumtion, total number of rooms, under comfort range
        Room *room;
        Power buildingPower;
        int numRooms, comfortRooms;
    public:
    // calc power consumption
    void calculateTotalPowerConsumtion() {

    }
};

class DataLogger {
    //
    private:
    // Input file, Room, Building, ELectrical device
    ifstream infile;
    ofstream ofile;
    Room *rooms;
    Building* buildings;
    ElectricalDevice* devices;
    protected:
    
    public:
    // building, devices, Set values by reading each file in objects of Room, Building and electrical devices
    void getValues() {

    }
    void logData() {

    }
};

/*
 class GUI {

};
*/
