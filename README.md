# SmartFlow – Smart Traffic Congestion Detection & Adaptive Route Optimization

A Data Structures and Algorithms mini-project. The route calculation is implemented in **C** using a weighted graph and Dijkstra's shortest-path algorithm. A lightweight Flask server connects the C engine to a responsive browser dashboard.

## Features
- Eight sample Bengaluru locations: Silk Board, BTM Layout, Madiwala, HSR Layout, Koramangala, Electronic City, Bommanahalli and JP Nagar.
- Twenty-one directed road links with editable simulated congestion levels.
- Route selection based on distance plus congestion penalty.
- C-based Dijkstra engine; route updates use the latest traffic levels.
- Browser dashboard with a schematic road network, traffic controls and route results.

## Requirements
- Windows 10/11
- Python 3.10 or newer
- GCC compiler (MinGW-w64) added to Windows PATH

## Run on Windows
1. Extract the ZIP folder.
2. Install Python 3.10+ and GCC/MinGW-w64 if they are not already installed.
3. Open the extracted folder and double-click `run.bat`.
4. Wait for Flask to start, then open **http://127.0.0.1:5000** in your browser.
5. Select start and destination, then click **Find optimal route**.
6. Change a road's traffic level in Traffic Condition Controls and calculate again to see the adaptive route.

The first run installs Flask dependencies and compiles `c_engine/traffic_engine.c` into an executable automatically.

## Data Structures / Algorithms demonstrated
- **Graph:** Bengaluru junctions are vertices and roads are weighted directed edges.
- **Adjacency list:** C arrays and offset indices represent the graph.
- **Structures:** `Node` and `Edge` store location and road information.
- **Arrays:** Distances, predecessors, visited vertices and traffic weights.
- **Dijkstra's algorithm:** Finds the minimum weighted-cost path.

## Cost model
`edge cost = road distance × (1 + 0.65 × congestion level)`

Congestion levels: Low = 0, Moderate = 1, High = 2, Severe = 3. The system minimizes combined distance/congestion cost, not necessarily physical distance alone.

## Important project note
This is a **simulation prototype**, not a live traffic service. Traffic values are manually adjustable and the map is a schematic representation. The sample road network and distances are illustrative and should be validated before any real-world use.

## Folder structure
```
SmartTraffic_C_Project/
├── c_engine/
│   └── traffic_engine.c
├── backend/
│   └── app.py
├── frontend/
│   ├── index.html
│   ├── style.css
│   └── app.js
├── requirements.txt
├── run.bat
└── README.md
```

## Deploy online (Render)
This project includes a Dockerfile for deployment on Render. Push the contents of this project folder to a GitHub repository, then create a new **Web Service** on Render and connect that repository. Select **Docker** as the runtime/environment and deploy. Render will build the C route engine inside the container and run Flask with Gunicorn.
