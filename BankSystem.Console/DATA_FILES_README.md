# 📁 Sample Data Files

This folder should contain the following data files for the application to work:

## Required Files

### 1. Users.txt
```
FirstName#//#LastName#//#Email#//#Phone#//#Username#//#Password#//#Permissions
```

**Example:**
```
Admin#//#User#//#admin@bank.com#//#123456789#//#admin#//#admin123#//#-1
```

**Permissions Values:**
- `-1` = Full Access (All Permissions)
- `1` = Show Clients
- `2` = Add Clients
- `4` = Delete Clients
- `8` = Update Clients
- `16` = Find Clients
- `32` = Transactions
- `64` = Manage Users
- `128` = Login Register
- `256` = Currency Exchange

> You can combine permissions by adding values. For example: `1 + 2 + 4 = 7` gives Show, Add, and Delete permissions.

---

### 2. Clients.txt
```
FirstName#//#LastName#//#Email#//#Phone#//#AccountNumber#//#PinCode#//#Balance
```

**Example:**
```
Mohammed#//#Ahmed#//#m.ahmed@email.com#//#123456789#//#A001#//#1234#//#5000.000000
```

---

### 3. Currencies.txt

Contains currency exchange rates. Download updated rates or use the sample format:
```
Country#//#CurrencyCode#//#CurrencyName#//#Rate
```

**Example:**
```
United States#//#USD#//#US Dollar#//#1.000000
Egypt#//#EGP#//#Egyptian Pound#//#30.850000
Saudi Arabia#//#SAR#//#Saudi Riyal#//#3.750000
```

---

### 4. LoginRegister.txt & TransfersLog.txt

These files are created automatically by the system when users log in or make transfers.

---

## ⚠️ Security Note

The data files contain sensitive information. They are excluded from Git via `.gitignore`. 

**Never commit actual user data to version control!**

---

## 🚀 Quick Start

1. Create `Users.txt` with at least one admin user
2. Create `Clients.txt` (can be empty)
3. Create `Currencies.txt` with currency data
4. Run the application
