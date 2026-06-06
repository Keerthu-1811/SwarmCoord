# SwarmCoord: Energy-Aware Swarm Coordination Simulation Suite

An experimental framework in C (with Python orchestration) for simulating and comparing multi-agent (robot) swarm coordination and task allocation paradigms. The suite evaluates static, optimization-based, spatial, and learning-based algorithms under battery constraints and dynamic workloads.

---

## 🔷 Project Overview

In a multi-agent system, assigning tasks efficiently while preventing individual agent failure due to battery drain is a complex challenge. **SwarmCoord** simulates a fleet of robotic agents responding to sequential task arrivals. The system evaluates different bidding and refinement strategies to optimize two main goals:
1. **Work Done**: Maximizing the number of tasks successfully completed.
2. **Energy Efficiency**: Minimizing total battery drain across the fleet.

---

## 🔷 Directory Structure

```directory
SwarmCoord/
├── .vscode/               # VS Code project tasks and C/C++ configurations
├── Documentation/         # Original research papers and draft notes
│   ├── Content.txt        # Initial project write-up & algorithm notes
│   └── ...
├── compare_results.py     # Automated compilation & multi-algorithm runner
├── newmain.c              # Baseline (Auction-based) simulation
├── improved_swarm.c       # Enhanced (MODM/Dynamic Policy) simulation
├── voronoi_swarm.c        # Voronoi (Spatial & Battery-Weighted) simulation
├── ils_swarm.c            # ILS (Iterated Local Search / Swap Refinement)
└── crl_swarm.c            # CRL (Collective Reinforcement Learning)
```

---

## 🔷 Implemented Algorithms

The project compares **five distinct task-allocation strategies**:

### 1. Baseline (Auction-Based) — [newmain.c](file:///d:/VSC/DevC++/SwarmCoord/newmain.c)
A simple utility-based auction where agents bid for incoming tasks. 
- **Bidding Formula**: 
  $$\text{Bid} = \alpha \times \text{workload} + \beta \times (100 - \text{battery})$$
- The agent with the lowest bid wins the task.
- Uses basic rule-based offloading: if an agent's battery falls below $30\%$, it attempts to offload one task to its neighbor with the highest battery.

### 2. Enhanced (MODM / Dynamic Policy Switching) — [improved_swarm.c](file:///d:/VSC/DevC++/SwarmCoord/improved_swarm.c)
An interactive simulation implementing a Multi-Objective Decision-Making (MODM) strategy. It dynamically tunes system policy parameters ($\alpha$ and $\beta$) at each step:
- **Max Throughput** ($\text{Min Battery} > 60\%$): Focuses aggressively on task completion ($\alpha = 3.5, \beta = 1.0$).
- **Steady State** ($40\% \le \text{Min Battery} \le 60\%$): Standard balanced operation ($\alpha = 2.0, \beta = 1.8$).
- **Fleet Balance** ($\text{Battery Spread} > 40\%$): Rebalances load away from highly utilized agents ($\alpha = 1.5, \beta = 2.5$).
- **Critical Survival** ($\text{Min Battery} < 20\%$): Hard focus on saving weak agents ($\alpha = 1.0, \beta = 4.0$).
- **Task Priorities**: High-priority tasks (priority > 8) bypass normal safety thresholds to ensure critical work is completed.
- **Emergency Dumping**: If battery drops below critical levels, the agent dumps *all* tasks to a healthier neighbor.

### 3. Voronoi-Based (Spatial Allocation) — [voronoi_swarm.c](file:///d:/VSC/DevC++/SwarmCoord/voronoi_swarm.c)
A geometry-based strategy where tasks appear at random coordinates on a $100 \times 100$ 2D map.
- **Cell Weighting**: Agents compute their distance to the task. To account for battery status, the distance is weighted:
  $$\text{Effective Distance} = \frac{\text{Euclidean Distance}}{\text{Battery Ratio} + 0.1}$$
- The agent with the minimum effective distance wins and moves to the task's location. Stronger agents cover larger spatial "cells," while weaker agents contract their coverage area.

### 4. Iterated Local Search (ILS) — [ils_swarm.c](file:///d:/VSC/DevC++/SwarmCoord/ils_swarm.c)
An optimization-based strategy that refines task assignments in two phases:
- **Phase 1 (Initial Assignment)**: Computes a baseline auction score based on load and battery.
- **Phase 2 (Refinement)**: Performs an iterative pairwise comparison of agents. If a weak, overloaded agent can hand over a task to a neighbor with at least $20\%$ more battery, the task is swapped. This local search continues until no further improvements are possible.

### 5. Collective Reinforcement Learning (CRL) — [crl_swarm.c](file:///d:/VSC/DevC++/SwarmCoord/crl_swarm.c)
A learning-based model where agents adapt their behavior dynamically.
- Each agent tracks a **willingness** parameter ($0.1 \le w \le 1.0$).
- **Score**: Winning probability is computed as $w \times \text{battery ratio}$.
- **Reinforcement**: After every step:
  - If battery is healthy ($>30\%$) and agent worked: increase willingness ($w \leftarrow w + 0.05$).
  - If battery is low ($\le 30\%$) and agent worked: penalize willingness ($w \leftarrow w - 0.10$).
- Agents naturally learn to back off as they approach battery depletion, creating emergent self-preservation without hard-coded policy rules.

---

## 🔷 Comparative Results & Analysis

Executing the benchmarks using `compare_results.py` yields the following performance comparison over 15 simulation steps:

| Algorithm | Total Work Done | Energy Spent | Efficiency (Work/Energy) | Approach Type |
| :--- | :---: | :---: | :---: | :--- |
| **Baseline (Auction)** | 12 | 362 | 0.03 | Fixed heuristics |
| **Enhanced (MODM)** | 15 | 298 | 0.05 | Rule-based dynamic weights |
| **Voronoi (Spatial)** | 15 | 300 | 0.05 | Geometric weighting |
| **ILS (Refinement)** | 15 | 300 | 0.05 | Post-assignment local search |
| **CRL (Learning)** | 15 | 225 | **0.07** | Emergent self-regulation |

### Key Takeaways
- **CRL Wins on Efficiency**: While Enhanced, Voronoi, and ILS all achieve the maximum work capacity (15 tasks), CRL does so with **$\sim 25\%$ less energy consumption** than the other advanced algorithms, resulting in a **$133\%$ efficiency improvement over the Baseline**.
- **Emergent Self-Regulation**: CRL succeeds because agents learn to scale down participation before hitting critical thresholds. In contrast, static and rule-based systems (like Baseline) trigger offloading *after* energy becomes low, causing unnecessary movement and coordination overhead.

---

## 🔷 Getting Started & Execution

### Prerequisites
- A C compiler (e.g., `gcc` / MinGW)
- Python 3.x (to run comparison script)

### Running the Comparison Suite
You can compile and run all simulations simultaneously and view the benchmark table with:
```bash
python compare_results.py
```

### Running an Individual Simulation
To compile and run any algorithm manually, use:
```bash
# Example for CRL
gcc crl_swarm.c -o crl_swarm.exe
./crl_swarm.exe
```

*(Note: `improved_swarm.c` operates in an interactive step-by-step mode. When running it individually, press `ENTER` to progress through each step.)*
