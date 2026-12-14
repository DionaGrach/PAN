#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <numeric>
#include <iomanip>

using namespace std;

class FuelAnalyzer {
private:
    vector<double> time_data;
    vector<double> fuel_data;
    vector<double> rpm_data;
    vector<size_t> anomaly_indices;

public:
    bool loadData(const string& filename) {
        ifstream inFile(filename);
        if (!inFile.is_open()) {
            return false;
        }

        time_data.clear();
        fuel_data.clear();
        rpm_data.clear();
        anomaly_indices.clear();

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
                    time_data.push_back(stod(row[0]));
                    fuel_data.push_back(stod(row[1]));
                    rpm_data.push_back(stod(row[2]));
                }
                catch (...) {
                    continue;
                }
            }
        }

        inFile.close();
        return !fuel_data.empty();
    }

    double calculateAverageConsumption() {
        if (fuel_data.empty()) {
            return 0.0;
        }
        double sum = accumulate(fuel_data.begin(), fuel_data.end(), 0.0);
        return sum / fuel_data.size();
    }

    void detectAnomalies() {
        anomaly_indices.clear();
        double avg = calculateAverageConsumption();
        double threshold = 1.5;

        auto isAnomaly = [avg, threshold](double consumption) {
            return consumption > avg * threshold;
            };

        for (size_t i = 0; i < fuel_data.size(); ++i) {
            if (isAnomaly(fuel_data[i])) {
                anomaly_indices.push_back(i);
            }
        }
    }

    void generateReport(const string& filename) {
        ofstream outFile(filename);
        if (!outFile.is_open()) {
            return;
        }

        outFile << fixed << setprecision(2);
        outFile << "Fuel Consumption Analysis Report" << endl;
        outFile << "Total records: " << fuel_data.size() << endl;
        outFile << "Average consumption: " << calculateAverageConsumption() << endl;
        outFile << "Anomalies detected: " << anomaly_indices.size() << endl;

        for (size_t idx : anomaly_indices) {
            outFile << "Time: " << time_data[idx] << ", Fuel consumption: " << fuel_data[idx] << ", Engine RPM: " << rpm_data[idx] << endl;
        }
        outFile.close();
    }
};

int main() {
    ofstream sample("fuel_data.csv");
    sample << "time,fuel_consumption,engine_rpm" << endl;
    sample << "0,120,8000" << endl;
    sample <<  "1,125,8100" << endl;
    sample << "2,130,8200" << endl;
    sample << "3,200,8300" << endl;
    sample << "4,128,8250" << endl;
    sample << "5,126,8150" << endl;
    sample.close();

    FuelAnalyzer analyzer;
    if (analyzer.loadData("fuel_data.csv")) {
        analyzer.detectAnomalies();
        analyzer.generateReport("fuel_report.txt");
        cout << "Report generated successfully." << endl;
    }

    return 0;
}