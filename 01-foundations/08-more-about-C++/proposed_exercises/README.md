# Exercise: Autonomous Robot Fleet Manager

![Autonomous mobile robot fleet](robot-fleet.jpg)

Create two classes, `Robot` and `Fleet`, that model a fleet of autonomous mobile robots. Each robot has a name, an ID, a state, and a list of distance measurements from nearby obstacles. Your task is to manage the fleet, generate status reports, and detect potential safety hazards while practicing the latest C++ concepts you have studied.

## Requirements

1. **`RobotState`**: define an `enum class` with the states `Idle`, `Navigating`, `Charging`, and `Error`.

2. **`SensorType`**: define an `enum class` with the sensor types `Lidar`, `Camera`, and `IMU`.

3. **`Robot`**: has an ID (`m_id`), a name (`m_name`), a state (`m_state`), and a list of obstacle distances (`m_distances`) stored in a `std::vector<double>`.

4. **`Robot` constructor**: receives the robot's ID and name. The initial state must be `RobotState::Idle`, and the distance list must be empty.

5. **`Robot::addDistance(double distance)`**: adds a distance measurement to `m_distances` using `push_back()`. Only positive distances are valid. Measurements equal to zero or below must be ignored.

6. **`Robot::setState(RobotState state)`**: updates the robot's current state.

7. **`Robot::getMinimumDistance() const`**: returns the smallest recorded distance. If no measurements are available, returns `-1.0`.

8. **`Robot::printReport() const`**: generates a status report using `std::stringstream`. The report must include the robot's ID, name, state, and number of recorded measurements, using the following format: `Robot #1 | Name: Scout | State: Navigating | Measurements: 3`. Use `std::string` to manipulate the generated text and demonstrate at least one of the following operations somewhere in the program: `find()`, `insert()`, or `erase()`.

9. **User-defined literal `_m`**: implement a global user-defined literal that represents distances in meters. For example, `2.5_m` must produce a `double` with the value `2.5`. Use this literal when adding distance measurements.

10. **`constexpr`**: implement a function named `MaxRobots()` that returns the maximum fleet capacity of `5`. The function must be `constexpr`. Also, define a `constexpr` variable representing the minimum safe distance of `1.0` meters.

11. **`std::initializer_list`**: implement `Robot::addDistances(std::initializer_list<double> distances)`, which adds several measurements at once. It must reuse `addDistance()` to validate each measurement.

12. **`Fleet`**: stores the robots in a `std::vector<Robot>` and manages their registration. Implement the following methods:
    - `addRobot(int id, const std::string& name)`: adds a robot and returns `bool`. It must return `false` if the ID already exists or the fleet has reached `MaxRobots()`.
    - `findRobot(int id)`: returns a non-owning pointer to the robot with the specified ID, or `nullptr` if it does not exist.
    - `removeRobot(int id)`: removes the robot with the specified ID from the fleet.
    - `printReports() const`: prints the status report of every robot.
    - `printSafetyReport() const`: prints the safety status of every robot.

13. **`union SensorData`**: define a union that can store an `int`, a `float`, or a `char`. Test it by assigning and reading each member separately. Only read the member that was most recently written. This union does not need to be integrated into the `Robot` class.

14. **Safety report**: a robot is considered to be in danger if its minimum recorded distance is strictly less than the minimum safe distance of `1.0` meters. If no measurements are available, the report must indicate that there is insufficient data. Otherwise, report whether the robot is safe or in danger and display its minimum distance.

15. **Edge cases**: adding a robot with a duplicate ID or exceeding the fleet capacity must fail. Invalid distance measurements must not be stored. Searching for a nonexistent robot must return `nullptr`, and removing a nonexistent robot must not crash the program. A robot without measurements must not be incorrectly classified as safe or in danger.

16. **Pointer usage**: explain in a comment why `findRobot()` returns a non-owning pointer. Be careful when using pointers returned by `findRobot()`, because removing a robot or reallocating the fleet's vector can invalidate pointers to its elements.

## `main` to test it

```cpp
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

    data.i = 42;
    std::cout << data.i << std::endl;

    data.f = 3.14f;
    std::cout << data.f << std::endl;

    data.c = 'A';
    std::cout << data.c << std::endl;

    return 0;
}
```