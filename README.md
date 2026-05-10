# MediCore Hospital Management System

## GitHub Repository
https://github.com/Areesha-Khawar/2nd-sem-OOP-project

---

## How to Compile and Run
 
### What you need
- Visual Studio 2022
- SFML 2.6 for Visual Studio
### Step 1 — Download SFML
 
Go to https://www.sfml-dev.org/download.php and download **SFML 2.6.2 - Visual C++ 17 (2022) - 64-bit**. Extract the zip somewhere easy to find, for example `C:\SFML`.
 
### Step 2 — Create the project
 
Open Visual Studio 2022 and create a new **Empty C++ Project**. Then right-click the project in Solution Explorer and add all the `.h` and `.cpp` files.
 
### Step 3 — Link SFML
 
Right-click the project → **Properties**. Make sure Configuration is set to **All Configurations** and Platform to **x64**.
 
**C/C++ → Additional Include Directories**
```
C:\SFML\include
```
 
**Linker → Additional Library Directories**
```
C:\SFML\lib
```
 
**Linker → Input → Additional Dependencies** — add these lines:
 
For Debug:
```
sfml-graphics-d.lib
sfml-window-d.lib
sfml-system-d.lib
```
 
For Release:
```
sfml-graphics.lib
sfml-window.lib
sfml-system.lib
```
 
### Step 4 — Copy the DLL files
 
Go to `C:\SFML\bin` and copy these files into the same folder as your `.exe` (usually `x64\Debug\`):
 
```
sfml-graphics-2.dll
sfml-window-2.dll
sfml-system-2.dll
sfml-graphics-d-2.dll
sfml-window-d-2.dll
sfml-system-d-2.dll
```
 
### Step 5 — Copy the data files
 
Make sure all the `.txt` files are in the same folder as the `.exe`:
 
```
patient.txt, doctor.txt, admin.txt, appointments.txt,
bills.txt, prescriptions.txt, security_log.txt
```
 
### Step 6 — Run
 
Press **F5** to build and run.
 
---

## Sample Login Credentials

- Log in the system first as one of the three user roles.
- For this you may use the following sample credentials are :
  
| Role    | ID  | Password  |
|---------|-----|-----------|
| Admin   | 1   | Admin@123 |
| Doctor  | 101 | Doc!786   |
| Doctor  | 102 | doc456    |
| Patient | 501 | Ali$9900  |

---

## What each user can do

**Patient:**
- Book an appointment by searching for a doctor by specialization
- Cancel a pending appointment and get a refund
- View all their appointments
- View their medical records / prescriptions
- View and pay their bills
- Top up their balance

**Doctor:**
- View today's appointments
- Mark appointments as complete or no-show
- Write a prescription for a completed appointment
- View a patient's medical history

**Admin:**
- Add or remove a doctor
- View all patients, doctors and appointments
- View unpaid bills
- Discharge a patient
- View the security log
- Generate a daily report

---

## Data Files

All data is stored in .txt files in the project folder. Do not delete them or the program will not load any data.

```
patient.txt       ->  patient_id,name,age,gender,contact,password,balance
doctor.txt        ->  doctor_id,name,specialization,contact,password,fee
admin.txt         ->  admin_id,name,password
appointments.txt  ->  appointment_id,patient_id,doctor_id,date,time_slot,status
bills.txt         ->  bill_id,patient_id,appointment_id,amount,status,date
prescriptions.txt ->  prescription_id,appointment_id,patient_id,doctor_id,date,medicines,notes
security_log.txt  ->  timestamp,role,id,result
discharged.txt    ->  created automatically when a patient is discharged
```

---

## Classes

- **Person** - abstract base class, Patient Doctor and Admin inherit from it
- **Patient** - has operators overloaded: += and -= for balance, == to compare by ID, << for output
- **Doctor** - has == and << overloaded
- **Admin** - the admin user
- **Appointment** - has == overloaded to check if two appointments conflict (i.e same doctor, same date, same time and neither is cancelled), also has <<
- **Bill** - stores billing info for an appointment
- **Prescription** - stores medicines and notes written by a doctor
- **Storage\<T\>** - a template class that stores objects in a dynamic array, has add, remove, findById, getAll and size functions.
- **FileHandler** - handles all file reading and writing
- **Validator** - handles all input validation like dates, contact numbers, passwords etc.
- **HospitalException** - base exception class with a char message array
- **FileNotFoundException** - thrown if a file cant be opened
- **InsufficientFundsException** - thrown if patient doesnt have enough balance
- **InvalidInputException** - thrown for invalid input
- **SlotUnavailableException** - thrown if a time slot is already booked
