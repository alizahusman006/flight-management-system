# Flight Management System

This is a Data Structures and Algorithms term project implemented in C++. It is organized into three separate program files. Each file has its own `main()` function, so compile and run one module at a time.

## Project modules

- **Module 1 — Flight management with a Binary Search Tree (BST):** add, search, cancel, and display flights; calculate flight duration; and choose a ticket type.
- **Module 2 — Runway command with a Max-Heap:** register flights in the departure queue, view or clear the next flight, declare an emergency, report a delay, and display the departure board.
- **Module 3 — Integrated flight management and airport network:** combines the BST and heap with an airport graph. It displays the network, finds reachable airports and fewest-leg routes with BFS, and lists routes with DFS.

## Files

| File | Purpose |
| --- | --- |
| `module1.cpp` | Module 1 BST program |
| `module2.cpp` | Module 2 Max-Heap program |
| `module3.cpp` | Integrated BST, Max-Heap, and graph program |
| `flights.txt` | Flight records used by Module 3 |
| `runway.txt` | Runway queue records used by Module 2 |

The programs use text files in the current working directory. Run the program from this project folder so it can find its data files. Module 1 uses `output.txt`; Module 2 uses `runway.txt`; Module 3 uses `flights.txt` and `priority_flights.txt`. Some of these files are created or updated by the program when you save records.

## Requirements

- A C++ compiler, such as `g++` or `clang++`
- macOS: install the Xcode Command Line Tools if a compiler is not already available:

```bash
xcode-select --install
```

## Compile and run

Open Terminal and move to the project folder:

```bash
cd "/Users/alizahusman/Desktop/DSA term project"
```

Compile and run **one module at a time**.

### Module 1

```bash
g++ -std=c++11 module1.cpp -o module1
./module1
```

### Module 2

```bash
g++ -std=c++11 module2.cpp -o module2
./module2
```

### Module 3

```bash
g++ -std=c++11 module3.cpp -o module3
./module3
```

## Data file note

The Phase 3 specification names `flights.txt` and `priority_flights.txt`. Module 3 uses those names. If you use a different filename, update the filename in the source code to match it. Keep a backup of your text data files before testing actions that cancel or clear flights, since those actions update the saved records.
