# 💊 Pharmacy Management System

## 📌 Project Description

The Pharmacy Management System is designed to help a pharmacy efficiently manage its medicine stock and track daily sales. The system allows salespersons to handle prescriptions, manage inventory, and assists management in monitoring stock and sales data.

## 🎯 Objectives

* Maintain accurate medicine inventory
* Track stock levels and availability
* Assist in locating medicines using bin numbers
* Generate alerts for low stock and expiry

---

## 🧩 Modules

### 🔐 Authentication Module (Planned)

* User login system for salesperson and management

### 💊 Inventory Management (Implemented)

* Add new medicines
* View available medicines
* Update stock quantity
* Store bin locations
* Generate low stock alerts

### 🧾 Sales & Billing (Planned)

* Input medicines from prescription
* Generate invoice
* Automatically update stock

### 📊 Reports & Analytics (Planned)

* Daily / Weekly / Monthly / Annual sales tracking

### ⚠️ Alerts System (Partially Implemented)

* Low stock alerts
* Expiry alerts (planned)

---

## 🎯 Features Implemented

* ➕ Add medicines
* 📋 View medicine inventory
* 🔄 Update stock
* ⚠️ Low stock alerts

---

## 🧠 Concepts Used

* Structures (`struct`)
* File Handling (`fopen`, `fprintf`, `fscanf`)
* Modular Programming (multiple source files)
* Menu-driven program design
* Basic Data Structures

---

## 📁 Project Structure

```
PHARMACY-SDP/
│
├── src/
│   ├── main.c
│   ├── inventory.c
│   ├── inventory.h
│
├── data/
│   └── medicines.txt
│
└── README.md
```

---

## ⚙️ How to Run

1. Open terminal in project folder

2. Compile the program

```
gcc src\main.c src\inventory.c -o pharmacy
```

3. Run the program

```
.\pharmacy.exe
```

---

## 🧪 Sample Workflow

1. Add Medicine
2. View Medicines
3. Update Stock
4. Check Alerts

---

## ⚠️ Notes

* Ensure `data/medicines.txt` file exists
* Designed for Windows using GCC compiler
* Other modules are planned for future implementation

---

## 👥 Team Members

* Priyadharshni S
* Rachel Jacob
* Priya V

---

## 🚀 Future Enhancements

* User authentication system
* Prescription-based billing
* Expiry date alerts
* Advanced reporting system
* GUI interface

---

## 📌 Conclusion

This project demonstrates a basic Pharmacy Management System using C and DSA concepts. It provides a foundation for building a complete real-world application with multiple integrated modules.
