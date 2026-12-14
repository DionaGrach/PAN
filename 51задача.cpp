#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Target {
    int id;
    string name;
    double x, y, z;
    double priority;
    double distance;
};

class TargetManager {
private:
    string filename;
    vector<Target> targets;

public:
    TargetManager(const string& file = "targets.txt") : filename(file) {}

    void addTarget(int id, const string& name, double x, double y, double z,
        double priority, double distance) {
        targets.push_back({ id, name, x, y, z, priority, distance });
    }

    bool removeTarget(int target_id) {
        for (auto it = targets.begin(); it != targets.end(); ++it) {
            if (it->id == target_id) {
                targets.erase(it);
                return true;
            }
        }
        return false;
    }

    void saveTargetsToFile() {
        ofstream file(filename);
        if (!file.is_open()) return;
        for (const auto& t : targets) {
            file << t.id << "," << t.name << "," << t.x << "," << t.y << "," << t.z << "," << t.priority << "," << t.distance << endl;
        }
    }

    void loadTargetsFromFile() {
        ifstream file(filename);
        if (!file.is_open()) return;
        targets.clear();
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string token;
            Target t;
            getline(ss, token, ','); t.id = stoi(token);
            getline(ss, t.name, ',');
            getline(ss, token, ','); t.x = stod(token);
            getline(ss, token, ','); t.y = stod(token);
            getline(ss, token, ','); t.z = stod(token);
            getline(ss, token, ','); t.priority = stod(token);
            getline(ss, token, ','); t.distance = stod(token);
            targets.push_back(t);
        }
    }

    vector<Target> getHighPriorityTargets(double min_priority) {
        vector<Target> result;
        for (const auto& t : targets) {
            if (t.priority >= min_priority) {
                result.push_back(t);
            }
        }
        return result;
    }

    void sortByDistance() {
        sort(targets.begin(), targets.end(), [](const Target& a, const Target& b) {
            return a.distance < b.distance;
            });
    }

    void printTargets() {
        cout << "Targets in system:" << endl;
        for (const auto& t : targets) {
            cout << "ID: " << t.id << ", " << t.name
                << ", Position: ("<<fixed << setprecision(1) << t.x << ", " << t.y << ", " << t.z
                << "), Priority: " << t.priority << ", Distance: " << t.distance << endl;
        }
    }
};

int main() {
    TargetManager manager("targets.txt");

    manager.addTarget(1, "Name1", 100.5, 200.3, 50.0, 0.8, 1500.0);
    manager.addTarget(2, "Name2", 150.2, 180.7, 300.0, 0.9, 2000.0);
    manager.addTarget(3, "Name3", 50.0, 50.0, 10.0, 0.1, 500.0);
    manager.saveTargetsToFile();

    manager.loadTargetsFromFile();
    manager.addTarget(4, "Name4", 200.0, 100.0, 20.0, 0.7, 1800.0);
    manager.printTargets();

    return 0;
}