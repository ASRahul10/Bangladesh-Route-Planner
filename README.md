# Bangladesh Route Planner

**Bangladesh Route Planner** is a console-based C++ application designed to optimize inter-district travel across all **64 districts** and **8 divisions** of Bangladesh. It models three transport modes (**Bus**, **Car**, and **Train**) as separate weighted undirected graphs using **Adjacency Lists**.

## Key Features
- **Shortest & Cheapest Route Finder:** Uses **Dijkstra’s Algorithm** (Min-Heap `priority_queue`) to find minimum distance (km) and minimum cost (BDT) paths.
- **Alternative Route Discovery:** Uses **Depth-First Search (DFS)** with backtracking and pruning limits (`25` routes / `200,000` operations) to list feasible routes safely.
- **Budget Travel Finder:** Uses single-source Dijkstra to list and sort all destinations reachable within a user's budget.
- **Realistic Bus & Train Schedules:** Includes **20 Bangladeshi bus operators** and **24 intercity trains** with division filtering, 12-hour departure/arrival times, and class-based ticket pricing.
- **Smart City Search:** Supports lookup by either numeric **City ID** or case-insensitive **City Name**.
- **Role-Based Access & Persistence:** Separate **User** (`user` / `1234`) and **Admin** (`admin` / `1234`) panels with full CRUD operations saved to `routes_data.txt`.

## Technologies & Concepts Used
- **Language:** C++ (STL: `vector`, `priority_queue`, `fstream`, `sstream`, `algorithm`)
- **Data Structures:** Adjacency List Graph, Structs (`Edge`, `ScheduleInfo`, `BudgetOption`), Min-Heap
- **Algorithms:** Dijkstra’s Algorithm, Depth-First Search (DFS) with Backtracking, Linear Search, Sorting

## How to Run
```bash
g++ main.cpp -o route_planner
./route_planner
