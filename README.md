# 🏦 BankCore - Bank Management System

<p align="center">
  <img src="https://img.shields.io/badge/Language-C++-blue?style=for-the-badge&logo=c%2B%2B" alt="C++">
  <img src="https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows" alt="Windows">
  <img src="https://img.shields.io/badge/IDE-Visual%20Studio-5C2D91?style=for-the-badge&logo=visual-studio" alt="Visual Studio">
</p>

## 📝 Description

A comprehensive console-based Bank Management System built with **Object-Oriented Programming (OOP)** principles in C++. This project demonstrates proper use of inheritance, polymorphism, interfaces, and encapsulation.

## ✨ Features

### 👤 User Management
- User authentication with login/password
- Permission-based access control
- Login history tracking
- User CRUD operations (Create, Read, Update, Delete)

### 💳 Client Management
- Add, update, delete, and search clients
- View all clients list
- Account number-based identification

### 💰 Transactions
- **Deposit**: Add funds to client accounts
- **Withdraw**: Withdraw funds with balance validation
- **Transfer**: Transfer money between accounts with logging
- **Total Balances**: View cumulative balance of all clients

### 💱 Currency Exchange
- View currencies list
- Find currency by code or country
- Currency calculator
- Update currency exchange rates

## 🏗️ Architecture

```
BankSystem/
├── BankSystem.Console/
│   ├── BankSystem.Console.cpp      # Entry point
│   │
│   ├── # Core Classes
│   ├── clsPerson.h                 # Base class for persons
│   ├── clsBankClient.h             # Bank client entity
│   ├── clsUser.h                   # System user entity
│   ├── clsCurrency.h               # Currency entity
│   │
│   ├── # Utility Classes
│   ├── clsString.h                 # String manipulation utilities
│   ├── clsDate.h                   # Date handling utilities
│   ├── clsUtil.h                   # General utilities
│   ├── clsInputValidate.h          # Input validation utilities
│   │
│   ├── # Screen Classes (UI Layer)
│   ├── clsScreen.h                 # Base screen class
│   ├── clsMainScreen.h             # Main menu screen
│   ├── clsLoginScreen.h            # Login screen
│   ├── clsTransactionsScreen.h     # Transactions menu
│   └── ... (other screen classes)
│   │
│   └── # Interface
│       └── InterfaceCommunication.h # Communication interface
│
└── BankSystem.slnx                  # Solution file
```

## 🎯 OOP Concepts Demonstrated

| Concept | Implementation |
|---------|----------------|
| **Inheritance** | `clsBankClient` and `clsUser` inherit from `clsPerson` |
| **Polymorphism** | Virtual methods in `InterfaceCommunication` |
| **Encapsulation** | Private members with public getters/setters |
| **Abstraction** | Screen classes abstract UI complexity |
| **Interfaces** | `InterfaceCommunication` for communication methods |

## 🔐 User Permissions

| Permission | Code | Access Rights |
|------------|------|---------------|
| All Access | `-1` | Full system access |
| Show Clients | `1` | View clients list |
| Add Clients | `2` | Add new clients |
| Delete Clients | `4` | Delete clients |
| Update Clients | `8` | Update client info |
| Find Clients | `16` | Search clients |
| Transactions | `32` | Access transactions |
| Manage Users | `64` | User management |
| Login Register | `128` | View login history |
| Currency Exchange | `256` | Currency operations |

## 🚀 Getting Started

### Prerequisites
- Windows OS
- Visual Studio 2019 or later
- C++17 or later

### Building the Project

1. Clone the repository:
```bash
git clone https://github.com/Abduljalil-Al-Azazi/BankCore.git
```

2. Open `BankSystem.slnx` in Visual Studio

3. Build the solution (Ctrl + Shift + B)

4. Run the project (F5)

### Default Login Credentials

> ⚠️ **Note**: These are sample credentials. The actual data files are not included in the repository for security reasons.

Create a `Users.txt` file in the `BankSystem.Console` folder with your own users.

## 📊 Data Files Structure

The system uses text files for data storage:

### Users.txt
```
FirstName#//#LastName#//#Email#//#Phone#//#Username#//#Password#//#Permissions
```

### Clients.txt
```
FirstName#//#LastName#//#Email#//#Phone#//#AccountNumber#//#PinCode#//#Balance
```

## 📸 Screenshots

<details>
<summary>Click to view screenshots</summary>

### Login Screen
```
===========================================
                 Login Screen
===========================================
Please Enter Username? 
Please Enter Password? 
```

### Main Menu
```
===========================================
              Main Menu
===========================================
        [1] Show Client List.
        [2] Add New Client.
        [3] Delete Client.
        [4] Update Client Info.
        [5] Find Client.
        [6] Transactions.
        [7] Manage Users.
        [8] Login Register.
        [9] Currency Exchange.
        [10] Logout.
===========================================
```

</details>

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

## 📜 License

This project is open source and available under the [MIT License](LICENSE).

## 👨‍💻 Author

**Abduljalil Al-Azazi**

[![LinkedIn](https://img.shields.io/badge/LinkedIn-0077B5?style=flat&logo=linkedin&logoColor=white)](https://linkedin.com/in/abduljalil-al-azazi)
[![GitHub](https://img.shields.io/badge/GitHub-100000?style=flat&logo=github&logoColor=white)](https://github.com/Abduljalil-Al-Azazi)
[![Email](https://img.shields.io/badge/Email-D14836?style=flat&logo=gmail&logoColor=white)](mailto:abduljalil.alazazi@gmail.com)

---

<p align="center">
  Made with ❤️ as part of the OOP Course
</p>
