#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>

using namespace std;

struct Point {
    double x, y, z;
    double speed;
    double time;
};

class TrajectoryLogger {
private:
    string filename;
    vector<Point> points;

public:
    TrajectoryLogger(const string& filename) : filename(filename) {}

    void addPoint(double x, double y, double z, double speed, double time) {
        points.push_back({ x, y, z, speed, time });
    }

    bool saveToCSV() {
        ofstream file(filename);
        if (!file.is_open()) {
            cerr << "Error " << filename << endl;
            return false;
        }

        file << "time,x,y,z,speed\n";

        for (const auto& p : points) {
            file << p.time << "," << p.x << "," << p.y << "," << p.z << "," << p.speed << "\n";
        }

        file.close();
        return true;
    }

    bool loadFromCSV() {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Error: " << filename << endl;
            return false;
        }

        points.clear();
        string line;

        getline(file, line);

        while (getline(file, line)) {
            stringstream ss(line);
            string token;
            Point p;

            getline(ss, token, ','); p.time = stod(token);
            getline(ss, token, ','); p.x = stod(token);
            getline(ss, token, ','); p.y = stod(token);
            getline(ss, token, ','); p.z = stod(token);
            getline(ss, token, ','); p.speed = stod(token);

            points.push_back(p);
        }

        file.close();
        return true;
    }

    double calculateTotalDistance() {
        if (points.size() < 2) return 0.0;

        double totalDistance = 0.0;
        for (size_t i = 1; i < points.size(); ++i) {
            double dx = points[i].x - points[i - 1].x;
            double dy = points[i].y - points[i - 1].y;
            double dz = points[i].z - points[i - 1].z;

            totalDistance += sqrt(dx * dx + dy * dy + dz * dz);
        }
        return totalDistance;
    }

    double findMaxSpeed() {
        if (points.empty()) return 0.0;

        double maxSpeed = points[0].speed;
        for (const auto& p : points) {
            if (p.speed > maxSpeed) {
                maxSpeed = p.speed;
            }
        }
        return maxSpeed;
    }

    void printStatistics() {
        cout << "--- Statistics ---" << endl;
        cout << "Amount of points: " << points.size() << endl;
        cout << "Total distance: " << fixed << setprecision(2) << calculateTotalDistance() << endl;
        cout << "Max speed: " << findMaxSpeed() << endl;
        cout << "-----------------------------" << endl;
    }
};

int main() {
    TrajectoryLogger logger("trajectory.csv");

    logger.addPoint(10.5, 20.3, 100.0, 25.0, 0.0);
    logger.addPoint(15.2, 25.1, 105.0, 27.5, 1.5);
    logger.addPoint(20.8, 30.7, 110.0, 30.0, 3.0);

    if (logger.saveToCSV()) {
        cout << "Data was saved in trajectory.csv" << endl;
    }

    TrajectoryLogger testLogger("trajectory.csv");
    if (testLogger.loadFromCSV()) {
        cout << "Data was succesfully loaded from trajectory.csv" << endl;
        testLogger.printStatistics();
    }

    return 0;
}