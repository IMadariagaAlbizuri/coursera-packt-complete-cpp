#include "Fleet.h"
#include "Robot.h"
#include <iostream>

int main() {
    Fleet fleet;

    fleet.addRobot(1, "Scout");
    fleet.addRobot(2, "Explorer");
    fleet.addRobot(3, "Guardian");

    fleet.findRobot(1)->setState(RobotState::Navigating);
    fleet.findRobot(2)->setState(RobotState::Charging);
    fleet.findRobot(3)->setState(RobotState::Error);

    fleet.findRobot(1)->addDistance(2.5_m);
    fleet.findRobot(1)->addDistance(0.8_m);
    fleet.findRobot(1)->addDistance(4.2_m);

    fleet.findRobot(2)->addDistances({3.0, 2.0, 1.5});

    // Robot 3 has no measurements.

    fleet.printReports();
    fleet.printSafetyReport();

    std::cout << "Maximum robots: " << MaxRobots() << std::endl;

    std::cout << fleet.addRobot(1, "Duplicate") << std::endl; // 0

    fleet.findRobot(1)->addDistance(-2.0);
    fleet.findRobot(1)->addDistance(0.0);

    std::cout << fleet.findRobot(1)->getMinimumDistance() << std::endl;
    // Expected: 0.8

    std::string message = "Autonomous Robot";
    auto pos = message.find("Robot");

    if (pos != std::string::npos) {
        message.insert(pos, "Mobile ");
    }

    std::cout << message << std::endl;
    // Expected: Autonomous Mobile Robot

    fleet.removeRobot(2);

    std::cout << (fleet.findRobot(2) == nullptr) << std::endl; // 1

    SensorData data;

    data.lidar = 42;
    std::cout << data.lidar << std::endl;

    data.camera = 3.14f;
    std::cout << data.camera << std::endl;

    data.imu = 'A';
    std::cout << data.imu << std::endl;

    return 0;
}