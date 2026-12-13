# Hospital Emergency Routing and Patient Priority System

A C++ console application that decides which hospital an emergency patient should go to.

- Priority queue ranks patients by urgency
- Dijkstra's algorithm finds the shortest feasible route on a weighted road graph
- Hash table stores hospital data (ICU beds, specialists)
- Binary search tree stores and searches patient records

The full C++ source code is in the appendix of the project synopsis PDF in this repository.

Compile: `g++ -std=c++17 Hospital_Emergency_Routing_System.cpp -o hospital_system`
