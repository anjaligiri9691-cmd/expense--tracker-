# 💰 Expense Tracker System

![C](https://img.shields.io/badge/Language-C-blue.svg)
![Platform](https://img.shields.io/badge/Platform-CLI-lightgrey.svg)
![Status](https://img.shields.io/badge/Status-Completed-success.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)


A console-based expense tracking application built in C to manage daily expenses efficiently with categorized insights and budget monitoring.

## 🚀 Features

- Add, edit, and delete expenses
- View all expenses in a structured table
- Calculate total spending
- Category-wise expense tracking (food, transport, bills, other)
- Monthly expense summary
- Search expenses by description
- Budget limit alert system
- Persistent data storage using file handling
- Colorful CLI interface for better user experience

## 🛠 Tech Stack

- Language: C
- Concepts Used:
  - File Handling
  - Structures
  - Arrays
  - Functions
  - String Manipulation
  - Control Statements

## 📂 Project Structure

- `main.c` → Core expense tracker logic
- `expenses.dat` → Stores expense records (binary file)
- `temp.dat` → Temporary file for update/delete operations
- `README.md` → Project documentation

## ▶️ How to Run

clang main.c -o expense_tracker
./expense_tracker
