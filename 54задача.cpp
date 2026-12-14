#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

class TelemetryFilter {
private:
    vector < vector < string>> data;
    vector<string> header;
    size_t initialRecords = 0;

public:
    bool loadFromCSV(const string& filename) {
        ifstream inFile(filename);
        if (!inFile.is_open()) {
            return false;
        }

        data.clear();
        header.clear();
        string line;
        bool isFirstLine = true;

        while (getline(inFile, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string cell;
            vector<string> row;

            while (getline(ss, cell, ',')) {
                row.push_back(cell);
            }

            if (isFirstLine) {
                header = row;
                isFirstLine = false;
            }
            else {
                data.push_back(row);
            }
        }

        initialRecords = data.size();
        inFile.close();
        return !data.empty();
    }

    void filterData() {
        auto isValidAltitude = [](double alt) { return alt >= 0 && alt <= 20000; };
        auto isValidSpeed = [](double speed) { return speed >= 0 && speed <= 500; };

        vector < vector < string >> filtered;
        for (const auto& row : data) {
            if (row.size() < 5) continue;

            try {
                double alt = stod(row[1]);
                double speed = stod(row[2]);
                double heading = stod(row[3]);
                double fuel = stod(row[4]);

                if (isValidAltitude(alt) && isValidSpeed(speed) && heading >= 0 && heading <= 360 && fuel >= 0) {
                    filtered.push_back(row);
                }
            }
            catch (...) {
                continue;
            }
        }

        data = filtered;
    }

    bool saveToCSV(const string& filename) {
        ofstream outFile(filename);
        if (!outFile.is_open()) {
            return false;
        }

        if (!header.empty()) {
            for (size_t i = 0; i < header.size(); ++i) {
                outFile << header[i] <<(i + 1 < header.size() ? "," : "");
            }
            outFile << endl;
        }

        for (const auto& row : data) {
            for (size_t i = 0; i < row.size(); ++i) {
                outFile << row[i] << (i + 1 < row.size() ? "," : "");
            }
            outFile << endl;
        }

        outFile.close();
        return true;
    }

    void printFilteredStats() {
        cout << "Initial records: " << initialRecords << endl;
        cout << "Valid records remaining: " << data.size() << endl;
        cout << "Removed invalid records: " << (initialRecords - data.size()) << endl;
    }
};

int main() {
    ofstream sample("telemetry.csv");
    sample << "time,altitude,speed,heading,fuel" << endl;
    sample << "0,1000,250,45,80" << endl;
    sample << "1,1050,255,46,79"<< endl;
    sample << "2,-50,260,47,78" << endl;
    sample << "3,1100,1000,48,77" << endl;
    sample << "4,1150,265,49,76" << endl;
    sample.close();

    TelemetryFilter filter;
    if (filter.loadFromCSV("telemetry.csv")) {
        filter.filterData();
        filter.saveToCSV("filtered_telemetry.csv");
        filter.printFilteredStats();
    }

    return 0;
}