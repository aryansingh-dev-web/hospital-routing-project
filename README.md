# Hospital Emergency Routing and Patient Priority System

A C++ console application that decides which hospital an emergency patient should go to.

- Priority queue ranks patients by urgency
- Dijkstra's algorithm finds the shortest feasible route on a weighted road graph
- Hash table stores hospital data (ICU beds, specialists)
- Binary search tree stores and searches patient records

Source code: Hospital_Emergency_Routing_System.cpp


Compile: `g++ -std=c++17 Hospital_Emergency_Routing_System.cpp -o hospital_system`
Run: `./hospital_system` (on Windows: `hospital_system.exe`)

## Sample output

```
========== EMERGENCY ROUTING RESULT ==========
Patient ID          : 101
Patient Name        : Ravi Kumar
Priority Score      : 105
Recommended Hospital: Metro Hospital (ID 2)
Optimal Route       : Home -> Junction -> Metro Hospital
Estimated Travel    : 9 minutes
Treatment Estimate  : 25 minutes
ICU                 : Available
Ventilator          : Available
Specialist          : Available
==============================================
```

## Complexity

Dijkstra's algorithm with a priority queue runs in O((V + E) log V).
