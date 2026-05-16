# 🏦 Premium Bank Management System

## 📖 Project Overview
The **Premium Bank Management System** is a robust, console-based C++ application designed to simulate real-world banking operations. It is built using core Object-Oriented Programming (OOP) principles to provide a secure and efficient way to manage customer accounts, transactions, and administrative tasks.

The primary purpose of this project is to provide a reliable system for tracking bank accounts, performing transactions (such as deposits, withdrawals, and transfers), and managing financial records through file-based persistency. By automating routine operations and separating user privileges (Admin vs. General usage), the system solves the problem of manual record-keeping and ensures data consistency across sessions.

This project is highly useful as it demonstrates a practical application of C++ concepts such as inheritance, polymorphism, memory management (using smart pointers), and file input/output (I/O). It serves as a comprehensive system for anyone looking to understand backend logic and state management in desktop applications.

## ✨ Features
The system provides a clear distinction between **Admin Tools** (requiring authentication) and **General Tools**.

### Admin Operations (Protected by Authentication)
- **Authentication System:** Hardcoded secure access (`admin` / `admin123`) required for sensitive actions.
- **Create Account:** Open new Savings or Current accounts with specific parameters like interest rates or overdraft limits.
- **Delete Account:** Securely remove an account from the system after confirmation.
- **Show All Accounts:** View an organized table containing all accounts, details, and current balances.
- **Generate Reports & Statistics:** Generate a financial summary, including the total money in the bank, average account balance, and identification of accounts with the highest/lowest balances.
- **Apply System Interest:** Automatically apply calculated interest to all active Savings accounts simultaneously.

### General Customer Operations
- **Deposit & Withdraw Money:** Securely add or remove funds with validation checks (e.g., preventing negative amounts or overdraft limit breaches).
- **Transfer Money:** Seamlessly transfer funds between accounts, maintaining a detailed transaction history on both sides.
- **Search Account Details:** Find specific accounts by targeting exact Account Numbers or by performing partial string matches on Account Holder Names.
- **Transaction History:** View chronological logs for any account, including transaction type, amount, and the resulting balance.
- **Update Account Name:** Modify the account holder's registered name.
- **Sort Accounts:** Interactively organize the displayed list of accounts by Balance (Descending), Name (Alphabetical), or Account Number.

## 💻 Technologies Used
- **Language:** C++ (C++14/C++17) - The core programming language used to build the entire system.
- **Standard Template Library (STL):**
  - `<vector>`: For dynamic storage and management of bank accounts and transaction logs.
  - `<string>`: For robust text handling (names, transaction types).
  - `<memory>`: For safe memory management using `std::unique_ptr` to avoid memory leaks.
  - `<algorithm>`: For sorting (`std::sort`) and searching (`std::transform`) functionalities.
- **File I/O (`<fstream>`):** Used to continuously persist and retrieve account and transaction states from a text file database.

## 📂 Project Structure
```text
bank_system/
│
├── bank_system.cpp   # Core application logic, including classes and the main operational loop.
├── accounts.txt      # The text-based database file used for saving/loading account and transaction data.
├── bank_system.exe   # The compiled executable of the banking system (Windows).
└── README.md         # Documentation for the project.
```

## ⚙️ How It Works
The system follows a continuous interactive command-loop architecture:
1. **Bootstrapping:** Upon starting, the `BankManagement` class opens `accounts.txt`. It dynamically recreates objects (`SavingsAccount` or `CurrentAccount`) and their associated transaction logs using polymorphism.
2. **Interaction Layer:** The user is presented with a text-based menu displaying all available functions. Input is rigorously scrubbed using isolated utility functions (`readInt`, `readDouble`, `readString`) designed to prevent system crashes on invalid data.
3. **Transaction Execution:** Whenever a change is made (e.g., a withdrawal or name change), the operation validates the input against business rules.
4. **Data Persistency:** Immediately following any state transformation (successful deposit, creation, deletion), the system calls `saveData()`, serializing all objects back into `accounts.txt`.

## 🚀 Installation and Setup

### Prerequisites
- A C++ Compiler (e.g., GCC/MinGW, Clang, or MSVC)
- A terminal or IDE (such as VS Code, Visual Studio, or CLion)

### Steps to Run Locally
1. **Clone the repository or download the source code:**
   Ensure you have the `bank_system.cpp` file on your local machine.

2. **Open your terminal or command prompt.**

3. **Navigate to the project directory:**
   ```bash
   cd path/to/bank_system
   ```

4. **Compile the program:**
   Using G++:
   ```bash
   g++ -o bank_system bank_system.cpp
   ```

5. **Run the executable:**
   - **Windows:**
     ```bash
     bank_system.exe
     ```
   - **Linux/Mac:**
     ```bash
     ./bank_system
     ```
 *(Note: If `accounts.txt` does not exist, the program will automatically generate it upon your first account creation.)*

## 🎮 Usage
Once the program starts, simply enter the number corresponding to the menu option you wish to use.

**Example: Creating a New Account (Requires Admin)**
1. Enter `1` to select "Create New Account (Admin)".
2. Provide the admin credentials (`admin` / `admin123`).
3. Follow the sequence: input a unique Account Number, your Name, and Initial Balance.
4. Select `1` for Savings Account and provide an Interest Rate.
5. The system saves the account and returns you to the main menu.

## 🗄️ Database / Backend Logic
The bank uses a file-based serialization approach for its "database" (`accounts.txt`).
- **File Structure:** The data is stored plainly but methodically. Each record begins with a type identifier (`0` for Savings, `1` for Current). It follows up with basic parameters (Account Num, Name, Balance) and then derived parameters (Interest Rate or Overdraft Limit).
- **Transaction History:** Specifically, each account saves the count of its transactions, followed by the specific `type`, `amount`, and `balanceAfter` of every transaction to ensure historical accuracy upon reload.

## 🧠 Key Concepts / Technical Details
- **Object-Oriented Programming (OOP):** Deep utilization of OOP paradigms. The `BankAccount` serves as an abstract base class with pure virtual functions (`getType`, `getTypeString`, `loadDerivedParams`, `saveDerivedParams`) and virtual functions (`withdraw`, `displayDetails`, `save`).
- **Polymorphism:** The `BankManagement` module stores multiple different account types inside a single `std::vector<std::unique_ptr<BankAccount>>`. It calls overridden methods cleanly without knowing the specific derived class at runtime.
- **Memory Management:** Raw pointers are avoided. Ownership of Account objects is strictly governed by `std::unique_ptr`, guaranteeing that memory is cleaned up correctly upon scope exit or deletion.
- **Robust Input Validation:** Standard `cin` input failures (like typing letters into an integer prompt) are caught and flushed continuously to stop infinite loops and system crashes.

## 🚧 Challenges and Solutions
- **Handling Invalid User Input:** Initially, entering strings when integers were expected broke `std::cin`. **Solution:** Implemented robust `readInt()` and `readDouble()` functions containing a `while(true)` loop that explicitly clears error flags (`cin.clear()`) and flushes trailing garbage (`cin.ignore()`).
- **Preserving Varied Data States:** Storing and loading different account types (Savings vs Current) from a single text file was tricky. **Solution:** Extracted `saveDerivedParams()` and `loadDerivedParams()` to specialized sub-classes, utilizing a numeric flag at the start of every read block to instantiate the correct smart pointer during deserialization.

## 🔮 Future Improvements
- **Database Integration:** Migrate from text file storage to a lightweight relational database like SQLite.
- **Cryptographic Security:** Hash and salt user/admin passwords instead of storing/checking them in plain text.
- **Multi-user Login:** Implement customer-specific logins with PIN codes, rather than a monolithic Admin vs. Generic split.
- **Graphical User Interface (GUI):** Build a Qt or ImGui-based interface to replace the console output.

## 🏁 Conclusion
The Premium Bank Management System stands as a well-rounded and deeply educational C++ project. It seamlessly connects fundamental algorithms with solid structural software design while addressing real-world edge cases like erroneous user input and session persistence. It serves as an excellent reference for backend C++ development and modern memory-safe programming techniques.
