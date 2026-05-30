# Flappy Bird Clone (C++ OOP Project)

A Flappy Bird-inspired game developed in **C++** using **Raylib** and **Object-Oriented Programming (OOP)** concepts.

## Features

* Smooth bird movement with gravity and flap mechanics
* Randomly generated pipes
* Collision detection
* Score tracking based on pipes crossed
* Increasing difficulty (game speeds up every 10 pipes)
* High score system
* Restart functionality using the spacebar
* Custom PNG bird sprite support
* Multi-file OOP project structure

---

## Technologies Used

* **C++**
* **Raylib**
* **VS Code**
* **GCC / MinGW**

---

## OOP Concepts Used

### Encapsulation

Classes like `Bird`, `Pipe`, and `Game` encapsulate their own data and functions.

### Abstraction

Game logic is divided into reusable components and methods.

### Modularity

Project is separated into multiple `.cpp` and `.h` files for clean structure.

---

## Project Structure

```bash
Bird_Game/
│
├── src/
│   ├── main.cpp
│   ├── Bird.cpp
│   ├── Bird.h
│   ├── Pipe.cpp
│   ├── Pipe.h
│   ├── Game.cpp
│   └── Game.h
│
├── assets/
│   └── bird.png
│
└── .vscode/
    ├── tasks.json
    └── c_cpp_properties.json
```

---

## Controls

| Key   | Action         |
| ----- | -------------- |
| SPACE | Flap / Restart |

---

## How to Run

### 1. Clone the repository

```bash
git clone <https://github.com/icemanbrook/Flappy>
```

### 2. Open the project in VS Code

### 3. Build the project

Press:

```bash
Ctrl + Shift + B
```

### 4. Run the game

```bash
.\flappy.exe
```

---

## Future Improvements

* Sound effects
* Animated bird sprites
* Scrolling background
* Web version using WebAssembly
* Save high score to file

---

## Author

Akshat Patil

---

## License

This project is for educational purposes.
