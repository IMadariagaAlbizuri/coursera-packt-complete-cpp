#include "Fleet.h"
#include <iostream>
#include <sstream>

bool Fleet::addRobot(int id, const std::string &name){
    if (m_fleetList.size() >= MaxRobots()){
        std::cout << "Fleet has reached maximum capacity" << std::endl;
        return false;
    }
    for (const auto &x: m_fleetList){
        if (x.getId() == id){
            std::cout << "Robot id already in Fleet" << std::endl;
            return false;
        }
    }
    m_fleetList.push_back(Robot(id, name));
    return true;
}

Robot* Fleet::findRobot(int id){
    for (auto &robot: m_fleetList){
        if(robot.getId() == id){
            return &robot;
        }
    }
    return nullptr;
}

void Fleet::removeRobot(int id){
    bool found = false;
    for (auto it = m_fleetList.begin(); it != m_fleetList.end(); ){
        if (it->getId() == id){
            it = m_fleetList.erase(it);
            std::cout << "Robot with id " << id << " removed from fleet!" << std::endl;
            found = true;
        }
        else{
            ++it;
        }
    }
    if (found == false){
        std::cout << "Robot with id " << id << " not founded in Fleet" << std::endl;
    }
};

void Fleet::printReports() const{
    for (const auto &robot : m_fleetList){
        robot.printReport();
    }
};

void Fleet::printSafetyReport() const{
    std::stringstream ss;
    ss <<  "========== FLEET SAFETY REPORT ==========\n\n";
    for (const auto &robot: m_fleetList){
        ss << "Robot #" << robot.getId() << " (" << robot.getName() << "): ";
        double d_min = robot.getMinimumDistance();
        if (d_min == -1.0){
            ss << "INSUFFICIENT DATA\n";
        }
        else if (d_min < SAFE_DISTANCE){
            ss << "DANGER!\n";
            ss << "Minimum distance: " << d_min << "m\n";
        }
        else{
            ss << "SAFE\n";
            ss << "Minimum distance: " << d_min << "m\n";
        }
        ss << "\n";
    }
    ss << "=========================================\n";
    std::cout << ss.str() << std::endl;
};