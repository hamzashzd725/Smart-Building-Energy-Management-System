#pragma once
#include<iostream>
#include<string>
#include<stdexcept>
#include"Types.h"
#include"ElectricalDevice.h"
class Room {
    private:
        int roomID, numDevices, capacity;
        string roomName;
        ElectricalDevice **device;            // dynamic array of base POINTERS
        double currentTemperature;
        tempRange range;                      // comfort range
        Power roomPower;

        static const int MIN_TEMP = -50;      // sanity limits for temperatures
        static const int MAX_TEMP = 60;

        static void checkTemperature (double temp) {
            if (temp < MIN_TEMP || temp > MAX_TEMP)
                throw out_of_range("Room: temperature must be between -50 and 60 C");
        }
        static void checkRange (double lower, double upper) {
            checkTemperature(lower);
            checkTemperature(upper);
            if (lower >= upper)
                throw invalid_argument("Room: minimum comfort must be below maximum comfort");
        }

    public:
        Room (int id, const string& name, double currentTemp,
              double minComfort, double maxComfort, int maxDevices)
            : roomID(id), numDevices(0), capacity(maxDevices), roomName(name),
              device(nullptr), currentTemperature(currentTemp) {

            if (id <= 0)
                throw invalid_argument("Room ID must be positive");
            if (name.empty())
                throw invalid_argument("Room name cannot be empty");
            if (name.find(' ') != string::npos)
                throw invalid_argument("Room name cannot contain spaces");
            if (maxDevices < 0)
                throw invalid_argument("Room device count cannot be negative");
            checkTemperature(currentTemp);
            checkRange(minComfort, maxComfort);

            range.lower = minComfort;
            range.upper = maxComfort;
            roomPower.power = 0.0;
            roomPower.consumtion = 0.0;
            roomPower.rating = 0.0;

            device = new ElectricalDevice*[capacity];
            for (int i = 0; i < capacity; i++)
                device[i] = nullptr;
        }

        Room (const Room&) = delete;
        Room& operator=(const Room&) = delete;

        void addDevice (ElectricalDevice *d) {
            if (d == nullptr)
                throw invalid_argument("Room: null device");
            if (d->getroomID() != roomID)
                throw invalid_argument("Room: device belongs to a different room");
            if (findDevice(d->getdeviceID()) != nullptr)
                throw invalid_argument("Room: duplicate device ID");
            if (numDevices >= capacity)
                throw out_of_range("Room: device array is full");
            device[numDevices++] = d;
        }

        void removeDevice (int id) {
            for (int i = 0; i < numDevices; i++) {
                if (device[i]->getdeviceID() == id) {
                    delete device[i];
                    for (int j = i; j < numDevices - 1; j++)
                        device[j] = device[j + 1];
                    device[--numDevices] = nullptr;
                    return;
                }
            }
            throw invalid_argument("Room: no device with that ID");
        }

        ElectricalDevice* findDevice (int id) const {
            for (int i = 0; i < numDevices; i++)
                if (device[i]->getdeviceID() == id)
                    return device[i];
            return nullptr;
        }


        ElectricalDevice* getDevice (int index) const {
            if (index < 0 || index >= numDevices)
                throw out_of_range("Room: device index out of range");
            return device[index];
        }

        int getRoomID () const { return roomID; }
        string getRoomName () const { return roomName; }
        int getNumDevices () const { return numDevices; }
        int getCapacity () const { return capacity; }
        double getCurrentTemperature () const { return currentTemperature; }
        tempRange getRange () const { return range; }


        void setRangeTemp (double lower, double upper) {
            checkRange(lower, upper);
            range.lower = lower;
            range.upper = upper;
        }
        void setRoomTemp (double temp) {
            checkTemperature(temp);
            currentTemperature = temp;
        }
        bool isComfortable () const {
            return currentTemperature >= range.lower &&
                   currentTemperature <= range.upper;
        }

        double calculateRoomPower () {
            double total = 0.0;
            for (int i = 0; i < numDevices; i++)
                total += device[i]->powerCalc();
            roomPower.power = total;
            return total;
        }

        double calculateRoomEnergy (double hours) {
            if (hours < 0)
                throw invalid_argument("Room: hours cannot be negative");
            double total = 0.0;
            for (int i = 0; i < numDevices; i++)
                total += device[i]->powerConsumtion(hours);
            roomPower.consumtion = total;
            return total;
        }

        double calculateRoomCost (double hours) {
            return ElectricalDevice::getTarrif() * calculateRoomEnergy(hours);
        }


        void optimize () {
            for (int i = 0; i < numDevices; i++)
                device[i]->updateDeviceBehaviour();
        }

        void display () const {
            cout<<"=============== ROOM "<<roomID<<" ===============\n";
            cout<<"Name: "<<roomName<<"\n";
            cout<<"Temperature: "<<currentTemperature<<" C   (comfort "
                <<range.lower<<" - "<<range.upper<<" C, "
                <<(isComfortable() ? "within range" : "OUT OF RANGE")<<")\n";
            cout<<"Devices: "<<numDevices<<" / "<<capacity<<"\n";
            for (int i = 0; i < numDevices; i++)
                device[i]->display();
            cout<<"=======================================\n";
        }


        ~Room () {
            for (int i = 0; i < numDevices; i++)
                delete device[i];
            delete[] device;
        }
};