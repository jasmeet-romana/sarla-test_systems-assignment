# Student Record Management System  
**C++ | WebSocket | CSV | Real-Time Multi-Client Synchronization**

By: Jasmeet Singh ROMANA

---

## 1. Overview

This project implements a real-time Student Record Management System demonstrating:

- Object-Oriented Programming in C++
- CSV file parsing and persistence
- Full CRUD operations (Create, Read, Update, Delete)
- Sorting and listing operations
- Real-time synchronization using WebSocket
- Multi-client broadcast (C++ client + browser)
- Basic performance monitoring
- Thread safety using `std::mutex`

The system consists of:

- C++ WebSocket Server
- C++ CLI Client
- Single HTML View (live updates)

---

## 2. Tech Stack

- C++
- WebSocket++ 
- Standalone Asio
- nlohmann/json
- CMake
- HTML + JavaScript (WebSocket API)

---

## 3. Project Structure
```text
student-test-system/
│
├── server/ # C++ WebSocket server (data + networking)
├── client/ # C++ CLI WebSocket client
├── view/ # Single HTML real-time view
├── data/ # students.csv (input + persisted output)
├── CMakeLists.txt
└── README.md
```

---

## 4. Features Implemented

### Data Layer
- Load `students.csv` on startup
- In-memory CRUD operations
- Search by ID / Name (if implemented)
- Sort by ID / Name
- Persist changes back to CSV after write operations

### Networking Layer
- WebSocket server (C++)
- Multi-client support
- Real-time broadcast of updates
- JSON-based message protocol

### Client Layer
- CLI-based C++ client
- Sends CRUD commands
- Receives live dataset updates

### View Layer
- Single HTML file
- Connects via WebSocket
- Displays live student table
- Allows CRUD operations
- No frameworks used (plain HTML/JS)

---

## 4. Dependencies (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install -y g++ cmake make libwebsocketpp-dev libasio-dev nlohmann-json3-dev
```

## 5. Build Instructions

From project root:
```bash
rm -rf build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

```
Executables generated:

build/server
build/client