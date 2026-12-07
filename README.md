# Medicine Batch Dispensing System (LIFO)

A console-based C++ application that simulates a pharmacy medicine dispensing rack using a **Last-In, First-Out (LIFO)** stack data structure. 

This project demonstrates core Object-Oriented Programming (OOP) principles, generic programming with templates, dynamic memory management, and robust exception handling in C++.

---

## 📋 Features

* **Add Medicine Batch (`Push`):** Add a new batch of medicine (Batch ID, Name, Quantity, Expiry Date) to the top of the dispensing rack.
* **Dispense Top Batch (`Pop`):** Remove and dispense the most recently added medicine batch from the top of the rack.
* **Check Next Batch (`Peek`):** View a brief summary of the batch currently at the top of the rack without removing it.
* **View All Batches:** Display all medicine batches currently stored in the rack from top to bottom.
* **Capacity & Error Management:** Dynamically sets rack size at runtime and safely handles stack overflow, stack underflow, and invalid user inputs.

---

## 🧠 C++ Concepts Demonstrated

This codebase serves as a practical reference for several intermediate C++ concepts:
1. **Function Templates:** `printDivider<T>()` dynamically prints formatted console dividers using any data type.
2. **Classes & Objects:** `MedicineBatch` encapsulates batch attributes with default and parameterized constructors, getters, and a destructor.
3. **Function Overloading:** `MedicineBatch::display()` is overloaded to support both full details (`display()`) and a brief summary (`display(bool brief)`).
4. **Class Templates & Dynamic Memory:** `DispensingStack<T>` implements a generic stack using dynamic array allocation (`new T[capacity]`) and cleans up resources automatically in its destructor (`delete[]`).
5. **Exception Handling:** Uses nested `try-catch` blocks with standard exceptions (`invalid_argument`, `overflow_error`, `underflow_error`, and `runtime_error`) to prevent crashes on bad input or stack limits.

---

## 🛠️ Prerequisites

* A C++ compiler supporting **C++11** or higher (e.g., `g++`, `clang++`, or MSVC).

---

## 🚀 How to Compile and Run

1. **Save the code** into a file named `main.cpp`.
2. **Open your terminal** or command prompt and navigate to the directory containing `main.cpp`.
3. **Compile the program:**
   ```bash
   g++ -std=c++11 main.cpp -o dispensing_system
   ```
4. **Run the executable:**
   * **Linux/macOS:**
     ```bash
     ./dispensing_system
     ```
   * **Windows:**
     ```cmd
     dispensing_system.exe
     ```

---

## 💻 Example Usage

```text
=============================================
   MEDICINE BATCH DISPENSING SYSTEM (LIFO)   
=============================================
Enter maximum capacity of the dispensing rack: 3
---------------------------------------------
1. Add Medicine Batch (Push)
2. Dispense Top Batch (Pop)
3. Check Next Batch to Dispense (Peek)
4. View All Batches in Rack
5. Exit
Enter your choice: 1
Enter Batch ID: 101
Enter Medicine Name: Paracetamol 500mg
Enter Quantity: 50
Enter Expiry Date (MM/YYYY): 12/2027
Success: Batch added to the top of the rack.
---------------------------------------------
1. Add Medicine Batch (Push)
2. Dispense Top Batch (Pop)
3. Check Next Batch to Dispense (Peek)
4. View All Batches in Rack
5. Exit
Enter your choice: 3
-> Top Batch: Paracetamol 500mg (ID: 101)
```
