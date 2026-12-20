# 🏥 Hospital Management System

A console-based **Hospital Management System** built in **C++** using Object-Oriented Programming (OOP) concepts. This project was developed as an OOP semester project by **Mubeen Ahmad Raza**, BS Software Engineering (3rd semester).

The system manages patients, doctors, and appointments through a simple menu-driven interface.

## ✨ Features

### 👤 Patient Management
- Add new patients
- Search patients by ID
- Update patient records
- Delete patient records
- Display all patients

### 🩺 Doctor Management
- Add new doctors
- Search doctors by ID
- Update doctor records
- Delete doctor records
- Display all doctors

### 📅 Appointment Management
- Create appointments linking a patient with a doctor
- Search appointments by ID
- Cancel appointments
- Display all appointments

### 📋 Records
- View patients, doctors, appointments, or all records together

## 🧠 OOP Concepts Used

- **Classes & Objects** — `Person`, `Patient`, `Doctor`, `Appointment`, `Hospital`
- **Inheritance** — `Patient` and `Doctor` inherit from the base class `Person`
- **Encapsulation** — private data members with public member functions
- **Polymorphism** — pure virtual `display()` function overridden in derived classes
- **Abstraction** — `Person` is an abstract base class; menu-driven interface hides internal implementation
- **Arrays of objects** — records stored and managed through the `Hospital` class
- **Input helpers** — reusable numeric and text input functions

## 🛠️ Built With

- C++ (C++17)

## 🚀 How to Run

1. Clone this repository:
   ```bash
   git clone https://github.com/mubeenahmadraza/hospital-management-system.git
   cd hospital-management-system
   ```
2. Compile the program:
   ```bash
   g++ -std=c++17 main.cpp -o hospital
   ```
3. Run it:
   ```bash
   ./hospital
   ```
   On Windows, run `hospital.exe` instead.

## 📂 Project Structure

```
hospital-management-system/
├── main.cpp                                      # Complete source code
├── Hospital-Management-System-Documentation.pdf  # Project documentation
├── Hospital-Management-System-Presentation.pptx  # Presentation slides
└── README.md
```

## 🔮 Future Improvements

- Save records to files so data persists between runs
- Add billing and pharmacy modules
- Add login system for admin/staff
- Build a graphical user interface (GUI)

## 👤 Author

**Mubeen Ahmad Raza**
BS Software Engineering (3rd semester)
GitHub: [@mubeenahmadraza](https://github.com/mubeenahmadraza)
