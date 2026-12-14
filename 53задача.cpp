#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>

using namespace std;

struct Waypoint {
    int id;
    double x;
    double y;
    double z;
    double speed;
    string desc;
};

class WaypointManager {
private:
    vector<Waypoint> waypoints;
    size_t currentIndex;
    string filename;

public:
    WaypointManager(const string& file = "waypoints.txt")
        : currentIndex(0), filename(file) {
    }

    void addWaypoint(int id, double x, double y, double z, double speed, const string& desc) {
        waypoints.push_back({ id, x, y, z, speed, desc });
    }

    bool saveRoute() {
        ofstream outFile(filename);
        if (!outFile.is_open()) {
            return false;
        }

        for (const auto& wp : waypoints) {
            outFile << wp.id << ","<< wp.x << "," << wp.y << "," << wp.z <<"," << wp.speed << "," << wp.desc << endl;
        }

        outFile.close();
        return true;
    }

    bool loadRoute() {
        ifstream inFile(filename);
        if (!inFile.is_open()) {
            return false;
        }

        waypoints.clear();
        currentIndex = 0;
        string line;

        while (getline(inFile, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string token;
            Waypoint wp;

            if (!getline(ss, token, ',')) continue;
            wp.id = stoi(token);

            if (!getline(ss, token, ',')) continue;
            wp.x = stod(token);

            if (!getline(ss, token, ',')) continue;
            wp.y = stod(token);

            if (!getline(ss, token, ',')) continue;
            wp.z = stod(token);

            if (!getline(ss, token, ',')) continue;
            wp.speed = stod(token);

            if (!getline(ss, wp.desc)) wp.desc = "";

            waypoints.push_back(wp);
        }

        inFile.close();
        return !waypoints.empty();
    }

    double calculateTotalDistance() {
        double totalDist = 0.0;
        for (size_t i = 1; i < waypoints.size(); ++i) {
            double dx = waypoints[i].x - waypoints[i - 1].x;
            double dy = waypoints[i].y - waypoints[i - 1].y;
            double dz = waypoints[i].z - waypoints[i - 1].z;
            totalDist += sqrt(dx * dx + dy * dy + dz * dz);
        }
        return totalDist;
    }

    Waypoint getNextWaypoint() {
        if (currentIndex + 1 < waypoints.size()) {
            return waypoints[currentIndex + 1];
        }
        if (!waypoints.empty()) {
            return waypoints.back();
        }
        return { 0, 0.0, 0.0, 0.0, 0.0, "" };
    }

    bool checkWaypointReached(double x, double y, double z) {
        if (currentIndex >= waypoints.size()) {
            return false;
        }

        double dx = waypoints[currentIndex].x - x;
        double dy = waypoints[currentIndex].y - y;
        double dz = waypoints[currentIndex].z - z;
        double dist = sqrt(dx * dx + dy * dy + dz * dz);

        if (dist <= 5.0) {
            currentIndex++;
            return true;
        }
        return false;
    }

    void printRouteInfo() {
        cout << "Route loaded: " << waypoints.size() << " waypoints" << endl;
        cout << fixed << setprecision(1);
        cout << "Total distance: " << calculateTotalDistance() << " meters" << endl;
        if (!waypoints.empty() && currentIndex < waypoints.size()) {
            const auto& curr = waypoints[currentIndex];
            cout << "Current waypoint: " << curr.desc << " (" << curr.x << ", " << curr.y << ", " << curr.z << ')' << endl;
        }
        if (currentIndex + 1 < waypoints.size()) {
            Waypoint next = getNextWaypoint();
            cout << endl << "Next waypoint: " << next.desc << " (" << next.x << ", " << next.y << ", " << next.z << ')' << endl;
        }
    }
};

int main() {
    WaypointManager manager("waypoints.txt");

    manager.addWaypoint(1, 0.0, 0.0


        , 100.0, 25.0, "Start");
    manager.addWaypoint(2, 100.0, 50.0, 150.0, 30.0, "CheckpointA");
    manager.addWaypoint(3, 200.0, 100.0, 200.0, 35.0, "CheckpointB");
    manager.saveRoute();

    if (manager.loadRoute()) {
        manager.printRouteInfo();
    }

    return 0;
}