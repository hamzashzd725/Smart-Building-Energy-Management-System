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
        ElectricalDevice (const ElectricalDevice& obj) {
            deviceID = obj.deviceID;
            deviceName = obj.deviceName;
            deviceStatus = obj.deviceStatus;
            roomID = obj.roomID;
            devicePower = obj.devicePower;
            priority = obj.priority;
            deviceCount++;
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
        static void setTarrif(double v) {
            if (v < 0) {
                throw invalid_argument("Tarrif cannot be below 0");
            }
            tarrif = v;
        }
        static double getTarrif() {
            return tarrif;
        }
        virtual ~ElectricalDevice () {
            cout<<"DELETING DEVICE WITH ID: "<<deviceID<<endl;
            deviceCount--;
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
    private:
        double Temperature, co2Index;
        string mode;
        double sleepTime;

         int acPriority = 2;
         int minTemp = 16;
         int maxTemp = 30;
         int tempFloor = 18;  

        double checkTemperature (double t) const {
            if (t < minTemp || t > maxTemp)
                throw invalid_argument("AC: temperature must be between 16 and 30");
            return t;
        }

        string checkMode (const string& m) const {
            if (m != "cool" && m != "fan" && m != "auto")
                throw invalid_argument("AC: mode must be cool, fan or auto");
            return m;
        }

    public:
        AirConditioner (int id, int rID, string name, double watts, bool isOn, double temp, string m, double co2): ElectricalDevice(id, rID, acPriority, name, watts, isOn),
              Temperature(checkTemperature(temp)), co2Index(co2),
              mode(checkMode(m)), sleepTime(0.0) {
            if (co2 < 0.0)
                throw invalid_argument("AC: CO2 index cannot be negative");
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

        // kg of CO2 = energy in kWh * co2Index
        double calculateCarbonEmission (double hours) {
            return powerConsumtion(hours) * co2Index;
        }

        // Pure virtuals
        double powerCalc () const override {
            if (!getStatus())
                return 0.0;
            // 100% of rating at minTemp, 50% of rating at maxTemp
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
            return "temperatureCelsius";
        }

        double getSettingValue () const override {
            return Temperature;
        }

        void setSetting (double value) override {
            Temperature = checkTemperature(value);
        }
};

class Light : public ElectricalDevice {
    private:
        double brightness;
        int lightPriority = 1; 
        int brightnessCap = 50;

    public:
        Light (int id, int rID, string name, double watts, bool isOn, double bright) : ElectricalDevice(id, rID, lightPriority, name, watts, isOn), brightness(bright) {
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
        double powerCalc () const {
            if (!getStatus())
                return 0.0;
            return getRating() * (brightness / 100.0);
        }

        void updateDeviceBehaviour () {
            if (getStatus() && brightness > brightnessCap)
                setSetting(brightnessCap);
        }

        void display () const {
            cout<<"----------- LIGHT -----------"<<endl;
            cout<<"ID: "<<getdeviceID()<<"   Room: "<<getroomID()<<endl;
            cout<<"Name: "<<getdeviceName()<<endl;
            cout<<"Status: "<<(getStatus() ? "ON" : "OFF")<<endl;
            cout<<"Rating: "<<getRating()<<" W"<<endl;
            cout<<"Brightness: "<<brightness<<" %"<<endl;
            cout<<"Current draw: "<<powerCalc()<<" W"<<endl;
            cout<<"-----------------------------"<<endl;
        }
        string getType () const {
            return "LIGHT";
        }
        string getSettingName () const {
            return "brightnessPercent";
        }
        double getSettingValue () const {
            return brightness;
        }

        // The ONE place brightness is validated and changed after construction.
        void setSetting (double value) {
            if (value < 0.0 || value > 100.0)
                throw invalid_argument("Light: brightness must be between 0 and 100");
            brightness = value;
        }
};

class Fan : public ElectricalDevice {
    private:
        int speed;                             

        int fanPriority = 1;
        int minSpeed = 1;
        int maxSpeed = 3;
        int speedCap = 1;

        int checkSpeed (double value) {
            if (value < minSpeed || value > maxSpeed)
                throw invalid_argument("Fan: speed level must be a whole number from 1 to 3");
            return value;
        }

    public:
        Fan (int id, int rID, string name, double watts, bool isOn, double level) : ElectricalDevice(id, rID, fanPriority, name, watts, isOn),
              speed(checkSpeed(level)) {
            }
        void controlSpeed (int s) {
            setSetting(s);
        }
        int getSpeed () const {
            return speed;
        }
        double powerCalc () const {
            if (!getStatus())
                return 0.0;
            return (getRating() * speed) / maxSpeed;
        }

        void updateDeviceBehaviour () {
            if (getStatus() && speed > speedCap)
                setSetting(speedCap);
        }

        void display () const {
            cout<<"------------ FAN ------------"<<endl;
            cout<<"ID: "<<getdeviceID()<<"   Room: "<<getroomID()<<endl;
            cout<<"Name: "<<getdeviceName()<<endl;
            cout<<"Status: "<<(getStatus() ? "ON" : "OFF")<<endl;
            cout<<"Rating: "<<getRating()<<" W"<<endl;
            cout<<"Speed level: "<<speed<<endl;
            cout<<"Current draw: "<<powerCalc()<<" W"<<endl;
            cout<<"-----------------------------"<<endl;
        }

        string getType () const {
            return "FAN";
        }
        string getSettingName () const {
            return "speedLevel";
        }
        double getSettingValue () const {
            return speed;
        }

        void setSetting (double value) {
            speed = checkSpeed(value);
        }
};

class Heater : public ElectricalDevice {
    private:
        double temperature;
        double timer;
         int heaterPriority = 2;
         int minTemp = 15;
         int maxTemp = 35;
         int tempCap = 30;

        double checkTemperature(double t)  {
            if (t < minTemp || t > maxTemp)
                throw invalid_argument("Heater: temperature must be between 15 and 35");
            return t;
        }
    public:
        Heater(int id, int rID, string name, double watts, bool isOn, double temp): ElectricalDevice(id, rID, heaterPriority, name, watts, isOn),
              temperature(checkTemperature(temp)), timer(0.0) {}

        void setTemperature(double t)
         { 
            setSetting(t); 
        }
        void setTime(double hours) {
            if (hours < 0) throw invalid_argument("Heater: timer cannot be negative");
            timer = hours;
        }

        double powerCalc() override {
            if (!getStatus())
             return 0.0;
            return getRating() * (temperature / maxTemp);
        }
        void updateDeviceBehaviour() override {
            if (getStatus() && temperature > tempCap) 
            setSetting(tempCap);
        }
        void display()  override { 
             cout<<"------------ HEATER ------------"<<endl;
            cout<<"ID: "<<getdeviceID()<<"   Room: "<<getroomID()<<endl;
            cout<<"Name: "<<getdeviceName()<<endl;
            cout<<"Status: "<<(getStatus() ? "ON" : "OFF")<<endl;
            cout<<"Rating: "<<getRating()<<" W"<<endl;
            cout<<"Temperature: "<<temperature<<"C"<<endl;
            cout<<"Current draw: "<<powerCalc()<<" W"<<endl;
            cout<<"-----------------------------"<<endl; }
        string getType() override { return "HEATER"; }
        string getSettingName()  override { return "temperatureCelsius"; }
        double getSettingValue()  override { return temperature; }
        void setSetting(double value) override {
             temperature = checkTemperature(value); 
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