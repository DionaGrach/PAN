#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

class Aircraft {
private:
    double mass = 0.0;
    double wing_area = 0.0;
    double Cx = 0.0;
    double Cy = 0.0;
    double max_thrust = 0.0;
    double specific_consumption = 0.0;

public:
    bool loadFromFile(const string& filename) {
        ifstream inFile(filename);
        if (!inFile.is_open()) {
            return false;
        }

        string line;
        while (getline(inFile, line)) {
            if (line.empty()) continue;

            size_t pos = line.find('=');
            if (pos == string::npos) continue;

            string key = line.substr(0, pos);
            string valStr = line.substr(pos + 1);

            try {
                double val = stod(valStr);
                if (key == "mass") mass = val;
                else if (key == "wing_area") wing_area = val;
                else if (key == "Cx") Cx = val;
                else if (key == "Cy") Cy = val;
                else if (key == "max_thrust") max_thrust = val;
                else if (key == "specific_consumption") specific_consumption = val;
            }
            catch (...) {
                continue;
            }
        }

        inFile.close();
        return true;
    }

    void printInfo() const {
        cout << "Aircraft parameters:" <<endl;
        cout << "Mass: " << mass << endl;
        cout << "Wing area: " << wing_area << endl;
        cout << "Cx: " << Cx << endl;
        cout << "Cy: " << Cy << endl;
        cout << "Max thrust: " << max_thrust << endl;
        cout << "Specific consumption: " << specific_consumption << endl;
    }
};

struct AtmospherePoint {
    double altitude;
    double density;
    double pressure;
};

class Environment {
private:
    vector<AtmospherePoint> table;

public:
    bool loadAtmosphereTable(const string& filename) {
        ifstream inFile(filename);
        if (!inFile.is_open()) {
            return false;
        }

        table.clear();
        string line;
        bool isFirstLine = true;

        while (getline(inFile, line)) {
            if (line.empty()) continue;
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }

            stringstream ss(line);
            string token;
            vector<string> row;

            while (getline(ss, token, ',')) {
                row.push_back(token);
            }

            if (row.size() >= 3) {
                try {
                    AtmospherePoint pt;
                    pt.altitude = stod(row[0]);
                    pt.density = stod(row[1]);
                    pt.pressure = stod(row[2]);
                    table.push_back(pt);
                }
                catch (...) {
                    continue;
                }
            }
        }

        inFile.close();
        return !table.empty();
    }

    double getDensity(double altitude) const {
        if (table.empty()) return 0.0;
        if (altitude <= table.front().altitude) return table.front().density;
        if (altitude >= table.back().altitude) return table.back().density;

        for (size_t i = 0; i + 1 < table.size(); ++i) {
            if (altitude >= table[i].altitude && altitude <= table[i + 1].altitude) {
                double h1 = table[i].altitude;
                double h2 = table[i + 1].altitude;
                double d1 = table[i].density;
                double d2 = table[i + 1].density;
                return d1 + (d2 - d1) * (altitude - h1) / (h2 - h1);
            }
        }

        return table.back().density;
    }

    double getPressure(double altitude) const {
        if (table.empty()) return 0.0;
        if (altitude <= table.front().altitude) return table.front().pressure;
        if (altitude >= table.back().altitude) return table.back().pressure;

        for (size_t i = 0; i + 1 < table.size(); ++i) {
            if (altitude >= table[i].altitude && altitude <= table[i + 1].altitude) {
                double h1 = table[i].altitude;
                double h2 = table[i + 1].altitude;
                double p1 = table[i].pressure;
                double p2 = table[i + 1].pressure;
                return p1 + (p2 - p1) * (altitude - h1) / (h2 - h1);
            }
        }

        return table.back().pressure;
    }
};

int main() {
    ofstream aircraftFile("aircraft_params.txt");
    aircraftFile << "mass=18400" << endl;
    aircraftFile << "wing_area=62" << endl;
    aircraftFile << "Cx=0.02" << endl;
    aircraftFile << "Cy=3.45" << endl;
    aircraftFile << "max_thrust=14500" << endl;
    aircraftFile << "specific_consumption=0.75" << endl;
    aircraftFile.close();

    ofstream atmFile("atmosphere.csv");
    atmFile << "altitude,density,pressure" << endl;
    atmFile << "0,1.225,101325" << endl;
    atmFile << "1000,1.112,89880" << endl;
    atmFile << "2000,1.007,79500" << endl;
    atmFile.close();

    Aircraft aircraft;
    if (aircraft.loadFromFile("aircraft_params.txt")) {
        aircraft.printInfo();
    }

    Environment env;
    if (env.loadAtmosphereTable("atmosphere.csv")) {
        double testAlt = 1500.0;
        cout << fixed << setprecision(4);
        cout << "\nAt altitude " << testAlt << " m:" << endl;
        cout << "Density: " << env.getDensity(testAlt) << endl;
        cout << "Pressure: " << env.getPressure(testAlt) << endl;
    }

    return 0;
}