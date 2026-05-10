#pragma once
#include <iostream>
#include "FileHandler.h"
#include "Validator.h"
#include "HospitalException.h"
#include <ctime>
using namespace std;

class Hospital
{
    Storage<Patient> patients;
    Storage<Doctor> doctors;
    Storage<Admin> admins;
    Storage<Appointment> appointments;
    Storage<Bill> bills;
    Storage<Prescription> prescriptions;

public:
    Hospital();
    void LoadFiles();
    void displayMainMenu();

    template <class T>
    T* loginUser(Storage<T>& storage, string role);

    void runHospital();
    void bookAppointment(Patient& patient, Storage<Doctor>& doctors,
        Storage<Appointment>& appointments, Storage<Bill>& bills);
    void viewAppointments(Patient& patient, Storage<Appointment>& appointments);
    void viewBills(Patient& patient, Storage<Bill>& bills);
    void topUpBalance(Patient& patient, Storage<Patient>& patients);
    void viewPrescriptions(Patient& patient, Storage<Prescription>& prescriptions);
    void payBill(Patient& patient, Storage<Patient>& patients, Storage<Bill>& bills);
    void cancelAppointment(Patient& patient, Storage<Patient>& patients,
        Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Doctor>& doctors);

    void viewTodayAppointments(Doctor& doctor, Storage<Appointment>& appointments);
    void markComplete(Doctor& doctor, Storage<Appointment>& appointments);
    void markNoShow(Doctor& doctor, Storage<Appointment>& appointments, Storage<Bill>& bills);
    void writePrescription(Doctor& doctor, Storage<Prescription>& prescriptions, Storage<Appointment>& appointments);
    void viewPatientHistory(Doctor& doctor, Storage<Appointment>& appointments, Storage<Patient>& patients,
        Storage<Prescription>& prescriptions);

    void addDoctor(Storage<Doctor>& doctors);
    void removeDoctor(Storage<Doctor>& doctors, Storage<Appointment>& appointments);
    void viewAllPatients(Storage<Patient>& patients, Storage<Bill>& bills);
    void viewAllDoctors(Storage<Doctor>& doctors);
    void viewAllAppointments(Storage<Appointment>& appointments, Storage<Patient>& patients, Storage<Doctor>& doctors);
    void viewAllBills(Storage<Bill>& bills);
    void dischargePatient(Storage<Patient>& patients, Storage<Appointment>& appointments,
        Storage<Bill>& bills, Storage<Prescription>& prescriptions);
    void generateDailyReport( Storage<Appointment>& appointments, Storage<Bill>& bills,
        Storage<Patient>& patients, Storage<Doctor>& doctors);
    void viewSecurityLog();
};

