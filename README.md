# C Console Tetris Game

![Language](https://img.shields.io/badge/language-C-blue.svg)

This project is a dynamic Tetris game developed using the C programming language, designed to run on the command line (console/terminal). It demonstrates matrix manipulation, memory management, and core game algorithm logic.

## 🚀 Features

* **Dynamic Playground:** Users can define the width (base) and height (edge) of the game map at the start.
* **Unique Rotation Mechanism:** Blocks can be rotated clockwise by a user-specified number of turns.
* **Advanced Scoring:** Completed rows are cleared automatically, and the score is calculated dynamically based on map size.
* **High Score Tracking:** The highest score achieved is stored in memory during the session.
* **Random Block Generation:** 10 different block variations are generated randomly.

## 🛠 Installation & Usage

To run this project, you need a C compiler like **GCC**.

### 1. Clone the Repository
```bash
git clone https://github.com/1Gursel8/console-tetris-c.git
cd console-tetris-c
```

### 2. Compile
```bash
gcc main.c -o tetris
```

### 3. Run
* **Windows:**
    ```bash
    tetris.exe
    ```
* **Mac/Linux:**
    ```bash
    ./tetris
    ```

## 🎮 How to Play

Start the game by selecting **"1. Tetris Oyna"** from the menu and entering the desired dimensions.

### Controls
During the game, the system waits for a numerical input. This value is used for both placing and rotating the block:

| Input Type | Description | Example |
| :--- | :--- | :--- |
| **Positive Number** | Places the block in the specified column. | `3` (Drops block in column 3) |
| **Negative Number** | Rotates the block clockwise. | `-1` (Rotate once), `-2` (Rotate twice) |
| **0 (Zero)** | Ends the game and returns to the main menu. | `0` |

### Scoring Logic
The score formula is:
`Score = (Base Width * 100) / (Height - 1)`
The score coefficient changes based on the difficulty (narrow and tall maps yield different points).

## 📸 Screenshots

### 1. Main Menu
![Main Menu](screenshots/menu.png)

### 2. Game Start
![Game Start](screenshots/game_start.png)

### 3. Gameplay
![Gameplay 1](screenshots/gaming1.png)
![Gameplay 2](screenshots/gaming2.png)

## 👤 Author

**Gürsel Uyanık**
* Computer Engineering Student
* GitHub: [1Gursel8](https://github.com/1Gursel8)

---
*This project was developed for educational purposes.*