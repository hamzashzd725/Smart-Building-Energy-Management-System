#pragma once
#include<iostream>
#include<string>
#include<stdexcept>
#include"Types.h"
#include"Room.h"
class Building {
    private:
        int buildingID, numRooms, comfortRooms, capacity;
        string buildingName;
        Room **room;
        Power buildingPower;

    public:
        Building (int id, const string& name, double ratePerKWh, int maxRooms)
            : buildingID(id), numRooms(0), comfortRooms(0), capacity(maxRooms),
              buildingName(name), room(nullptr) {

            if (id <= 0)
                throw invalid_argument("Building ID must be positive");
            if (name.empty())
                throw invalid_argument("Building name cannot be empty");
            if (name.find(' ') != string::npos)
                throw invalid_argument("Building name cannot contain spaces");
            if (ratePerKWh <= 0)
                throw invalid_argument("Electricity rate must be positive");
            if (maxRooms <= 0)
                throw invalid_argument("Building must have room for at least one room");

            ElectricalDevice::setTarrif(ratePerKWh);
            buildingPower.power = 0.0;
            buildingPower.consumtion = 0.0;
            buildingPower.rating = 0.0;

            room = new Room*[capacity];
            for (int i = 0; i < capacity; i++)
                room[i] = nullptr;
        }

        Building (const Building&) = delete;
        Building& operator=(const Building&) = delete;

        void addRoom (Room *r) {
            if (r == nullptr)
                throw invalid_argument("Building: null room");
            if (findRoom(r->getRoomID()) != nullptr)
                throw invalid_argument("Building: duplicate room ID");
            if (numRooms >= capacity)
                throw out_of_range("Building: room array is full");
            room[numRooms++] = r;
        }


    void removeRoom (int id) {
            for (int i = 0; i < numRooms; i++) {
                if (room[i]->getRoomID() == id) {
                    delete room[i];
                    for (int j = i; j < numRooms - 1; j++)
                        room[j] = room[j + 1];
                    room[--numRooms] = nullptr;
                    return;
                }
            }
            throw invalid_argument("Building: no room with that ID");
        }

        Room* findRoom (int id) const {
            for (int i = 0; i < numRooms; i++)
                if (room[i]->getRoomID() == id)
                    return room[i];
            return nullptr;
        }


        ElectricalDevice* findDevice (int id) const {
            for (int i = 0; i < numRooms; i++) {
                ElectricalDevice *d = room[i]->findDevice(id);
                if (d != nullptr)
                    return d;
            }
            return nullptr;
        }

        Room* getRoom (int index) const {
            if (index < 0 || index >= numRooms)
                throw out_of_range("Building: room index out of range");
            return room[index];
        }


        int getBuildingID () const { return buildingID; }
        string getBuildingName () const { return buildingName; }
        int getNumRooms () const { return numRooms; }
        int getCapacity () const { return capacity; }
        double getRate () const { return ElectricalDevice::getTarrif(); }
        int getComfortRooms () const { return comfortRooms; }

        double calculateTotalPowerConsumtion () {
            double total = 0.0;
            for (int i = 0; i < numRooms; i++)
                total += room[i]->calculateRoomPower();
            buildingPower.power = total;
            return total;
        }

        double calculateTotalEnergy (double hours) {
            double total = 0.0;
            for (int i = 0; i < numRooms; i++)
                total += room[i]->calculateRoomEnergy(hours);
            buildingPower.consumtion = total;
            return total;
        }

        double calculateTotalCost (double hours) {
            return ElectricalDevice::getTarrif() * calculateTotalEnergy(hours);
        }


        int countComfortableRooms () {
            int count = 0;
            for (int i = 0; i < numRooms; i++)
                if (room[i]->isComfortable())
                    count++;
            comfortRooms = count;
            return count;
        }


        void optimize () {
            for (int i = 0; i < numRooms; i++)
                room[i]->optimize();
        }

        void display () const {
            cout<<"################ BUILDING "<<buildingID<<" ################\n";
            cout<<"Name: "<<buildingName<<"   Rate: "<<ElectricalDevice::getTarrif()<<" PKR/kWh\n";
            cout<<"Rooms: "<<numRooms<<" / "<<capacity<<"\n";
            for (int i = 0; i < numRooms; i++)
                room[i]->display();
        }

        ~Building () {
            for (int i = 0; i < numRooms; i++)
                delete room[i];
            delete[] room;
        }
};