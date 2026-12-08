#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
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

// ---------------------------------------------------------------------------
// The four derived device classes, with your design kept (members, formulas,
// priorities, optimizer rules). Paste below ElectricalDevice in classes.h and
// delete your current AirConditioner, Light, Fan and Heater.
//
// What was fixed, and why it matters:
//  1. Priorities and limits are now "static const int". They exist before any
//     object is built, so they can safely be passed to the base constructor and
//     used by the check functions inside the constructor's initializer list.
//     (As non-static members they were read before being initialized.)
//  2. The check functions are static, for the same reason.
//  3. Every overriding function is const where the base is const, and is
//     marked "override", so a mismatch is a compile error and not a silent bug.
//  4. AC setting name is "targetTemperatureC", exactly as in devices.txt.
//  5. AirConditioner has a second constructor with only the fields the file
//     provides (function overloading).
//  6. Fan speed must be a whole number (2.5 is rejected, not truncated).
// ---------------------------------------------------------------------------

class AirConditioner : public ElectricalDevice {
    private:
        double Temperature, co2Index;
        string mode;
        double sleepTime;

        static const int acPriority = 2;         // larger number = lower priority
        static const int minTemp = 16;
        static const int maxTemp = 30;
        static const int tempFloor = 18;         // optimizer never leaves AC below this

        static double checkTemperature (double t) {
            if (t < minTemp || t > maxTemp)
                throw invalid_argument("AC: temperature must be between 16 and 30");
            return t;
        }

        static string checkMode (const string& m) {
            if (m != "cool" && m != "fan" && m != "auto")
                throw invalid_argument("AC: mode must be cool, fan or auto");
            return m;
        }

    public:
        AirConditioner (int id, int rID, const string& name, double watts, bool isOn,
                        double temp, const string& m, double co2)
            : ElectricalDevice(id, rID, acPriority, name, watts, isOn),
              Temperature(checkTemperature(temp)), co2Index(co2),
              mode(checkMode(m)), sleepTime(0.0) {
            if (co2 < 0.0)
                throw invalid_argument("AC: CO2 index cannot be negative");
        }

        // Overload for loading from devices.txt, which has no mode or CO2 column.
        // 0.45 kg/kWh is the factor implied by the sample results file.
        AirConditioner (int id, int rID, const string& name, double watts, bool isOn,
                        double temp)
            : AirConditioner(id, rID, name, watts, isOn, temp, "cool", 0.45) {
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

        double calculateCarbonEmission (double hours) {
            return powerConsumtion(hours) * co2Index;
        }

        // Pure virtuals
        double powerCalc () const override {
            if (!getStatus())
                return 0.0;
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
            return "targetTemperatureC";         // must match devices.txt exactly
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

class Heater : public ElectricalDevice {
    private:
        double temperature;
        double timer;

        static const int heaterPriority = 2;
        static const int minTemp = 15;
        static const int maxTemp = 35;
        static const int tempCap = 30;           // optimizer never leaves heater above this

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
        // No sample record for heaters; same name as the AC for consistency.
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

// ---------------------------------------------------------------------------
// Room and Building
// Paste these below the device classes in classes.h (replace your old Room and
// Building). They rely on the Power and tempRange structs and on <stdexcept>.
//
// OWNERSHIP RULES
//   - A Room owns its devices and deletes them in its destructor.
//   - A Building owns its rooms and deletes them in its destructor.
//   - addDevice / addRoom TAKE OWNERSHIP only if they succeed. If they throw,
//     the caller still owns the pointer and must delete it.
//   - Both classes are non-copyable (a copy would share the arrays and delete
//     them twice).
// ---------------------------------------------------------------------------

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
        // All validation happens BEFORE the array is allocated, so a failed
        // constructor can never leak memory (its destructor would not run).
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

            device = new ElectricalDevice*[capacity];     // level 1: the array
            for (int i = 0; i < capacity; i++)
                device[i] = nullptr;
        }

        Room (const Room&) = delete;
        Room& operator=(const Room&) = delete;

        // ---- Device management ----

        // Takes ownership ONLY if it returns normally.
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

        // Deletes the device and closes the gap in the array.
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

        // nullptr if not found
        ElectricalDevice* findDevice (int id) const {
            for (int i = 0; i < numDevices; i++)
                if (device[i]->getdeviceID() == id)
                    return device[i];
            return nullptr;
        }

        // For walking through the devices (DataLogger, GUI)
        ElectricalDevice* getDevice (int index) const {
            if (index < 0 || index >= numDevices)
                throw out_of_range("Room: device index out of range");
            return device[index];
        }

        // ---- Getters ----
        int getRoomID () const { return roomID; }
        string getRoomName () const { return roomName; }
        int getNumDevices () const { return numDevices; }
        int getCapacity () const { return capacity; }
        double getCurrentTemperature () const { return currentTemperature; }
        tempRange getRange () const { return range; }

        // ---- Temperature ----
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

        // ---- Power / energy / cost ----

        // Current draw of all devices in watts.
        double calculateRoomPower () {
            double total = 0.0;
            for (int i = 0; i < numDevices; i++)
                total += device[i]->powerCalc();
            roomPower.power = total;
            return total;
        }
        // Energy in kWh over the given number of hours.
        double calculateRoomEnergy (double hours) {
            if (hours < 0)
                throw invalid_argument("Room: hours cannot be negative");
            double total = 0.0;
            for (int i = 0; i < numDevices; i++)
                total += device[i]->powerConsumtion(hours);
            roomPower.consumtion = total;
            return total;
        }
        // Cost in PKR over the given number of hours.
        double calculateRoomCost (double hours) {
            return ElectricalDevice::getTarrif() * calculateRoomEnergy(hours);
        }

        // ---- Optimization: each device applies its own rule (polymorphism) ----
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

        // Two-level destruction: every device first, then the array itself.
        ~Room () {
            for (int i = 0; i < numDevices; i++)
                delete device[i];
            delete[] device;
        }
};

class Building {
    private:
        int buildingID, numRooms, comfortRooms, capacity;
        string buildingName;
        Room **room;                          // dynamic array of Room POINTERS
        Power buildingPower;

    public:
        // The electricity rate is shared by every device, so the building sets
        // the static tariff once, here.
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

        // ---- Room management ----

        // Takes ownership ONLY if it returns normally.
        void addRoom (Room *r) {
            if (r == nullptr)
                throw invalid_argument("Building: null room");
            if (findRoom(r->getRoomID()) != nullptr)
                throw invalid_argument("Building: duplicate room ID");
            if (numRooms >= capacity)
                throw out_of_range("Building: room array is full");
            room[numRooms++] = r;
        }

        // Deletes the room (and all its devices) and closes the gap.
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

        // nullptr if not found
        Room* findRoom (int id) const {
            for (int i = 0; i < numRooms; i++)
                if (room[i]->getRoomID() == id)
                    return room[i];
            return nullptr;
        }

        // Searches every room. Useful for checking duplicate device IDs.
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

        // ---- Getters ----
        int getBuildingID () const { return buildingID; }
        string getBuildingName () const { return buildingName; }
        int getNumRooms () const { return numRooms; }
        int getCapacity () const { return capacity; }
        double getRate () const { return ElectricalDevice::getTarrif(); }
        int getComfortRooms () const { return comfortRooms; }

        // ---- Totals ----

        // Current draw of the whole building in watts.
        double calculateTotalPowerConsumtion () {
            double total = 0.0;
            for (int i = 0; i < numRooms; i++)
                total += room[i]->calculateRoomPower();
            buildingPower.power = total;
            return total;
        }
        // Energy in kWh over the given number of hours.
        double calculateTotalEnergy (double hours) {
            double total = 0.0;
            for (int i = 0; i < numRooms; i++)
                total += room[i]->calculateRoomEnergy(hours);
            buildingPower.consumtion = total;
            return total;
        }
        // Cost in PKR over the given number of hours.
        double calculateTotalCost (double hours) {
            return ElectricalDevice::getTarrif() * calculateTotalEnergy(hours);
        }

        // Number of rooms whose temperature is inside their comfort range.
        int countComfortableRooms () {
            int count = 0;
            for (int i = 0; i < numRooms; i++)
                if (room[i]->isComfortable())
                    count++;
            comfortRooms = count;
            return count;
        }

        // ---- Optimization: building -> rooms -> devices ----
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

// ---------------------------------------------------------------------------
// DataLogger: reads and writes building.txt, devices.txt, simulation_results.txt
// Needs only the headers classes.h already has, plus <iomanip>.
//
// Rules:
//  - A bad line is skipped and reported; loading carries on.
//  - A file that cannot be opened, or has no valid BUILDING line, throws.
//  - loadBuilding() and inputBuilding() return a Building: the CALLER deletes it.
//  - Comment lines must start with # in the first column.
// ---------------------------------------------------------------------------
class DataLogger {
    private:
        string buildingFile, devicesFile, resultsFile;
        int loaded, skipped;

        // ---- reading helpers ----

        // Reads one line and removes a trailing '\r' (Windows line endings).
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

        // Splits on commas. Returns the field count, or -1 if there are too many.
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
        // Text to number. Accepts only an optional sign, digits and one '.'.
        // Public so main can reuse them for menu input.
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

        // Names are saved in comma-separated files, so no spaces or commas.
        static void checkName (const string& name) {
            if (name.empty() || name.find(' ') != string::npos || name.find(',') != string::npos)
                throw invalid_argument("name cannot be empty or contain spaces or commas");
        }

        // ---- devices ----

        // The setting name devices.txt must use for each type.
        static string settingNameFor (const string& type) {
            if (type == "AC" || type == "HEATER") return "targetTemperatureC";
            if (type == "LIGHT") return "brightnessPercent";
            if (type == "FAN") return "speedLevel";
            throw invalid_argument("unknown device type '" + type + "'");
        }

        // The ONLY place a type name becomes a class. Caller owns the result.
        static ElectricalDevice* makeDevice (const string& type, int id, int roomId,
                                             const string& name, double watts,
                                             bool isOn, double value) {
            if (type == "AC")     return new AirConditioner(id, roomId, name, watts, isOn, value);
            if (type == "LIGHT")  return new Light(id, roomId, name, watts, isOn, value);
            if (type == "FAN")    return new Fan(id, roomId, name, watts, isOn, value);
            if (type == "HEATER") return new Heater(id, roomId, name, watts, isOn, value);
            throw invalid_argument("unknown device type '" + type + "'");
        }

        void skip (const string& file, int lineNo, const string& reason) {
            cerr << "[" << file << " line " << lineNo << "] skipped: " << reason << endl;
            skipped++;
        }

        // ---- keyboard input ----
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

        // ------------------------------------------------------------------
        // Loading
        // ------------------------------------------------------------------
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
                        Room* room = new Room(toInt(f[1]), f[2], toNumber(f[3]),
                                              toNumber(f[4]), toNumber(f[5]), toInt(f[6]));
                        try {
                            building->addRoom(room);
                        } catch (...) {
                            delete room;                 // the building did not take it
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

                    ElectricalDevice* device = makeDevice(f[0], id, roomId, f[3],
                                                          toNumber(f[4]), toBool(f[5]),
                                                          toNumber(f[7]));
                    try {
                        room->addDevice(device);
                    } catch (...) {
                        delete device;                   // the room did not take it
                        throw;
                    }
                    loaded++;
                } catch (const exception& e) {
                    skip(devicesFile, lineNo, e.what());
                }
            }
        }

        // Compares what was loaded with the counts the files declared.
        // Returns the number of mismatches.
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

        // ------------------------------------------------------------------
        // Saving (rewrites the whole file from the objects)
        // ------------------------------------------------------------------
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

        // ------------------------------------------------------------------
        // Results file
        // ------------------------------------------------------------------
        void startResultsFile () {
            ofstream out(resultsFile.c_str());
            if (!out)
                throw runtime_error("Cannot write " + resultsFile);
            out << "# scenario,timestamp,roomId,deviceId,energyKWh,electricityCostPKR,co2Kg,"
                << "roomTemperatureC,withinComfort\n";
            if (out.fail())
                throw runtime_error("Write failed: " + resultsFile);
        }

        // Appends one row for every device that is ON.
        void logResults (Building& b, const string& scenario, const string& timestamp, double hours) {
            if (scenario != "BASELINE" && scenario != "OPTIMIZED")
                throw invalid_argument("scenario must be BASELINE or OPTIMIZED");
            if (hours <= 0)
                throw invalid_argument("hours must be positive");

            ofstream out(resultsFile.c_str(), ios::app);
            if (!out)
                throw runtime_error("Cannot write " + resultsFile);

            double tariff = ElectricalDevice::getTarrif();
            double co2PerKWh = 0.45;                     // kg of CO2 per kWh
            out << fixed;
            for (int i = 0; i < b.getNumRooms(); i++) {
                Room* room = b.getRoom(i);
                for (int j = 0; j < room->getNumDevices(); j++) {
                    ElectricalDevice* d = room->getDevice(j);
                    if (!d->getStatus())
                        continue;
                    double energy = d->powerConsumtion(hours);
                    out << scenario << "," << timestamp << "," << room->getRoomID() << ","
                        << d->getdeviceID() << "," << setprecision(3) << energy << ","
                        << setprecision(2) << energy * tariff << ","
                        << setprecision(3) << energy * co2PerKWh << ","
                        << setprecision(1) << room->getCurrentTemperature() << ","
                        << (room->isComfortable() ? 1 : 0) << "\n";
                }
            }
            if (out.fail())
                throw runtime_error("Write failed: " + resultsFile);
        }

        // ------------------------------------------------------------------
        // Entering data from the keyboard. A bad answer shows the reason and
        // asks for the whole record again.
        // ------------------------------------------------------------------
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
                    string settingName = settingNameFor(type);    // rejects unknown types
                    int id = toInt(ask("Device ID"));
                    if (b.findDevice(id) != nullptr)
                        throw invalid_argument("duplicate device ID");
                    string name = ask("Device name (no spaces)");
                    checkName(name);
                    double watts = toNumber(ask("Power rating (watts)"));
                    bool isOn = toBool(ask("Is it on? (1 = yes, 0 = no)"));
                    double value = toNumber(ask("Setting (" + settingName + ")"));

                    ElectricalDevice* device = makeDevice(type, id, room->getRoomID(),
                                                          name, watts, isOn, value);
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
