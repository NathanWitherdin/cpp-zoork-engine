# DeepStation Echo – C++ Text Adventure Engine

DeepStation Echo is a modular, object-oriented C++ text-based adventure game engine developed as part of a third-year software development project.

The project demonstrates structured OOP design, multi-class architecture, command parsing, and extended gameplay systems.

---

## Project Overview

This application implements a command-driven text adventure system where the player navigates rooms, interacts with objects, manages inventory, and solves environmental puzzles.

Part 2 expands the core engine with:

- Extended command parsing
- Wearable items
- Item combination logic
- Container systems
- Interactive terminals and objects
- Conditional room access
- Expanded gameplay mechanics

---

## Key Software Engineering Concepts

- Object-Oriented Programming (OOP)
- Multi-file modular architecture
- Encapsulation and abstraction
- Header/source separation (.h / .cpp)
- Command parsing system
- Inventory management system
- State-based interaction handling
- CMake project configuration

---

## Project Structure

- `main.cpp` – Program entry point
- `.cpp` files – Core implementation logic
- `.h` files – Class definitions and interfaces
- `CMakeLists.txt` – Build configuration

---

## How to Build

Using CMake:

```bash
mkdir build
cd build
cmake ..
make
./DeepStationEcho
```
