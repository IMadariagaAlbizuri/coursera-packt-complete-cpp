#pragma once

#include <vector>
#include <string>
#include "Robot.h"

constexpr int MaxRobots(){
    return 5;
}

constexpr double SAFE_DISTANCE = 1.0;

union SensorData{
    int lidar;
    float camera;
    char imu;

}; 

class Fleet{
    std::vector<Robot> m_fleetList;
public:

    bool addRobot(int id, const std::string &name);
    Robot* findRobot(int id);
    void removeRobot(int id);
    void printReports() const;
    void printSafetyReport() const;
};