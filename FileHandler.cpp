#include "FileHandler.h"
#include <ctime>
#include <iostream>
#include "HospitalException.h"

void FileHandler::loadPatients(Storage<Patient>& s) {

    ifstream file("patient.txt");

    if (!file)
        throw("Patient file not opened error");

    int id, age;
    char gender;
    string name, contact, password;
    float balance;

    while (file >> id) {

        Patient p;
        file.ignore();

        getline(file, name, ',');
       
        file >> age;
        file.ignore();
        file >> gender;
        file.ignore();
        
        getline(file, contact, ',');
        getline(file, password, ',');

        file >> balance;

        cout << id << " " << name << " " << age << " " << gender << " " << contact << " " << password << " " << balance << endl;
        p.setData(id, name, age, gender, contact, password, balance);

        s.add(p);
    }

    file.close();
}
void FileHandler::loadDoctors(Storage<Doctor>& s)
{
    ifstream file("doctor.txt");

    if (!file)
        throw FileNotFoundException("Doctor file not opened error");

    int id;
    string name, contact, password,spec;
    float fee;

    while (file >> id) {

        Doctor d;
        file.ignore();

        getline(file, name, ',');
        getline(file, spec, ',');
        getline(file, contact, ',');
        getline(file, password, ',');
        file >> fee;

        d.setData(id, name, spec, contact, password, fee);

        s.add(d);
    }

    file.close();
}
void FileHandler::loadAdmins(Storage<Admin>& s)
{
    ifstream file("admin.txt");

    if (!file)
        throw FileNotFoundException("Admin file not opened error");

    int id;
    string name, password ;

    while (file >> id) {

        Admin a;
        file.ignore();
        getline(file, name, ',');
        getline(file, password);
      
        a.setData(id, name, password);

        s.add(a);
    }

    file.close();
}
void FileHandler::loadAppointments(Storage<Appointment>& s)
{
    ifstream file("appointments.txt");

    if (!file)
        throw FileNotFoundException("Appointments file not opened error");

    int app_id, p_id, d_id;
    string date, time, status;

    while (file >> app_id) {

        Appointment app;
        file.ignore();
        file >> p_id;
        file.ignore();
        file >> d_id;
        file.ignore();
        getline(file, date, ',');
        getline(file, time, ',');
        getline(file, status);

        app.setData(app_id , p_id , d_id , date , time , status);

        s.add(app);
    }

    file.close();
}
void FileHandler::loadBills(Storage<Bill>& s)
{
    ifstream file("bills.txt");

    if (!file)
        throw FileNotFoundException("Bills file not opened error");

    int b_id, p_id, app_id;
    string date, status;
    float amount;

    while (file >> b_id) {

        Bill b;
        file.ignore();
        file >> p_id;
        file.ignore();
        file >> app_id;
        file.ignore();
        file >> amount;
        file.ignore();
        getline(file, status, ',');
        getline(file, date);

        b.setData(b_id, p_id, app_id, amount, status, date);
        s.add(b);
    }

    file.close();
}
void FileHandler::loadPrescriptions(Storage<Prescription>& s)
{
    ifstream file("prescriptions.txt");

    if (!file)
        throw FileNotFoundException("Prescriptions file not opened error");

    int presc_id, app_id, p_id, d_id;
    string date, medicine, notes;

    while (file >> presc_id) {

        Prescription p;
        file.ignore();
        file >> app_id;
        file.ignore();
        file >> p_id;
        file.ignore();
        file >> d_id;
        file.ignore();
        getline(file, date, ',');
        getline(file, medicine, ',');
        getline(file, notes, ',');

        p.setData(presc_id, app_id, p_id, d_id, date, medicine, notes);
        s.add(p);
    }

    file.close();
}


void FileHandler::saveAppointment(Appointment a) 
{
    ofstream file("appointments.txt", ios::app);

    file << a.getId() << "," << a.getPatientId() << "," << a.getDoctorId() << ",";
    file << a.getDate() << "," << a.getTimeSlot() << "," << a.getStatus() << endl;

}
void FileHandler::saveBill(Bill b) 
{
    ofstream file("bills.txt", ios::app);
    file << b.getId() << "," << b.getPatientId() << "," << b.getAppointmentId() << ",";
    file << b.getAmount() << "," << b.getStatus() << "," << b.getDate() << endl;

}
void FileHandler::savePrescription(Prescription p) 
{
    ofstream file("prescriptions.txt", ios::app);
    file << p.getId() << "," << p.getAppointmentId() << "," << p.getPatientId() << "," ;
    file << p.getDoctorId() << "," << p.getDate() << "," << p.getMedicine() << "," << p.getNotes() << endl;

}
void FileHandler::saveDoctor(Doctor d) 
{
    ofstream file("doctor.txt", ios::app);
    file << d.getId() << "," << d.getName() << "," << d.getSpecialization() << ",";
    file << d.getContact() << "," << d.getPassword() << "," << d.getFee() << endl;

    file.close();
}
void FileHandler::savePatient(Patient p)
{
    ofstream file("patient.txt", ios::app);
    file << p.getId() << "," << p.getName() << "," << p.getAge() << "," <<p.getGender() << ",";
    file << p.getContact() << "," << p.getPassword() << "," << p.getBalance() << endl;
    file.close();
}

void FileHandler::updatePatients(Storage<Patient>& s) 
{
    ofstream file("patient.txt");

    //patient_id,name,age,gender,contact,password,balance
    for (int i = 0; i < s.size(); i++)
    {
        file << s[i]->getId() << "," << s[i]->getName() << "," << s[i]->getAge() << "," << s[i]->getGender() << ",";
        file << s[i]->getContact() << "," << s[i]->getPassword() << "," << s[i]->getBalance() << endl;
    }
    file.close();
}
void FileHandler::updateDoctors(Storage<Doctor>& s)
{
    ofstream file("doctor.txt");

    //doctor_id, name, specialization, contact, password, fee
    for (int i = 0; i < s.size(); i++)
    {
        file << s[i]->getId() << "," << s[i]->getName() << "," << s[i]->getSpecialization() << ",";
        file << s[i]->getContact() << "," << s[i]->getPassword() << "," << s[i]->getFee() << endl;
    }
    file.close();
}
void FileHandler::updateAdmins(Storage<Doctor>& s)
{
    ofstream file("admin.txt");

    // admin_id,name,password
    for (int i = 0; i < s.size(); i++)
    {
        file << s[i]->getId() << "," << s[i]->getName() << "," << s[i]->getPassword() << endl;
    }
    file.close();
}
void FileHandler::updateAppointments(Storage<Appointment>& s) 
{
    ofstream file("appointments.txt");

    //appointment_id,patient_id,doctor_id,date,time_slot,status
    for (int i = 0; i < s.size(); i++)
    {
        file << s[i]->getId() << "," << s[i]->getPatientId() << "," << s[i]->getDoctorId() << ",";
        file << s[i]->getDate() << "," << s[i]->getTimeSlot() << "," << s[i]->getStatus() << endl;
    }
    file.close();
}
void FileHandler::updateBills(Storage<Bill>& s) {
    ofstream file("bills.txt");

    //bill_id,patient_id,appointment_id,amount,status,date
    for (int i = 0; i < s.size(); i++)
    {
        file << s[i]->getId() << "," << s[i]->getPatientId() << "," << s[i]->getAppointmentId() << ",";
        file << s[i]->getAmount() << "," << s[i]->getStatus() << "," << s[i]->getDate() << endl;
    }
    file.close();
}
void FileHandler::updatePrescriptions(Storage<Prescription>& s) {
    ofstream file("prescriptions.txt");

    //prescription_id,appointment_id,patient_id,doctor_id,date,medicines,notes
    for (int i = 0; i < s.size(); i++)
    {
        file << s[i]->getId() << "," << s[i]->getAppointmentId() << "," << s[i]->getPatientId() << "," << s[i]->getDoctorId() << ",";
        file << s[i]->getDate() << "," << s[i]->getMedicine() << "," << s[i]->getNotes() << endl;
    }
    file.close();
}


void FileHandler::logSecurity(string role, int id, string result) {
    ofstream file("security_log.txt", ios::app);


    time_t now = time(0);
    tm t; // Create a struct, not a pointer
    localtime_s(&t, &now); // Populates the struct 't'

    file << t.tm_mday << "-"
        << 1 + t.tm_mon << "-"
        << 1900 + t.tm_year << " "
        << t.tm_hour << ":"
        << t.tm_min << ":"
        << t.tm_sec << ","
        << role << "," << id << "," << result << endl;
    file.close();
}
