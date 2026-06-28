# PlanMaster - OOP Task Management System

PlanMaster is a console-based C++ task management system developed as an Object-Oriented Programming project. The application allows users to create an account, sign in, and manage tasks using a menu-driven interface.

## Project Overview

This project demonstrates core OOP concepts in C++ through a practical task management system. It uses classes, constructors, getters, setters, dynamic memory allocation, validation functions, and file handling to store user and task data.

The program stores data locally in text files and allows every user account to maintain its own task list.

## Main Features

- User signup with account number, name, password, and role
- User signin with account number and password
- Password validation using uppercase, lowercase, and special character checks
- 10-digit account number validation
- Create new tasks
- View tasks
- Update existing tasks
- Delete tasks
- Mark tasks as completed
- Validate due dates
- Validate start and end time
- Filter/view tasks by date-related options
- Save and load data using text files

## OOP Concepts Used

- Classes and objects
- Encapsulation using private data members
- Constructors and default constructors
- Getter and setter functions
- Dynamic memory allocation
- Array of objects
- Member functions
- File handling with `ifstream` and `ofstream`

## Files

| File | Purpose |
| --- | --- |
| `PlanMaster.cpp` | Main C++ source code for the complete project |
| `.gitignore` | Prevents executable files and generated data files from being uploaded |
| `GITHUB_UPLOAD_GUIDE.md` | Step-by-step guide for uploading this project to GitHub |

## Data Files Generated at Runtime

When the program runs, it may create these text files automatically:

- `UsersData.txt`
- `Total Account #.txt`
- `total_tasks.txt`
- Individual user task files such as `1234567890.txt`

These files contain local user/task data, so they are ignored by Git and should not be uploaded to GitHub.

## Requirements

- C++ compiler such as `g++`
- Windows terminal, PowerShell, Command Prompt, or any C++ IDE

## How to Compile

Open a terminal in the project folder and run:

```bash
g++ PlanMaster.cpp -o PlanMaster.exe
```

For a stricter compile check:

```bash
g++ PlanMaster.cpp -std=c++17 -Wall -Wextra -pedantic -o PlanMaster.exe
```

## How to Run

After compiling, run:

```bash
.\PlanMaster.exe
```

On Linux/macOS, use:

```bash
g++ PlanMaster.cpp -o PlanMaster
./PlanMaster
```

## Basic Usage

1. Select `Signup` to create a new account.
2. Enter a 10-digit account number.
3. Enter a password with at least one uppercase letter, one lowercase letter, and one special character.
4. Choose a role: `individual` or `group`.
5. Sign in using the same account number and password.
6. Use the task menu to create, view, update, delete, or complete tasks.

## Notes

- Date format should be `YYYY-MM-DD`.
- Time format should be `HH:MM`.
- End time must be greater than start time.
- The due date cannot be a past date.
- The program uses local text files for storage, so data remains available after closing the program.

## Build Status Checked

The project was checked with:

```bash
g++ PlanMaster.cpp -std=c++17 -Wall -Wextra -pedantic
```

Compilation completed successfully. The compiler showed warnings, but no build errors.

## Suggested Repository Name

Good GitHub repository name options:

- `PlanMaster-OOP-Project`
- `Cpp-Task-Management-System`
- `OOP-Task-Manager`

## Author

Add your name, roll number, section, and university details here before final submission.
