#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

struct TelemetryData {
    double time;
    double altitude;
    double speed;
    double heading;
    double fuel;
};

class TelemetryLogger {
private:
    string currentFilename;
    int fileIndex;
    int currentCount;
    int maxRecordsPerFile;

    string generateFilename(int index) {
        stringstream ss;
        ss << "telemetry_" << setw(3) << setfill('0') << index << ".bin";
        return ss.str();
    }

public:
    TelemetryLogger() : fileIndex(1), currentCount(0), maxRecordsPerFile(100) {
        currentFilename = generateFilename(fileIndex);
    }

    bool logData(double time, double altitude, double speed, double heading, double fuel) {
        rotateFileIfNeeded();
        ofstream file(currentFilename, ios::binary | ios::app);
        if (!file.is_open()) {
            return false;
        }
        TelemetryData data = { time, altitude, speed, heading, fuel };
        file.write(reinterpret_cast<const char*>(&data), sizeof(TelemetryData));
        file.close();
        currentCount++;
        return true;
    }

    void rotateFileIfNeeded() {
        if (currentCount >= maxRecordsPerFile) {
            fileIndex++;
            currentFilename = generateFilename(fileIndex);
            currentCount = 0;
        }
    }

    vector<TelemetryData> readLogFile(const string& filename) {
        vector<TelemetryData> result;
        ifstream file(filename, ios::binary);
        if (!file.is_open()) {
            return result;
        }
        TelemetryData data;
        while (file.read(reinterpret_cast<char*>(&data), sizeof(TelemetryData))) {
            result.push_back(data);
        }
        file.close();
        return result;
    }

    void printLogSummary() {
        vector<TelemetryData> data = readLogFile(currentFilename);
        cout << "Log Summary for " << currentFilename << endl;
        cout << "Total records: " << data.size() << endl;
        if (data.empty()) {
            return;
        }

        double totalAlt = 0.0;
        double totalSpeed = 0.0;
        double totalFuel = 0.0;

        for (const auto& d : data) {
            cout << "Time: " << fixed << setprecision(1) << d.time << ", Altitude: " << d.altitude<< ", Speed: " << d.speed << ", Heading: " << d.heading << ", Fuel: " << d.fuel << endl;
            totalAlt += d.altitude;
            totalSpeed += d.speed;
            totalFuel += d.fuel;
        }

        cout << "Average Altitude: " << totalAlt / data.size() << endl;
        cout << "Average Speed: " << totalSpeed / data.size() << endl;
        cout << "Average Fuel: " << totalFuel / data.size() << endl;
    }
};

int main() {
    TelemetryLogger logger;

    logger.logData(0.0, 100.0, 25.0, 45.0, 80.0);
    logger.logData(1.0, 105.0, 27.0, 46.0, 79.5);
    logger.logData(2.0, 110.0, 29.0, 47.0, 79.0);

    logger.printLogSummary();

    return 0;
}