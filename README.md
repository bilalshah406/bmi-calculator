# BMI Health Calculator

A desktop BMI calculator with a graphical interface, written in **C++** with **Raylib** on Linux.

![BMI Calculator Screenshot](screenshot.png)

## Features

- Type weight (kg) and height (cm) into input boxes
- Shows the BMI number and its category in color
- Shows the healthy weight range for your height
- Keeps a history of the last 5 results
- Saves the history to a file, so it is still there next time
- Info page that explains BMI, the four groups, and how age affects the result
- Resizable window

## C++ Concepts Used

- Data types: `int`, `double`, `bool`, `string`
- Control structures: `if / else`
- Loops: `for`, `while`
- Arrays: category names, colors, and the history
- Functions: one for each job (calculate, draw, save, load)
- Pointers: functions send results back through pointer parameters
- File handling: `ifstream` and `ofstream`

## Build and Run

Raylib must be installed first (see https://github.com/raysan5/raylib).

```bash
g++ main.cpp -o bmi -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./bmi
```

## Author

- **GitHub:** [@bilalshah406](https://github.com/bilalshah406)
