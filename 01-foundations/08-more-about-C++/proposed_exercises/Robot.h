#pragma once 

#include <string>
#include <vector>
#include <initializer_list>


//Enumerators for the Robot internal state and the sensors used
enum class RobotState{Idle, Navigating, Charging, Error};
enum class SensorType{Lidar, Camera, IMU};

class Robot{
    //Private defined attributes 
    std::string m_name;
    int m_id;
    RobotState m_state;
    std::vector<double> m_distances;
public:

    Robot(int id, const std::string& name);

    int getId() const;
    std::string getName() const;
    void addDistance(double distance);
    void addDistances(std::initializer_list<double> distances);
    void setState(RobotState state);
    double getMinimumDistance() const;
    void printReport() const;
};

double operator"" _m(long double value);