#pragma once
#include<iostream>
#include<string>
#include<stdexcept>
#include<fstream>
#include<iomanip>
#include"AirConditioner.h"
#include"Fan.h"
#include"Heater.h"
#include"Heater.h"
#include"Building.h"
#include"Light.h"
using namespace std;
class DataLogger {
    private:
        string buildingFile, devicesFile, resultsFile;
        int loaded, skipped;

        static bool readLine (ifstream& in, string& line) {
            if (!getline(in, line))
                return false;
            if (!line.empty() && line[line.size() - 1] == '\r')
                line.erase(line.size() - 1);
            return true;
        }

        static bool isSkippable (const string& line) {
            return line.empty() || line[0] == '#';
        }

        static int split (const string& line, string f[], int maxFields) {
            int n = 0;
            string current = "";
            for (string::size_type i = 0; i <= line.size(); i++) {
                if (i == line.size() || line[i] == ',') {
                    if (n >= maxFields)
                        return -1;
                    f[n++] = current;
                    current = "";
                } else {
                    current += line[i];
                }
            }
            return n;
        }

    public:
        static double toNumber (const string& s) {
            string::size_type i = 0;
            bool negative = false;
            if (!s.empty() && (s[0] == '-' || s[0] == '+')) {
                negative = (s[0] == '-');
                i = 1;
            }
            double value = 0.0, scale = 1.0;
            bool seenDot = false;
            int digits = 0;
            for (; i < s.size(); i++) {
                if (s[i] >= '0' && s[i] <= '9') {
                    value = value * 10.0 + (s[i] - '0');
                    if (seenDot) scale *= 10.0;
                    digits++;
                } else if (s[i] == '.' && !seenDot) {
                    seenDot = true;
                } else {
                    throw invalid_argument("not a number: '" + s + "'");
                }
            }
            if (digits == 0)
                throw invalid_argument("not a number: '" + s + "'");
            value = value / scale;
            return negative ? -value : value;
        }

        static int toInt (const string& s) {
            double v = toNumber(s);
            if (v > 2000000000.0 || v < -2000000000.0 || v != static_cast<int>(v))
                throw invalid_argument("not a whole number: '" + s + "'");
            return static_cast<int>(v);
        }

    private:
        static bool toBool (const string& s) {
            if (s == "0") return false;
            if (s == "1") return true;
            throw invalid_argument("must be 0 or 1, got '" + s + "'");
        }

        static void checkName (const string& name) {
            if (name.empty() || name.find(' ') != string::npos || name.find(',') != string::npos)
                throw invalid_argument("name cannot be empty or contain spaces or commas");
        }

        static string settingNameFor (const string& type) {
            if (type == "AC" || type == "HEATER") return "targetTemperatureC";
            if (type == "LIGHT") return "brightnessPercent";
            if (type == "FAN") return "speedLevel";
            throw invalid_argument("unknown device type '" + type + "'");
        }

        static ElectricalDevice* makeDevice (const string& type, int id, int roomId,
                                             const string& name, double watts,
                                             bool isOn, double value) {
            if (type == "AC")
                return new AirConditioner(id, roomId, name, watts, isOn, value);
            if (type == "LIGHT")
                return new Light(id, roomId, name, watts, isOn, value);
            if (type == "FAN")
                return new Fan(id, roomId, name, watts, isOn, value);
            if (type == "HEATER")
                return new Heater(id, roomId, name, watts, isOn, value);
            throw invalid_argument("unknown device type '" + type + "'");
        }

        void skip (const string& file, int lineNo, const string& reason) {
            cerr << "[" << file << " line " << lineNo << "] skipped: " << reason << endl;
            skipped++;
        }

        static string ask (const string& label) {
            cout << label << ": ";
            string s;
            if (!getline(cin, s))
                throw runtime_error("Input ended");
            return s;
        }

    public:
        DataLogger (const string& bFile = "building.txt",
                    const string& dFile = "devices.txt",
                    const string& rFile = "simulation_results.txt")
            : buildingFile(bFile), devicesFile(dFile), resultsFile(rFile),
              loaded(0), skipped(0) {
        }

        void printSummary (const string& what) const {
            cout << what << ": " << loaded << " loaded, " << skipped << " skipped" << endl;
        }

        Building* loadBuilding () {
            ifstream in(buildingFile.c_str());
            if (!in)
                throw runtime_error("Cannot open " + buildingFile);
            loaded = 0;
            skipped = 0;

            Building* building = nullptr;
            string line, f[10];
            int lineNo = 0;

            while (readLine(in, line)) {
                lineNo++;
                if (isSkippable(line))
                    continue;
                try {
                    int n = split(line, f, 10);
                    if (f[0] == "BUILDING") {
                        if (n != 5)
                            throw invalid_argument("BUILDING needs 5 fields");
                        if (building != nullptr)
                            throw invalid_argument("second BUILDING record");
                        building = new Building(toInt(f[1]), f[2], toNumber(f[3]), toInt(f[4]));
                    }
                    else if (f[0] == "ROOM") {
                        if (building == nullptr)
                            throw invalid_argument("ROOM before BUILDING");
                        if (n != 7)
                            throw invalid_argument("ROOM needs 7 fields");
                        Room* room = new Room(toInt(f[1]), f[2], toNumber(f[3]),toNumber(f[4]), toNumber(f[5]), toInt(f[6]));
                        try {
                            building->addRoom(room);
                        } catch (...) {
                            delete room;
                            throw;
                        }
                    }
                    else {
                        throw invalid_argument("unknown record type '" + f[0] + "'");
                    }
                    loaded++;
                } catch (const exception& e) {
                    skip(buildingFile, lineNo, e.what());
                }
            }
            if (building == nullptr)
                throw runtime_error("No valid BUILDING record in " + buildingFile);
            return building;
        }

        void loadDevices (Building& building) {
            ifstream in(devicesFile.c_str());
            if (!in)
                throw runtime_error("Cannot open " + devicesFile);
            loaded = 0;
            skipped = 0;

            string line, f[10];
            int lineNo = 0;

            while (readLine(in, line)) {
                lineNo++;
                if (isSkippable(line))
                    continue;
                try {
                    if (split(line, f, 10) != 8)
                        throw invalid_argument("expected 8 fields");
                    int id = toInt(f[1]);
                    int roomId = toInt(f[2]);

                    Room* room = building.findRoom(roomId);
                    if (room == nullptr)
                        throw invalid_argument("room does not exist");
                    if (building.findDevice(id) != nullptr)
                        throw invalid_argument("duplicate device ID");
                    if (f[6] != settingNameFor(f[0]))
                        throw invalid_argument("setting name '" + f[6] + "' does not fit " + f[0]);

                    ElectricalDevice* device = makeDevice(f[0], id, roomId, f[3],toNumber(f[4]), toBool(f[5]),toNumber(f[7]));
                    try {
                        room->addDevice(device);
                    } catch (...) {
                        delete device;
                        throw;
                    }
                    loaded++;
                } catch (const exception& e) {
                    skip(devicesFile, lineNo, e.what());
                }
            }
        }

        int verifyConsistency (const Building& building) {
            int problems = 0;
            if (building.getNumRooms() != building.getCapacity()) {
                cerr << "warning: building declared " << building.getCapacity()
                     << " rooms but has " << building.getNumRooms() << endl;
                problems++;
            }
            for (int i = 0; i < building.getNumRooms(); i++) {
                Room* r = building.getRoom(i);
                if (r->getNumDevices() != r->getCapacity()) {
                    cerr << "warning: room " << r->getRoomID() << " declared " << r->getCapacity()
                         << " devices but has " << r->getNumDevices() << endl;
                    problems++;
                }
            }
            if (problems == 0)
                cout << "Consistency check passed" << endl;
            return problems;
        }

        void saveBuilding (const Building& b) {
            ofstream out(buildingFile.c_str());
            if (!out)
                throw runtime_error("Cannot write " + buildingFile);

            out << "# BUILDING,buildingId,buildingName,electricityRatePerKWh,roomCount\n";
            out << "BUILDING," << b.getBuildingID() << "," << b.getBuildingName() << ","
                << fixed << setprecision(2) << b.getRate() << "," << b.getNumRooms() << "\n\n";
            out << "# ROOM,roomId,roomName,currentTemperatureC,minComfortC,maxComfortC,deviceCount\n";
            for (int i = 0; i < b.getNumRooms(); i++) {
                Room* r = b.getRoom(i);
                out << "ROOM," << r->getRoomID() << "," << r->getRoomName() << ","
                    << fixed << setprecision(1) << r->getCurrentTemperature() << ","
                    << r->getRange().lower << "," << r->getRange().upper << ","
                    << r->getNumDevices() << "\n";
            }
            if (out.fail())
                throw runtime_error("Write failed: " + buildingFile);
        }

        void saveDevices (const Building& b) {
            ofstream out(devicesFile.c_str());
            if (!out)
                throw runtime_error("Cannot write " + devicesFile);

            out << setprecision(10);
            out << "# deviceType,deviceId,roomId,name,powerWatts,isOn,settingName,settingValue\n";
            for (int i = 0; i < b.getNumRooms(); i++) {
                Room* r = b.getRoom(i);
                for (int j = 0; j < r->getNumDevices(); j++) {
                    ElectricalDevice* d = r->getDevice(j);
                    out << d->getType() << "," << d->getdeviceID() << "," << d->getroomID() << ","
                        << d->getdeviceName() << "," << d->getRating() << ","
                        << (d->getStatus() ? 1 : 0) << "," << d->getSettingName() << ","
                        << d->getSettingValue() << "\n";
                }
            }
            if (out.fail())
                throw runtime_error("Write failed: " + devicesFile);
        }

        void startResultsFile () {
            ofstream out(resultsFile.c_str());
            if (!out)
                throw runtime_error("Cannot write " + resultsFile);
            out << "# scenario,timestamp,roomId,deviceId,energyKWh,electricityCostPKR,co2Kg,"
                << "roomTemperatureC,withinComfort\n";
            if (out.fail())
                throw runtime_error("Write failed: " + resultsFile);
        }

        void logResults (Building& b, const string& scenario, const string& timestamp, double hours) {
            if (scenario != "BASELINE" && scenario != "OPTIMIZED")
                throw invalid_argument("scenario must be BASELINE or OPTIMIZED");
            if (hours <= 0)
                throw invalid_argument("hours must be positive");

            ofstream out(resultsFile.c_str(), ios::app);
            if (!out)
                throw runtime_error("Cannot write " + resultsFile);

            double tariff = ElectricalDevice::getTarrif();
            double co2PerKWh = 0.45;
            out << fixed;
            for (int i = 0; i < b.getNumRooms(); i++) {
                Room* room = b.getRoom(i);
                for (int j = 0; j < room->getNumDevices(); j++) {
                    ElectricalDevice* d = room->getDevice(j);
                    if (!d->getStatus())
                        continue;
                    double energy = d->powerConsumtion(hours);
                    out << scenario << "," << timestamp << "," << room->getRoomID() << ","<< d->getdeviceID() << "," << setprecision(3) << energy << ","<< setprecision(2) << energy * tariff << ","<< setprecision(3) << energy * co2PerKWh << ","<< setprecision(1) << room->getCurrentTemperature() << ","<< (room->isComfortable() ? 1 : 0) << "\n";
                }
            }
            if (out.fail())
                throw runtime_error("Write failed: " + resultsFile);
        }

        Building* inputBuilding () {
            while (true) {
                try {
                    int id = toInt(ask("Building ID"));
                    string name = ask("Building name (no spaces)");
                    checkName(name);
                    double rate = toNumber(ask("Electricity rate (PKR per kWh)"));
                    int rooms = toInt(ask("Number of rooms"));
                    return new Building(id, name, rate, rooms);
                } catch (const logic_error& e) {
                    cout << "Invalid: " << e.what() << " - try again" << endl;
                }
            }
        }

        void addRoomFromUser (Building& b) {
            while (true) {
                try {
                    int id = toInt(ask("Room ID"));
                    string name = ask("Room name (no spaces)");
                    checkName(name);
                    double temp = toNumber(ask("Current temperature (C)"));
                    double lo = toNumber(ask("Minimum comfort temperature (C)"));
                    double hi = toNumber(ask("Maximum comfort temperature (C)"));
                    int devices = toInt(ask("Number of devices in this room"));
                    Room* room = new Room(id, name, temp, lo, hi, devices);
                    try {
                        b.addRoom(room);
                    } catch (...) {
                        delete room;
                        throw;
                    }
                    return;
                } catch (const logic_error& e) {
                    cout << "Invalid: " << e.what() << " - try again" << endl;
                }
            }
        }

        void addDeviceFromUser (Building& b) {
            while (true) {
                try {
                    Room* room = b.findRoom(toInt(ask("Room ID")));
                    if (room == nullptr)
                        throw invalid_argument("room does not exist");
                    string type = ask("Device type (AC, LIGHT, FAN, HEATER)");
                    string settingName = settingNameFor(type);
                    int id = toInt(ask("Device ID"));
                    if (b.findDevice(id) != nullptr)
                        throw invalid_argument("duplicate device ID");
                    string name = ask("Device name (no spaces)");
                    checkName(name);
                    double watts = toNumber(ask("Power rating (watts)"));
                    bool isOn = toBool(ask("Is it on? (1 = yes, 0 = no)"));
                    double value = toNumber(ask("Setting (" + settingName + ")"));

                    ElectricalDevice* device = makeDevice(type, id, room->getRoomID(),name, watts, isOn, value);
                    try {
                        room->addDevice(device);
                    } catch (...) {
                        delete device;
                        throw;
                    }
                    return;
                } catch (const logic_error& e) {
                    cout << "Invalid: " << e.what() << " - try again" << endl;
                }
            }
        }
};