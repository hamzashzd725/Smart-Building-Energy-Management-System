#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include <stdexcept>
#include <ostream>
using namespace std;

struct tempRange {
    double lower;
    double upper;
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
    private:
        int deviceID, roomID, priority;
        string deviceName;
        Power devicePower;
        bool deviceStatus;
        static double tarrif;
        static int deviceCount;
    protected:
        ElectricalDevice (ElectricalDevice& obj) {
            deviceID = obj.deviceID;
            deviceName = obj.deviceName;
            deviceStatus = obj.deviceStatus;
            roomID = obj.roomID;
            devicePower = obj.devicePower;
            priority = obj.priority;
        }
    public:
        ElectricalDevice (int id, int rID, int p, const string& name, double watts, bool isOn): deviceID(id), roomID(rID), priority(p), deviceName(name), deviceStatus(isOn) {
            if (id <= 0)
                throw invalid_argument("Device ID must be positive");
            if (rID <= 0)
                throw invalid_argument("Room ID must be positive");
            if (p < 0)
                throw invalid_argument("Priority cannot be negative");
            if (watts < 0)
                throw invalid_argument("Power rating cannot be negative");
            if (name.empty())
                throw invalid_argument("Device name cannot be empty");
            if (name.find(' ') != string::npos)
                throw invalid_argument("Device name cannot contain spaces");
            devicePower.power = 0.0;
            devicePower.consumtion = 0.0;
            devicePower.rating = watts;
            deviceCount++;
        }
        virtual double powerCalc () const = 0;
        virtual void updateDeviceBehaviour() = 0;
        virtual void display () const = 0;
        virtual string getType() const = 0;
        virtual string getSettingName() const = 0;
        virtual double getSettingValue() const = 0;
        virtual void setSetting(double value) = 0;

        virtual void deviceOnOff () {
            deviceStatus = !deviceStatus;
        }
        void setStatus(bool val) {
            deviceStatus = val;
        }
        double powerConsumtion(double hours) {
            double p = (powerCalc() * hours) / 1000;
            devicePower.consumtion = p;
            return p;
        }
        double cost(double hours) {
            return tarrif * powerConsumtion(hours);
        }

        int getdeviceID() const {
            return deviceID;
        }
        int getroomID() const {
            return roomID;
        }
        string getdeviceName() const {
            return deviceName;
        }
        int getPriority() const {
            return priority;
        }
        double getRating() const {
            return devicePower.rating;
        }
        bool getStatus() const {
            return deviceStatus;
        }
        void setRating(double val) {
            if (val < 0) {
                throw invalid_argument("Rating cannot be below 0");
            }
            devicePower.rating = val; 
        }
        void setTarrif(double v) {
            if (v < 0) {
                throw invalid_argument("Tarrif cannot be below 0");
            }
            tarrif = v;
        }
        double getTarrif() const {
            return tarrif;
        }
        virtual ~ElectricalDevice () {
            cout<<"DELETING DEVICE WITH ID: "<<deviceID<<endl;
        }
        friend ostream& operator<<(ostream&out, ElectricalDevice& obj) {
            out<<"==========DEVICE INFO=========="<<endl;
            out<<"Device ID: "<<obj.deviceID<<endl;
            out<<"Device Name: "<<obj.deviceName<<endl;
            out<<"Device Status: "<<obj.deviceStatus<<endl;
            out<<"Power Consumtion: "<<obj.powerCalc()<<endl;
            out<<"==============================="<<endl;
            return out;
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
        void display() {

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
        ~Room() {
            delete [] device;
        }
};

class Building {
    //
    private:
        // Room, Total power consumtion, total number of rooms, under comfort range
        Room *rooms;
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