#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

// 1. FUNCTION TEMPLATE: Generic helper to print formatted headers or values
template <typename T>
void printDivider(T symbol, int count) {
    for (int i = 0; i < count; i++) {
        cout << symbol;
    }
    cout << endl;
}

// 2. CLASS & OBJECTS: Represents a single Medicine Batch
class MedicineBatch {
private:
    int batchID;
    string medicineName;
    int quantity;
    string expiryDate;

public:
    // Default Constructor (needed for Dynamic Array of Objects)
    MedicineBatch() : batchID(0), medicineName("None"), quantity(0), expiryDate("N/A") {}

    // Parameterized Constructor
    MedicineBatch(int id, string name, int qty, string exp)
        : batchID(id), medicineName(name), quantity(qty), expiryDate(exp) {}

    // Destructor
    ~MedicineBatch() {
        // Destructor runs automatically when objects go out of scope or are deleted
    }

    // 3. FUNCTION OVERLOADING: Two ways to display batch info
    void display() const {
        cout << "[Batch ID: " << batchID << "] " << medicineName 
             << " | Qty: " << quantity << " | Exp: " << expiryDate << endl;
    }

    void display(bool brief) const {
        if (brief) {
            cout << "-> Top Batch: " << medicineName << " (ID: " << batchID << ")" << endl;
        } else {
            display();
        }
    }

    int getBatchID() const { return batchID; }
};

// 4. CLASS TEMPLATE: Generic Stack using Dynamic Memory Allocation
template <typename T>
class DispensingStack {
private:
    T* stackArray;   // Pointer for Dynamic Array of Objects
    int capacity;
    int top;

public:
    // Parameterized Constructor with Dynamic Memory Allocation
    DispensingStack(int size) {
        if (size <= 0) {
            throw invalid_argument("Stack capacity must be greater than zero!");
        }
        capacity = size;
        stackArray = new T[capacity]; // Dynamically allocating array of objects
        top = -1;
    }

    // Destructor to free dynamically allocated memory
    ~DispensingStack() {
        delete[] stackArray;
        cout << "\n[System] Dynamic memory freed safely." << endl;
    }

    // Push a batch onto the stack (LIFO - Last In, First Out)
    void push(const T& item) {
        if (top >= capacity - 1) {
            // 5. EXCEPTION HANDLING: Throwing overflow error
            throw overflow_error("Dispensing Rack is FULL! Cannot add more batches.");
        }
        stackArray[++top] = item;
        cout << "Success: Batch added to the top of the rack." << endl;
    }

    // Pop (dispense) the top batch from the stack
    T pop() {
        if (top < 0) {
            // 5. EXCEPTION HANDLING: Throwing underflow error
            throw underflow_error("Dispensing Rack is EMPTY! No batches left to dispense.");
        }
        return stackArray[top--];
    }

    // Peek at the top batch without removing it
    T peek() const {
        if (top < 0) {
            throw underflow_error("Dispensing Rack is EMPTY!");
        }
        return stackArray[top];
    }

    // Display all batches currently in the stack
    void showAll() const {
        if (top < 0) {
            cout << "The dispensing rack is currently empty." << endl;
            return;
        }
        cout << "\n--- Current Batches in Rack (Top to Bottom) ---" << endl;
        for (int i = top; i >= 0; i--) {
            stackArray[i].display(); // Calls normal display()
        }
    }
};

// Main Console Menu
int main() {
    int rackSize;
    printDivider('=', 45);
    cout << "   MEDICINE BATCH DISPENSING SYSTEM (LIFO)   " << endl;
    printDivider('=', 45);

    cout << "Enter maximum capacity of the dispensing rack: ";
    cin >> rackSize;

    try {
        // Creating a template stack object specifically for MedicineBatch
        DispensingStack<MedicineBatch> rack(rackSize);

        int choice;
        do {
            printDivider('-', 45);
            cout << "1. Add Medicine Batch (Push)\n";
            cout << "2. Dispense Top Batch (Pop)\n";
            cout << "3. Check Next Batch to Dispense (Peek)\n";
            cout << "4. View All Batches in Rack\n";
            cout << "5. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            // Handling invalid non-numeric input
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                throw runtime_error("Invalid input! Please enter a number.");
            }

            // Inner try-catch so stack errors don't crash the whole program
            try {
                if (choice == 1) {
                    int id, qty;
                    string name, exp;
                    cout << "Enter Batch ID: ";
                    cin >> id;
                    cin.ignore(); // Clear newline from buffer
                    cout << "Enter Medicine Name: ";
                    getline(cin, name);
                    cout << "Enter Quantity: ";
                    cin >> qty;
                    cout << "Enter Expiry Date (MM/YYYY): ";
                    cin >> exp;

                    MedicineBatch newBatch(id, name, qty, exp);
                    rack.push(newBatch);

                } else if (choice == 2) {
                    MedicineBatch dispensed = rack.pop();
                    cout << "Dispensed -> ";
                    dispensed.display();

                } else if (choice == 3) {
                    MedicineBatch topBatch = rack.peek();
                    topBatch.display(true); // Calls overloaded display(bool)

                } else if (choice == 4) {
                    rack.showAll();

                } else if (choice == 5) {
                    cout << "Exiting system..." << endl;
                } else {
                    cout << "Invalid choice. Try again." << endl;
                }
            } catch (const exception& e) {
                cout << "\n[ERROR]: " << e.what() << endl;
            }

        } while (choice != 5);

    } catch (const exception& e) {
        cout << "\n[FATAL ERROR]: " << e.what() << endl;
    }

    return 0;
}
