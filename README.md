# E-Challan Management System

A console-based traffic violation (challan) management system built in C++ for a Data Structures & Algorithms course. Instead of relying on the STL, every core structure — hash table, AVL tree, linked list, queue, stack, and graph — is implemented from scratch and wired together into one working system that mimics how a real traffic authority would track vehicles, issue fines, manage appeals, and analyze violation hotspots across city zones.

## Why six data structures, and why each one

Each structure was picked because it's the right tool for a specific real operation in the system — not bolted on for the sake of variety:

| Structure | Used for | Why this structure fits |
|---|---|---|
| **Hash Table** | Vehicle registry, lookup by registration number | O(1) average lookup — every operation (issuing a challan, paying one, filtering) starts with finding a vehicle by reg. no. |
| **AVL Tree** | All challans, ordered by fine amount | Keeps challans balanced and sorted, enabling fast fine-range queries (`findRange`) and min/max fine lookups without a linear scan |
| **Singly Linked List** | Per-vehicle challan history | Each vehicle owns its own history list — a natural one-to-many relationship, and cheap to grow as new challans are issued |
| **Queue (FIFO)** | Unpaid challans | Challans are naturally processed in the order they were issued — first issued, first expected to be paid |
| **Stack (LIFO)** | Appeal system | Appeals apply to the most recently issued challan first, which is exactly what a stack's `Top()`/`pop()` give you |
| **Graph (adjacency list + BFS)** | City zone hotspot detection | Zones (F-6, G-9, I-8, I-10, Blue Area, Saddar) are connected as a real road network graph; BFS finds reachable zones from a starting point, and violation counts per zone surface the hotspot |

## How a challan actually flows through the system

This is the core design worth understanding — issuing a single challan touches five structures in one operation (`issueChallan` in `features/ChallanOps.h`):

1. **Hash Table** — the vehicle is looked up by registration number
2. **AVL Tree** — the new challan is inserted, keeping the tree balanced by fine amount
3. **Linked List** — the challan is added to that vehicle's own history list
4. **Queue** — the challan is enqueued as unpaid
5. **Stack** — the challan is pushed for potential appeal
6. **Graph** — the violation count for that zone is incremented

Paying or appealing a challan reverses parts of this — `payChallan` removes it from the queue and updates its status in both the stack and the AVL tree; `appealChallan` pops it off the stack and removes it from both the tree and the queue. Keeping status in sync across three structures (queue, stack, AVL tree) for the same challan was one of the harder correctness problems in this project — see `updateStatus` in `Stack.cpp` and `AVLTree.cpp`, which exist specifically to fix a bug where a paid challan could still show as "Unpaid" in another structure.

## Features

- **Vehicle Management** — register, search, delete, list all vehicles, view a vehicle's full challan history
- **Challan Operations** — issue a challan (with violation type and fine auto-calculated), pay a challan, appeal the most recent challan, view all unpaid challans
- **Search & Filter** — search challans by fine range (AVL in-order traversal within bounds), find min/max fine instantly, filter registered vehicles by city
- **Hotspot Analysis** — BFS traversal from any zone, view a zone's direct neighbors, identify the current city-wide violation hotspot
- **Reports** — generate summary reports across the system
- **Automatic blacklisting** — a vehicle is flagged `isBlacklisted` once its violation count crosses a threshold (`BLACKLIST_THRESHOLD = 5`)
- **Built-in test data** — `populateTestData()` seeds 6 vehicles and a dozen challans so the system can be demoed without manual data entry every run

## Fine calculation

Fines are assigned automatically based on violation type (`Challan::getFineAmount()`):

| Violation | Fine (PKR) |
|---|---|
| Signal Break | 2000 |
| Over Speed | 3000 |
| No Helmet | 1500 |
| Wrong Parking | 1000 |
| Other | 500 |

## Project structure

```
e-challan-management-system/
├── main.cpp              # Menu system and program entry point
├── objects/               # Core data models
│   ├── Vehicle.h / .cpp
│   └── Challan.h / .cpp
├── structures/             # Custom-built data structures
│   ├── HashTable.h / .cpp  # Vehicle registry (linear probing, tombstone deletion)
│   ├── AVLTree.h / .cpp    # Challans ordered by fine amount
│   ├── LinkedList.h / .cpp # Per-vehicle challan history
│   ├── Queue.h / .cpp      # Unpaid challans (FIFO)
│   ├── Stack.h / .cpp      # Appeal system (LIFO)
│   └── Graph.h / .cpp      # Zone network + hotspot detection (BFS)
└── features/                # Feature logic that ties structures together
    ├── VehicleMgmt.h
    ├── ChallanOps.h
    ├── SearchFilter.h
    ├── Hotspot.h
    └── Reports.h
```

## Design notes

- **Hash Table** uses a polynomial-style rolling hash (`sum of char codes % table size`) with **linear probing** for collision resolution, and a three-state slot system (`EMPTY`, `FULL`, `DELETED`) — the `DELETED` state acts as a tombstone so probing sequences aren't broken by a deletion.
- **AVL Tree** is a genuine self-balancing implementation with left/right rotations and height tracking — not just a plain BST — which keeps fine-range queries fast even as challans accumulate.
- **Graph** uses an adjacency list (linked list per zone) rather than an adjacency matrix, which fits a sparse city-zone network better and keeps memory proportional to actual road connections rather than all possible pairs.
- The **feature layer** (`features/*.h`) is intentionally kept separate from the structures themselves — each structure only knows how to manage its own data, while the feature functions coordinate multiple structures for a single real-world action (like issuing a challan). This separation is what makes the five-structure challan flow above possible without tangled dependencies.

## How to run

This is a Visual Studio C++ console project. Open the `.cpp`/`.h` files in Visual Studio (or compile directly), build, and run — `main()` boots into `populateTestData()` and drops you into the main menu.

```bash
g++ main.cpp objects/*.cpp structures/*.cpp -o echallan
./echallan
```

## Author

Built by Hamza — BS Information Technology, Bahria University Islamabad — as a Data Structures & Algorithms semester project.
