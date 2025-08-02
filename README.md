# Snakegame
# Snake Game (Console-based)
جامعة الخرطوم
كلية العلوم الرياضية و المعلوماتية 
Object Oriented Programming

Snake Game using C++
XProgrammers Group :
Members :
_Jodaya Abdelmonim Hassun 20_406
_Elsura Muhammaed Eltahir Abbas 16_511
_Minen abdallah ahmed 21_114

The simple console game that we have created is a C++ implementation of the classic Snake game in which you move the snake around the grid, eat apples to lengthen the =snake, and increase your score!

## How to Play
- When the game is loaded, it will print a welcome message and the control instructions, and you can start the game.
- You will control the snake with the keyboard:
  - `W` - Move Up
  - `S` - Move Down
  - `A` - Move Left
  - `D` - Move Right
  - `P` - Pause / Resume
  - `X` - Exit the game

## Features
- Keeps track of the score in real-time, and saves the score for the highest score.
- Regular Apple (🍎) = 5 points.
- For every 4 regular apples consumed, a Big Apple (🍏) appears = 10 points.
- Game speed increases with every score increase.
- Pause and resume.
- Provide an option to restart after Game Over.

## How to Run
1. Open the project in any C++ IDE (e.g., Code::Blocks, Visual Studio, or Dev-C++).
2. Make sure `highscore.txt` is in the same location as the `main.cpp` file (if it doesn't exist, it will be automatically created for you).
3. Compile and run the `main.cpp`.
4. enjoy the game!

## Files
- `main.cpp` = Core game logic.
- `highscore.txt` = Text file for storing the highest score.
- `README.md`: This documentation file.

## Notes
- Please ensure your terminal/console supports using and displaying Unicode for emoji (🍎 🍏).
- There may be some visual spacing between the lines because the emoji are much wider than the standard character in the consol
