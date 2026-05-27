# Task Management System

A command-line task management system built in C++ demonstrating core
software engineering principles: OOP, STL containers, file persistence,
and modular design.

## Features

- Create, update, and delete tasks with title, description, priority (LOW/MEDIUM/HIGH),
  status (TODO/IN_PROGRESS/DONE), deadline, and user assignment
- User management — add/delete users, view their assigned tasks
- Project management — group tasks under projects, track deadlines
- Filter tasks by status, priority, assigned user, or project
- Persistent storage via pipe-delimited flat files (no external DB needed)

## Project Structure

```
task_manager/
├── include/
│   ├── types.h          # Priority & Status enums + helpers
│   ├── Task.h           # Task class
│   ├── User.h           # User class
│   ├── Project.h        # Project class
│   ├── FileManager.h    # File I/O layer
│   └── TaskManager.h    # Central controller
├── src/
│   ├── Task.cpp
│   ├── User.cpp
│   ├── Project.cpp
│   ├── FileManager.cpp
│   └── TaskManager.cpp
├── main.cpp             # Interactive CLI
├── Makefile
└── data/                # Auto-created; stores tasks.dat, users.dat, projects.dat
```

## Build & Run

```bash
make        # compile
make run    # compile + run
make clean  # remove binaries
```

Requires: g++ with C++17 support.

## Design Highlights

- **OOP**: Each entity (`Task`, `User`, `Project`) is a self-contained class with
  getters, setters, and its own serialization logic.
- **STL**: Uses `std::vector` for dynamic collections and `std::priority_queue`-style
  sorting via `filterByPriority`.
- **Separation of concerns**: `FileManager` owns I/O, `TaskManager` owns business
  logic, `main.cpp` owns the UI.
- **Error handling**: All invalid IDs and empty inputs are caught and reported
  gracefully without crashing.
