#pragma once
#include <fstream>
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Storage.h"

class FileHandler {
public:
    static void loadPatients(Storage<Patient>&);
    static void loadDoctors(Storage<Doctor>&);
    static void loadAdmins(Storage<Admin>&);
    static void loadAppointments(Storage<Appointment>&);
    static void loadBills(Storage<Bill>&);
    static void loadPrescriptions(Storage<Prescription>&);

    static void saveAppointment(Appointment);
    static void saveBill(Bill);
    static void savePrescription(Prescription);
    static void saveDoctor(Doctor);
    static void savePatient(Patient);

    static void updatePatients(Storage<Patient>&);
    static void updateDoctors(Storage<Doctor>&);
    static void updateAdmins(Storage<Doctor>&);
    static void updateAppointments(Storage<Appointment>&);
    static void updateBills(Storage<Bill>&);
    static void updatePrescriptions(Storage<Prescription>&);

    static void logSecurity(string, int, string);
};
