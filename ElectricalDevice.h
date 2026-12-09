#pragma once
#include<ostream>
#include<string>
#include"Types.h"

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