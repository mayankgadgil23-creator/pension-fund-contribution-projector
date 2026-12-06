# Pension Fund Contribution Projector

## Project Overview
The Pension Fund Contribution Projector is a console-based C++ application developed using Object-Oriented Programming (OOP) concepts. It projects the pension corpus based on monthly contributions, expected annual returns, annual contribution step-up, and employer matching.

The program generates a year-wise projection table and displays the final pension corpus and employer contribution share for two contributors.

## Objectives
- To calculate the projected pension corpus.
- To implement function overloading.
- To use classes, objects, and structures.
- To apply constant members.
- To implement exception handling for invalid ages.
- To display a year-wise pension projection table.

## Features
- Fixed monthly contribution projection.
- Annual contribution step-up projection.
- Employer matching contribution projection.
- Projection for two contributors.
- Year-wise pension corpus table.
- Input validation using exception handling.
- Formatted console output.

## OOP Concepts Used
- **Function Overloading:** Three overloaded `project()` functions.
- **Classes and Objects:** `PensionPlanner` class.
- **Structures:** `Contributor` structure.
- **Constant Members:** Retirement age and maximum expected return rate.
- **Exception Handling:** `try`, `catch`, and `throw`.
- **I/O Formatting:** `setw()` and `setprecision()`.

## Technologies Used
- Programming Language: C++
- IDE: Visual Studio Code
- Compiler: GCC (g++)
- Application Type: Console Application

## File Structure
```text
Pension-Fund-Contribution-Projector/
│
├── main.cpp
└── README.md
```

## How to Run the Project

### Step 1: Compile the Program
```powershell
g++ main.cpp -o main.exe
```

### Step 2: Run the Program
```powershell
.\main.exe
```

## Input Details
The program accepts:
- Contributor Name
- Age
- Monthly Contribution