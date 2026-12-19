# EXPENZO - Personal Expense Tracker

EXPENZO is a simple expense tracker made using C. The idea behind this project was to build something practical while learning C programming and applying concepts I've covered so far.

It runs in the terminal and lets you add, view, search and delete expenses. It also saves your data in a text file, so your expenses are still available the next time you run the program.

## Features

- Add a new expense with its amount, category, date and description.
- View all recorded expenses.
- Search for expenses by category.
- View a summary of total, highest and average expenses.
- Delete expenses using their unique ID.
- Automatically save and load expenses using file handling.

## Built With

- C
- GCC
- VS Code

## Concepts Used

- Structures
- Arrays
- Functions
- Pointers
- Loops and conditional statements
- String handling
- File handling

## How to Run

**1. Clone the repository**

git clone https://github.com/BigDheer/EXPENZO.git

**2. Open the project folder**

cd EXPENZO

**3. Compile the program**

gcc main.c -o expenzo.exe

**4. Run it**

./expenzo.exe

## Project Structure

EXPENZO/
│
├── main.c
├── expenses.txt
└── README.md

## What's Next?

There are still a few things I'd like to add to this project:

- Editing existing expenses.
- Better input validation.
- Proper monthly summaries.
- Category-wise expense summaries.
- Exporting expenses to CSV.

## About

This is one of my first projects in C, and I'm building it to get better at programming by working on something practical.

Author: BigDheer