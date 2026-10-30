#include "Robot.h"

#include <iostream>
#include <sstream>
#include <limits>

Robot::Robot(int id, const std::string& name)
    : m_id(id), m_name(name), m_state(RobotState::Idle){}

int Robot::getId() const{
    return m_id;
}

std::string Robot::getName() const{
    return m_name;
}

void Robot::addDistance(double distance){
    if (distance <= 0.0){
        std::cout << "Only positive distance are allowed"<< std::endl;;
        std::cout << "Distance " << distance << " ignored" << std::endl;
    }
    else {
    m_distances.push_back(distance);
    std::cout << "New distance " << distance << " added" << std::endl;
    }
}

void Robot::addDistances(std::initializer_list<double> distances){
    for (auto x: distances){
        addDistance(x);
    }
}

void Robot::setState(RobotState state){
    std::cout << "Internal state changed"<< std::endl;
    m_state = state;
}

double Robot::getMinimumDistance() const{
    double min = std::numeric_limits<double>::max();
    if(m_distances.empty()){
        return -1.0;
    }
    else {
        for (auto x: m_distances){
            if (x < min){
                min = x;
            }
        }
        return min;
    }

}

void Robot::printReport() const{
    std::stringstream ss;
    ss << "Robot #" << m_id << " | ";
    ss << "Name: " << m_name << " | ";
    ss << "State: ";
    if (m_state == RobotState::Idle){
        ss << "Idle | ";
    }
    else if (m_state == RobotState::Navigating){
        ss << "Navigating | ";
    }
    else if (m_state == RobotState::Charging){
        ss << "Charging | ";
    }
    else if (m_state == RobotState::Error){
        ss  << "Error | ";
    }
    ss << "Measurements: " << m_distances.size();

    std::cout << ss.str() << std::endl;
}

double operator"" _m(long double value) {
    return static_cast<double>(value);
}