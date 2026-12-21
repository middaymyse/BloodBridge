# 🩸 BloodBridge – Emergency Blood Network

**An Intelligent Emergency Blood Matching and Response System built with C++ and Qt 6.**

BloodBridge is a desktop-based application designed to simplify emergency blood coordination by connecting patients with compatible blood donors. It provides donor management, emergency request handling, blood inventory tracking, priority-based matching, and shortest-route identification through an interactive graphical interface.

---

## 🚀 Features

### 1. Donor Management
- Register new blood donors with their personal details.
- View and search registered donors.
- Manage donor availability status.
- Store donor records using file handling.

### 2. Emergency Blood Requests
- Create emergency requests with patient details, required blood group, hospital, units, and urgency.
- Categorize requests as Critical, High, or Normal.
- Manage request status: Pending, Matched, and Completed.
- Prioritize urgent requests using a Priority Queue.

### 3. Blood Compatibility Matching
- Identify compatible donors based on blood group.
- Rank compatible donors using Bubble Sort.
- Display available donor information.
- Record successful donor-patient matches.

### 4. Blood Inventory Management
- View available blood stock for different blood groups.
- Add and update inventory quantities.
- Maintain inventory records using file handling and maps.

### 5. Advanced Donor Search
- Search donors using a Hash Map for efficient lookup.
- Search donors using a Binary Search Tree (BST).
- Display matching donor details.

### 6. Shortest Route Finder
- Represent locations using a weighted Graph.
- Calculate shortest routes using Dijkstra's Algorithm.
- Display the shortest route and its total distance.

### 7. Interactive Dashboard
- Display live donor and emergency request statistics.
- Show blood inventory and successful match counts.
- Display dynamic emergency alerts for pending requests.

---

## 🧠 Data Structures and Algorithms

The project demonstrates the practical implementation of the following concepts:

| Data Structure / Algorithm | Application |
|---|---|
| Arrays and Linked Lists | Data organization |
| Stack and Queue | Data structure concepts |
| Priority Queue | Emergency request prioritization |
| Map | Blood inventory management |
| Hash Map | Fast donor searching |
| Binary Search Tree | Donor searching |
| Graph | Location representation |
| Dijkstra's Algorithm | Shortest route calculation |
| Bubble Sort | Donor ranking |
| File Handling | Persistent data storage |

---

## 🛠️ Technology Stack

- **Programming Language:** C++
- **GUI Framework:** Qt 6
- **IDE:** Qt Creator
- **Build System:** CMake
- **Compiler:** MinGW
- **Storage:** Text File Handling

---

## 📂 Project Structure

```text
BloodBridge/
│
├── data/
│   └── .gitkeep
│
├── src/
│   ├── donor.cpp
│   ├── donor.h
│   ├── main.cpp
│   ├── mainwindow.cpp
│   ├── mainwindow.h
│   ├── request.cpp
│   └── request.h
│
├── CMakeLists.txt
└── .gitignore
```

---

## ⚙️ Installation and Setup

### Prerequisites
- Qt 6
- Qt Creator
- C++17 compatible compiler
- CMake

### Steps to Run

**1. Clone the repository**

```bash
git clone https://github.com/midd aymyse/BloodBridge.git
```

**2. Open the project**

Open Qt Creator and select the `CMakeLists.txt` file from the downloaded project folder.

**3. Configure the project**

Select a compatible Qt 6 kit and configure the CMake project.

**4. Build and Run**

Build the project and run the BloodBridge application through Qt Creator.

---

## 💾 Data Storage

BloodBridge uses text-file-based storage instead of a database.

Application records are maintained in separate files, including:

- `donors.txt`
- `requests.txt`
- `matches.txt`
- `blood_inventory.txt`

These files are created and updated by the application when records are added or modified.

---

## 👩‍💻 Developer

**Kareena Sah**

Developed independently as a hands-on project to explore the practical implementation of Data Structures and Algorithms using C++ and Qt 6.

---

## 🎯 Project Objective

The objective of BloodBridge is to demonstrate how data structures and algorithms can be applied to organize emergency blood requests, manage donor information, support compatibility-based matching, and identify efficient routes.

*Connecting donors. Supporting emergencies. Making coordination smarter.* 🩸
