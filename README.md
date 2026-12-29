# BMI Health Calculator

A graphical BMI (Body Mass Index) calculator developed using C++ and the Raylib graphics library as a Programming Fundamentals Lab project.

The application calculates BMI using weight and height, displays the BMI category, provides a reference weight range, and saves previous results.

## Screenshot

![BMI Health Calculator](bmi.webp)

## Features

- User-friendly graphical interface.
- Professional teal, navy, and light grey color scheme.
- Smooth and readable fonts.
- Input weight in kilograms (kg).
- Input height in centimeters (cm).
- Calculates BMI automatically.
- Displays BMI categories with different colors.
- Displays the reference weight range for the entered height.
- Stores the last five BMI calculations.
- Saves and loads history using a text file.
- Calculate and Clear buttons.
- Input validation to prevent invalid calculations.
- Scrollable information page explaining BMI and its categories.
- Mouse and keyboard support.
- Resizable window with automatic text, button, and interface scaling.
- Modular code structure for easier understanding and maintenance.

## BMI Formula

BMI = Weight (kg) / Height (m)²

The program automatically converts height from centimeters to meters before calculating BMI.

## BMI Categories

The application uses the following standard adult BMI categories:

| Category | BMI Range | Display Color |
|---|---|---|
| Underweight | Below 18.5 | Blue |
| Normal | 18.5 to below 25 | Green |
| Overweight | 25 to below 30 | Orange |
| Obese | 30 and above | Red |

## C++ Concepts Used

| Concept | Purpose |
|---|---|
| Variables | Store weight, height, BMI, and other values |
| Data Types | int, float, double, bool, and string |
| Conditional Statements | Determine BMI categories and validate input |
| Loops | Display history and keep the program running |
| Arrays | Store categories, colors, and BMI history |
| Parallel Arrays | Store BMI values and their corresponding categories |
| Functions | Divide the program into smaller tasks |
| Pointers | Return calculated values through function parameters |
| References | Pass strings to functions efficiently |
| File Handling | Save and load previous calculations |
| Modularity | Organize the program into independent functions |

## Program Modularity

The program is divided into smaller functions. Each function performs a specific task, making the code easier to understand, debug, and maintain.

| Function | Purpose |
|---|---|
| initializeProgram() | Initializes the window, font, and history |
| updateLayout() | Adjusts the interface when the window is resized |
| handleInput() | Manages user input |
| handleCalculatorInput() | Handles calculator buttons and keyboard input |
| handleInfoInput() | Handles the information page controls |
| calculateBMI() | Calculates the BMI value |
| getCategoryIndex() | Determines the BMI category |
| getHealthyRange() | Calculates the reference weight range |
| saveHistory() | Saves BMI history to a file |
| loadHistory() | Loads previous BMI results |
| drawCalculatorPage() | Displays the calculator interface |
| drawInfoPage() | Displays BMI information |
| drawHistory() | Displays previous calculations |
| drawResultPanel() | Displays the calculation result |
| drawScreen() | Draws the current application page |
| closeProgram() | Releases resources and closes the application |

## Main Function

The main function controls the application by calling separate functions.

```cpp
int main() {
    initializeProgram();

    while (!WindowShouldClose()) {
        updateLayout();
        handleInput();
        drawScreen();
    }

    closeProgram();
    return 0;
}
```

This modular structure keeps the main function short, simple, and organized.

## Technologies Used

- C++
- Raylib Graphics Library
- Linux / Ubuntu
- GCC / G++ Compiler
- Git and GitHub

## Project Files

| File | Description |
|---|---|
| main.cpp | Complete C++ source code |
| history.txt | Stores the last five BMI calculations |
| bmi.webp | Screenshot of the application |
| README.md | Project documentation |

## Build and Run

### Requirements

- C++ compiler (G++)
- Raylib graphics library

Raylib must be installed before compiling the program.

Raylib repository: https://github.com/raysan5/raylib

### Compile

Open the terminal inside the project folder and run:

```bash
g++ main.cpp -o bmi -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
```

### Run

```bash
./bmi
```

## How to Use

1. Open the application.
2. Enter your weight in kilograms.
3. Enter your height in centimeters.
4. Click Calculate or press Enter.
5. View your BMI result and category.
6. Click Clear to enter new values.
7. Click Info to learn more about BMI.
8. Previous calculations are automatically saved in history.txt.

## Project Objectives

- Apply basic C++ programming concepts.
- Learn graphical user interface development using Raylib.
- Understand functional modularity.
- Practice arrays, pointers, functions, and file handling.
- Develop an interactive and user-friendly application.

## Disclaimer

This application is developed for educational purposes. BMI is a general screening measurement and is not a substitute for professional medical advice.

## Author

**Bilal Shah**

Programming Fundamentals Lab Project

GitHub: [@bilalshah406](https://github.com/bilalshah406)
