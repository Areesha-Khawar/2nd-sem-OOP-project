# MediCore Hospital Management System

## GitHub Repository
https://github.com/YOUR_USERNAME/YOUR_REPO_NAME

---

## How to Run

This project was built and tested in Visual Studio 2022 on Windows with SFML 2.6 already configured in the project settings.

To run it:

1. Open the `.sln` file in Visual Studio.
2. Make sure all the `.txt` data files are in the same folder as the `.exe` (or in the project root if running from the IDE).
3. Press F5 to build and run.

If SFML is not set up on your machine, you will need to link it first. The SFML version used is 2.6 for Visual Studio 2022.

---

## Login Credentials

| Role    | ID  | Password  |
|---------|-----|-----------|
| Admin   | 1   | Admin@123 |
| Doctor  | 101 | Doc!786   |
| Doctor  | 102 | doc456    |
| Patient | 501 | (check patient.txt) |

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
- **Appointment** - has == overloaded to check if two appointments conflict (same doctor same date same time and neither is cancelled), also has <<
- **Bill** - stores billing info for an appointment
- **Prescription** - stores medicines and notes written by a doctor
- **Storage\<T\>** - a template class that stores objects in a dynamic array, has add, remove, findById, getAll and size functions. No vectors used anywhere.
- **FileHandler** - handles all file reading and writing
- **Validator** - handles all input validation like dates, contact numbers, passwords etc.
- **HospitalException** - base exception class with a char message array
- **FileNotFoundException** - thrown if a file cant be opened
- **InsufficientFundsException** - thrown if patient doesnt have enough balance
- **InvalidInputException** - thrown for bad input
- **SlotUnavailableException** - thrown if a time slot is already booked
