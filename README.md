# FindIt – Campus Lost and Found System

A menu-driven C++ console application developed for the **Programming Fundamentals Lab (BSSE 1-A)** at **SZABIST University, Islamabad**. FindIt helps campus staff register found property, search records, track claim/return workflows, and save data locally between runs.

## Features
- **Register Found Items** with required-field validation (up to 100 records via an array of structures)
- **View All Records** & **Check Item Status** by ID
- **Case-Insensitive Linear Search** by partial item name
- **Alphabetical Sorting** using bubble sort by item name
- **Claim & Return Workflow** (`Available` → `Claimed` → `Returned`) with digits-only registration numbers and letters-only department codes
- **Pointer-Based Status Updates** via `updateStatus(Item *item, const string &newStatus)`
- **Category & Status Summary** using a 3×3 two-dimensional array (`Electronics`, `Documents`, `Other`)
- **Local File Persistence** using `ifstream`/`ofstream` (`findit_records.txt`)

## How to Run
Compile and run using any C++17-compatible compiler (such as GCC / MinGW / Dev-C++):

```bash
g++ -std=c++17 FindIt_Final.cpp -o findit
./findit
```
