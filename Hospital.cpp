#include "Hospital.h"

//helper string functions
string getTodayDate()
{
    time_t now = time(0);

    tm t;

    localtime_s(&t, &now);

    char buffer[11];

    strftime(buffer, sizeof(buffer), "%d-%m-%Y", &t);

    return string(buffer);
}
bool toLowerCompare(string s1, string s2)
{
    int i = 0;
    char temp1;
    char temp2;
    for (; s1[i] != '\0' && s2[i] != '\0'; i++)
    {
        temp1 = s1[i];
        temp2 = s2[i];
        if (s1[i] >= 'A' && s1[i] <= 'Z')
        {
            temp1 += 32;
        }
        if (s2[i] >= 'A' && s2[i] <= 'Z')
        {
            temp2 += 32;
        }
        if (temp1 != temp2)
            return false;
    }
    return (s1[i] == s2[i]);
}


Hospital::Hospital()
{
    LoadFiles();
}

void Hospital::LoadFiles()
{
    FileHandler::loadPatients(patients);
    FileHandler::loadDoctors(doctors);
    FileHandler::loadAdmins(admins);
    FileHandler::loadAppointments(appointments);
    FileHandler::loadBills(bills);
    FileHandler::loadPrescriptions(prescriptions);

}

void Hospital::runHospital()
{
    displayMainMenu();
}

void Hospital::displayMainMenu()
{
    int choice = 0;
    int menu_choice = 0;

    while (choice != 4)
    {
        cout << "\n=== MEDICORE SYSTEM ===\n";
        cout << "1. Patient Login\n";
        cout << "2. Doctor Login\n";
        cout << "3. Admin Login\n";
        cout << "4. Exit\n";
        cout << "\nEnter Choice : ";
        cin >> choice;

        if (choice < 1 || choice>4)
            cout << "Incorrect Option Chosen" << endl;

        if (choice == 1)
        {
            Patient* p = loginUser(patients, "patient");
            cout << endl << endl;
            if (p)
                p->display();
            else
                break;
            do
            {
                cout << "\nEnter Choice : ";
                cin >> menu_choice;
                if (menu_choice == 1 && p)
                    bookAppointment(*p, doctors, appointments, bills);
                else if (menu_choice == 2 && p)
                    cancelAppointment(*p, patients, appointments, bills, doctors);
                else if (menu_choice == 3 && p)
                    viewAppointments(*p, appointments);
                else if (menu_choice == 4 && p)
                    viewPrescriptions(*p, prescriptions);
                else if (menu_choice == 5 && p)
                    viewBills(*p, bills);
                else if (menu_choice == 6 && p)
                    payBill(*p, patients, bills);
                else if (menu_choice == 7 && p)
                    topUpBalance(*p, patients);

                p->display();
            } while (menu_choice != 8);

            cout << "\nPatient logged out !" << endl << endl;
        }

        else if (choice == 2)
        {
            Doctor* d = loginUser(doctors, "doctor");
            cout << endl << endl;
            if (d)
                d->display();
            else
                break;
            do
            {
                cout << "\nEnter Choice : ";
                cin >> menu_choice;
                if (menu_choice == 1)
                    viewTodayAppointments(*d, appointments);
                else if (menu_choice == 2)
                    markComplete(*d, appointments);
                else if (menu_choice == 3)
                    markNoShow(*d, appointments, bills);
                else if (menu_choice == 4)
                    writePrescription(*d, prescriptions, appointments);
                else if (menu_choice == 5)
                    viewPatientHistory(*d, appointments, patients, prescriptions);
            } while (menu_choice != 6);

            cout << "\nDoctor logged out" << endl << endl;
        }

        else if (choice == 3)
        {
            Admin* a = loginUser(admins, "admin");
            cout << endl << endl;
            if (a)
                a->display();
            else
                break;
            do
            {
                cout << "\nEnter Choice : ";
                cin >> menu_choice;
                if (menu_choice == 1)
                    addDoctor(doctors);
                else if (menu_choice == 2)
                    removeDoctor(doctors, appointments);
                else if (menu_choice == 3)
                    viewAllPatients(patients, bills);
                else if (menu_choice == 4)
                    viewAllDoctors(doctors);
                else if (menu_choice == 5)
                    viewAllAppointments(appointments, patients, doctors);
                else if (menu_choice == 6)
                    viewAllBills(bills);
                else if (menu_choice == 7)
                    dischargePatient(patients, appointments, bills, prescriptions);
                else if (menu_choice == 8)
                    viewSecurityLog();
                else if (menu_choice == 9)
                    generateDailyReport(appointments, bills, patients, doctors);


            } while (menu_choice != 10);
        }
        
    }
}

template <class T>
T* Hospital::loginUser(Storage<T>& storage, string role) {

    int attempts = 0;

    while (attempts < 3) {

        int id;
        string password;

        cout << "\nEnter ID: ";
        cin >> id;

        cout << "Enter Password: ";
        cin >> password;

        T* user = storage.findById(id);

        if (user && user->login(id, password)) {

            cout << "Login successful!\n";

            FileHandler::logSecurity(role, id, "SUCCESS");

            return user;
        }
        else {
            cout << "Invalid ID or password.\n";

            FileHandler::logSecurity(role, id, "FAILED");

            attempts++;
        }
    }

    cout << "Account locked. Contact admin.\n";

    return nullptr;
}

//---------------doctor---------------------------
void Hospital::viewTodayAppointments(Doctor& doctor, Storage<Appointment>& appointments)
{
    string today = getTodayDate();

    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment& a = appointments.getAll()[i];

        if (a.getDoctorId() == doctor.getId() && a.getDate() == today)
        {
            cout << a << endl;
        }
    }
}
void Hospital::markComplete(Doctor& doctor, Storage<Appointment>& appointments)
{
    int appId;
    bool done = false;
    string today = getTodayDate();
    cout << endl;

    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment& a = *appointments[i];

        if (a.getDoctorId() == doctor.getId() && a.getDate() == today && a.getStatus() == "pending")
        {
            cout << a << endl;
        }
    }
    cout << "\nEnter appointment ID : ";
    cin >> appId;

    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment& a = *appointments[i];

        if (a.getId() == appId && a.getDoctorId() == doctor.getId()
            && a.getDate() == today && a.getStatus() == "pending")
        {
            appointments[i]->setStatus("completed");
            done = true;
            break;
        }
    }
    if (done)
        cout << "\nAppointment marked as complete" << endl;
    else
        cout << "\nAppointment not found" << endl;

    FileHandler::updateAppointments(appointments);
}
void Hospital::markNoShow(Doctor& doctor, Storage<Appointment>& appointments, Storage<Bill>& bills)
{
    int appId;
    bool done = false;
    string today = getTodayDate();
    cout << endl;

    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment& a = *(appointments[i]);

        if (a.getDoctorId() == doctor.getId() && a.getDate() == today && a.getStatus() == "pending")
        {
            cout << a << endl;
        }
    }
    cout << "\nEnter appointment ID : ";
    cin >> appId;

    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment& a = *(appointments[i]);

        if (a.getId() == appId && a.getDoctorId() == doctor.getId()
            && a.getDate() == today && a.getStatus() == "pending")
        {
            appointments[i]->setStatus("no-show");
            done = true;
            break;
        }
    }
    for (int i = 0; i < bills.size(); i++)
    {
        Bill& b = *(bills[i]);

        if (b.getAppointmentId() == appId)
        {
            bills[i]->setStatus("cancelled");
            done = true;
            break;
        }
    }
    if (done)
        cout << "\nAppointment marked as no-show" << endl;
    else
        cout << "\nAppointment not found" << endl;

    FileHandler::updateBills(bills);
    FileHandler::updateAppointments(appointments);
}
void Hospital::writePrescription(Doctor& doctor, Storage<Prescription>& prescriptions, Storage<Appointment>& appointments)
{
    int appId, p_id;
    string meds, notes, date;
    bool found = false;

    cout << "Enter Appointment ID: ";
    cin >> appId;

    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment& a = *(appointments[i]);

        if (a.getId() == appId && a.getDoctorId() == doctor.getId() && a.getStatus() == "completed")
        {
            date = a.getDate();
            p_id = a.getPatientId();
            found = true;
        }
    }
    if (!found)
        return;

    found = false;
    for (int i = 0; i < prescriptions.size(); i++)
    {
        Prescription& p = *(prescriptions[i]);
        if (p.getAppointmentId() == appId)
        {
            cout << "Prescription already written for this appointment." << endl;
            return;
        }
    }
    cin.ignore();

    cout << "Enter Medicines: ";
    getline(cin, meds);

    cout << "Enter Notes: ";
    getline(cin, notes);

    int newId = prescriptions.size() + 1;

    Prescription p;
    p.setData(newId, appId, p_id, doctor.getId(), date, meds, notes);

    prescriptions.add(p);

    FileHandler::savePrescription(p);

    cout << "Prescription saved.\n";
}
void Hospital::viewPatientHistory(Doctor& doctor, Storage<Appointment>& appointments, Storage<Patient>& patients,
    Storage<Prescription>& prescriptions)
{
    int p_id;
    bool found = false;
    cout << "Enter Patient ID : ";
    cin >> p_id;
    for (int i = 0; i < patients.size(); i++)
    {
        if (patients[i]->getId() == p_id)
        {
            found = true;
            break;
        }
    }
    if (!found)
    {
        cout << "Patient does not exist." << endl;
        return;
    }
    found = false;
    for (int i = 0; i < appointments.size(); i++)
    {
        if (appointments[i]->getPatientId() == p_id && appointments[i]->getDoctorId() == doctor.getId()
            && appointments[i]->getStatus() == "completed")
        {
            found = true;
            break;
        }
    }
    if (!found)
    {
        cout << "Access Denied.You can only view records of your own patients." << endl;
        return;
    }
    cout << "\nMedical History:\n";

    for (int i = 0; i < prescriptions.size(); i++)
    {
        Prescription& p = *prescriptions[i];

        if (p.getPatientId() == p_id && p.getDoctorId() == doctor.getId())
        {
            cout << p << endl;
        }
    }
}

//------------admin--------------------------
void Hospital::addDoctor(Storage<Doctor>& doctors)
{
    int id;
    string name, spec, contact, pass;
    float fee;

    cout << "Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Specialization: ";
    cin >> spec;
    do
    {
        cout << "Contact: "; cin >> contact;
    } while (!(Validator::isValidContact(contact)));
    do
    {
        cout << "Password: "; cin >> pass;
    } while (!(Validator::isValidPassword(pass)));
    do
    {
        cout << "Fee: "; cin >> fee;
    } while (!(Validator::isPositive(fee)));

    id = doctors.size() + 1;

    Doctor d;
    d.setData(id, name, spec, contact, pass, fee);
    doctors.add(d);
    FileHandler::saveDoctor(d);

    cout << "Doctor added successfully.\n";

    /*do
    {
        cout << "ID: ";
        cin >> id;
    } while (!(Validator::isValidID(id)));
    */
}
void Hospital::removeDoctor(Storage<Doctor>& doctors, Storage<Appointment>& appointments) {
    // 🔹 Display doctors
    cout << "\n ID |   Name   | Specialization | Fee\n";

    for (int i = 0; i < doctors.size(); i++)
    {
        Doctor& d = *doctors[i];

        cout << d.getId() << " | " << d.getName() << " | "
            << d.getSpecialization() << " | " << d.getFee() << endl;
    }

    // 🔹 Input
    int id;
    cout << "\nEnter Doctor ID to remove: ";
    cin >> id;

    Doctor* doc = doctors.findById(id);

    if (!doc) {
        cout << "Doctor not found.\n";
        return;
    }

    // 🔹 STRICT CHECK (from appointments.txt logic)
    for (int i = 0; i < appointments.size(); i++) {

        if (appointments[i]->getDoctorId() == id &&
            appointments[i]->getStatus() == "pending")
        {

            cout << "Cannot remove doctor with pending appointments. "
                << "Cancel or reassign them first.\n";
            return;
        }
    }

    // 🔹 Remove from storage
    if (doctors.removeById(id))
    {
        FileHandler::updateDoctors(doctors);

        cout << "Doctor removed.\n";
    }
}
void Hospital::viewAllPatients(Storage<Patient>& patients, Storage<Bill>& bills)
{
    int unpaid = 0;
    if (patients.size() == 0)
    {
        cout << "No patients found" << endl;
        return;
    }

    cout << "ID   |   Name   | Age | Gender |    Contact    | Balance | Unpaid bills" << endl;

    for (int i = 0; i < patients.size(); i++)
    {
        cout << patients[i]->getId() << " | " << patients[i]->getName() << " | "
            << patients[i]->getAge() << " | " << patients[i]->getGender() << " | "
            << patients[i]->getContact() << " | " << patients[i]->getBalance() << " | ";

        for (int j = 0; j < bills.size(); j++)
            if (bills[j]->getPatientId() == patients[i]->getId() &&
                bills[j]->getStatus() == "unpaid") unpaid++;

        cout << unpaid << endl;

    }
}
void Hospital::viewAllDoctors(Storage<Doctor>& doctors)
{
    if (doctors.size() == 0)
    {
        cout << "No Doctors Found" << endl;
        return;
    }

    cout << "ID |   Name   | Specialization |  Fee  | Contact" << endl;
    for (int i = 0; i < doctors.size(); i++)
    {
        cout << *doctors[i] << " | " << doctors[i]->getContact() << endl;
    }
}
void Hospital::viewAllAppointments(Storage<Appointment>& appointments, Storage<Patient>& patients, Storage<Doctor>& doctors)
{
    if (appointments.size() == 0)
    {
        cout << "No appointments exist at the moment" << endl;
        return;
    }

    // 🔹 Manual sort (descending date)
    for (int i = 0; i < appointments.size(); i++)
    {
        for (int j = i + 1; j < appointments.size(); j++)
        {
            if (appointments[i]->getDate() <
                appointments[j]->getDate()) {

                Appointment temp = *appointments[i];
                *appointments[i] = *appointments[j];
                *appointments[j] = temp;
            }
        }
    }

    cout << "ID | Patient Name | Doctor Name |  Date  | Time Slot | Status." << endl;
    for (int i = 0; i < appointments.size(); i++)
    {
        cout << appointments[i]->getId() << " | ";

        for (int j = 0; j < patients.size(); j++)
            if (appointments[i]->getPatientId() == patients[j]->getId())
                cout << patients[j]->getName() << " | ";

        for (int j = 0; j < doctors.size(); j++)
            if (appointments[i]->getDoctorId() == doctors[j]->getId())
                cout << doctors[j]->getName() << " | ";

        cout << appointments[i]->getDate() << " | ";
        cout << appointments[i]->getTimeSlot() << " | ";
        cout << appointments[i]->getStatus() << endl;
    }
}
void Hospital::viewAllBills(Storage<Bill>& bills)
{
    if (bills.size() == 0)
    {
        cout << "No Bills exist at the moment" << endl;
        return;
    }

    for (int i = 0; i < bills.size(); i++) {
        cout << *(bills[i]) << endl;
    }
}
void Hospital::dischargePatient(Storage<Patient>& patients, Storage<Appointment>& appointments,
    Storage<Bill>& bills, Storage<Prescription>& prescriptions) {
    int patientId;

    cout << "Enter Patient ID: ";
    cin >> patientId;

    Patient* patient = patients.findById(patientId);

    if (!patient) {
        cout << "Patient not found.\n";
        return;
    }

    // 🔹 CHECK UNPAID BILLS
    for (int i = 0; i < bills.size(); i++) {
        if (bills.getAll()[i].getPatientId() == patientId &&
            bills.getAll()[i].getStatus() == "unpaid") {

            cout << "Cannot discharge patient with unpaid bills.\n";
            return;
        }
    }

    // 🔹 CHECK PENDING APPOINTMENTS
    for (int i = 0; i < appointments.size(); i++) {
        if (appointments.getAll()[i].getPatientId() == patientId &&
            appointments.getAll()[i].getStatus() == "pending") {

            cout << "Cannot discharge patient with pending appointments.\n";
            return;
        }
    }

    // 🔥 COPY TO discharged.txt (STRICT REQUIREMENT)
    ofstream out("discharged.txt", ios::app);

    if (!out) {
        cout << "Error opening discharged.txt\n";
        return;
    }

    // 🔹 Patient row
    out << patient->toCSV() << endl;

    // 🔹 Appointments
    for (int i = 0; i < appointments.size(); i++) {
        if (appointments.getAll()[i].getPatientId() == patientId) {
            out << appointments.getAll()[i].toCSV() << endl;
        }
    }

    // 🔹 Prescriptions
    for (int i = 0; i < prescriptions.size(); i++) {
        if (prescriptions.getAll()[i].getPatientId() == patientId) {
            out << prescriptions.getAll()[i].toCSV() << endl;
        }
    }

    // 🔹 Bills
    for (int i = 0; i < bills.size(); i++) {
        if (bills.getAll()[i].getPatientId() == patientId) {
            out << bills.getAll()[i].toCSV() << endl;
        }
    }

    out.close();

    // 🔥 DELETE FROM ALL STORAGE

    // Remove patient
    patients.removeById(patientId);

    // Remove appointments
    for (int i = 0; i < appointments.size();) {
        if (appointments.getAll()[i].getPatientId() == patientId) {
            appointments.removeById(appointments.getAll()[i].getId());
        }
        else {
            i++;
        }
    }

    // Remove bills
    for (int i = 0; i < bills.size();) {
        if (bills.getAll()[i].getPatientId() == patientId) {
            bills.removeById(bills.getAll()[i].getId());
        }
        else {
            i++;
        }
    }

    // Remove prescriptions
    for (int i = 0; i < prescriptions.size();) {
        if (prescriptions.getAll()[i].getPatientId() == patientId) {
            prescriptions.removeById(prescriptions.getAll()[i].getId());
        }
        else {
            i++;
        }
    }

    // 🔹 Rewrite ALL files
    FileHandler::updatePatients(patients);
    FileHandler::updateAppointments(appointments);
    FileHandler::updateBills(bills);
    FileHandler::updatePrescriptions(prescriptions);

    cout << "Patient discharged and archived successfully.\n";
}
void Hospital::generateDailyReport(Storage<Appointment>& appointments, Storage<Bill>& bills,
    Storage<Patient>& patients, Storage<Doctor>& doctors)
{
    string today;
    cout << "Enter today's date: ";
    cin >> today;

    int total = 0, pending = 0, completed = 0, noshow = 0, cancelled = 0;
    float revenue = 0;

    // 🔹 PART 1: Appointment Summary
    for (int i = 0; i < appointments.size(); i++) {

        if (appointments.getAll()[i].getDate() == today) {

            total++;

            string status = appointments.getAll()[i].getStatus();

            if (status == "pending") pending++;
            else if (status == "completed") completed++;
            else if (status == "no-show") noshow++;
            else if (status == "cancelled") cancelled++;
        }
    }

    // 🔹 PART 2: Revenue
    for (int i = 0; i < bills.size(); i++) {
        if (bills.getAll()[i].getStatus() == "paid" &&
            bills.getAll()[i].getDate() == today) {

            revenue += bills.getAll()[i].getAmount();
        }
    }

    cout << "\n--- DAILY REPORT ---\n";
    cout << "Total appointments today : " << total
        << " | Pending: " << pending
        << " | Completed: " << completed
        << " | No-show: " << noshow
        << " | Cancelled: " << cancelled << endl;

    cout << "Revenue: PKR " << revenue << endl;

    // 🔥 PART 3: Patients with Unpaid Bills
    cout << "\n--- Patients with Outstanding Unpaid Bills ---\n";

    int count = 0;
    for (int i = 0; i < patients.size(); i++) {

        float totalOwed = 0;

        for (int j = 0; j < bills.size(); j++) {
            if (bills[j]->getPatientId() == patients[i]->getId() &&
                bills[j]->getStatus() == "unpaid") {

                totalOwed += bills[j]->getAmount();
            }
        }

        if (totalOwed > 0) {
            cout << patients[i]->getName()
                << " | PKR " << totalOwed << endl;
            count++;
        }
    }
    if (count == 0)
        cout << "No Patients with unpaid bills" << endl;

    // 🔥 PART 4: Doctor-wise Summary (TODAY)
    cout << "\n--- Doctor-wise Summary ---\n";

    for (int i = 0; i < doctors.size(); i++) {

        int d_completed = 0, d_pending = 0, d_noshow = 0;

        for (int j = 0; j < appointments.size(); j++) {

            if (appointments.getAll()[j].getDoctorId() == doctors.getAll()[i].getId() &&
                appointments.getAll()[j].getDate() == today) {

                string status = appointments.getAll()[j].getStatus();

                if (status == "completed") d_completed++;
                else if (status == "pending") d_pending++;
                else if (status == "no-show") d_noshow++;
            }
        }

        cout << doctors[i]->getName()
            << " | Completed: " << d_completed
            << " | Pending: " << d_pending
            << " | No-show: " << d_noshow << endl;
    }
}
void Hospital::viewSecurityLog()
{
    ifstream file("security_log.txt");

    if (!file) {
        cout << "No security events logged.\n";
        return;
    }

    string line;
    bool empty = true;

    while (getline(file, line)) {
        cout << line << endl;
        empty = false;
    }

    if (empty)
        cout << "No security events logged.\n";

    file.close();
}

//-----------patient-------------------
void Hospital::bookAppointment(Patient& patient, Storage<Doctor>& doctors,
    Storage<Appointment>& appointments, Storage<Bill>& bills)
{
    try {
        string specialization;
        cout << "Enter specialization: ";
        cin >> specialization;

        // 🔹 Step 1: Find doctors
        bool found = false;
        cout << "\nAvailable Doctors:\n";

        for (int i = 0; i < doctors.size(); i++)
        {
            if (doctors[i]->getSpecialization() == specialization) {
                cout << *(doctors[i]) << endl;
                found = true;
            }
        }

        if (!found)
        {
            cout << "No doctors available for that specialization.\n";
            return;
        }

        // 🔹 Step 2: Select doctor
        int docId;
        cout << "Enter Doctor ID: ";
        cin >> docId;

        Doctor* doctor = doctors.findById(docId);

        if (!doctor)
        {
            cout << "Doctor not found.\n";
            return;
        }

        // 🔹 Step 3: Date validation
        string date;
        int attempts = 0;

        while (attempts < 3)
        {
            cout << "Enter date (DD-MM-YYYY): ";
            cin >> date;

            if (Validator::isValidDate(date))
                break;

            cout << "Invalid date.\n";
            attempts++;
        }

        if (attempts == 3) return;

        // 🔹 Step 4: Show available slots
        string slots[8] = {
            "09:00","10:00","11:00","12:00",
            "13:00","14:00","15:00","16:00"
        };

        cout << "\nAvailable Slots:\n";

        for (int i = 0; i < 8; i++) {
            bool taken = false;

            for (int j = 0; j < appointments.size(); j++)
            {
                Appointment a = appointments.getAll()[j];

                if (a.getDoctorId() == docId &&
                    a.getDate() == date &&
                    a.getTimeSlot() == slots[i] &&
                    a.getStatus() != "cancelled")
                {
                    taken = true;
                    break;
                }
            }

            if (!taken)
                cout << slots[i] << endl;
        }

        // 🔹 Step 5: Choose slot
        string chosenSlot;
        cout << "Enter time slot: ";
        cin >> chosenSlot;

        if (!Validator::isValidTime(chosenSlot, appointments)) {
            throw InvalidInputException("Invalid time slot.");
        }

        // 🔹 Step 6: Check conflict using operator==
        for (int i = 0; i < appointments.size(); i++)
        {
            Appointment temp;
            temp.setData(0, patient.getId(), docId, date, chosenSlot, "pending");

            if (appointments.getAll()[i] == temp && appointments[i]->getStatus() != "cancelled")
            {
                throw SlotUnavailableException("This Slot is already booked.");
            }
        }

        // 🔹 Step 7: Check balance
        float fee = doctor->getFee();

        if (patient.getBalance() < fee)
        {
            throw InsufficientFundsException("Insufficient balance.");
        }

        // 🔹 Step 8: Deduct balance
        patient -= fee;

        // 🔹 Step 9: Generate appointment ID
        int newId = 1;
        for (int i = 0; i < appointments.size(); i++)
        {
            if (appointments.getAll()[i].getId() >= newId)
                newId = appointments.getAll()[i].getId() + 1;
        }

        // 🔹 Step 10: Create appointment
        Appointment newApp;
        newApp.setData(newId, patient.getId(), docId, date, chosenSlot, "pending");

        appointments.add(newApp);
        FileHandler::saveAppointment(newApp);

        // 🔹 Step 11: Create bill
        int billId = 1;
        for (int i = 0; i < bills.size(); i++) {
            if (bills.getAll()[i].getId() >= billId)
                billId = bills.getAll()[i].getId() + 1;
        }

        Bill newBill;
        newBill.setData(billId, patient.getId(), newId, fee, "unpaid", date);

        bills.add(newBill);
        FileHandler::saveBill(newBill);

        // 🔹 Step 12: Update patient file
        //FileHandler::updatePatients(patients);
        cout << "\nAppointment booked successfully.\n";
        cout << "Appointment ID: " << newId << endl;

    }
    catch (SlotUnavailableException& e) {
        cout << e.what() << endl;
    }
    catch (InsufficientFundsException& e) {
        cout << e.what() << endl;
    }
    catch (InvalidInputException& e) {
        cout << e.what() << endl;
    }
}
void Hospital::viewAppointments(Patient& patient, Storage<Appointment>& appointments)
{
    cout << "\nYour Appointments:\n";

    for (int i = 0; i < appointments.size(); i++) {
        Appointment& a = appointments.getAll()[i];

        if (a.getPatientId() == patient.getId()) {
            cout << a << endl;
        }
    }
}
void Hospital::viewBills(Patient& patient, Storage<Bill>& bills) {
    cout << "\n\nYour Bills:\n";

    for (int i = 0; i < bills.size(); i++) {
        Bill& b = bills.getAll()[i];

        if (b.getPatientId() == patient.getId()) {
            cout << b << endl;
        }
    }
}
void Hospital::topUpBalance(Patient& patient, Storage<Patient>& patients)
{
    float amount;

    cout << "Enter amount to add: ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid amount.\n";
        return;
    }

    patient += amount;

    // update storage
    for (int i = 0; i < patients.size(); i++) {
        if (patients.getAll()[i].getId() == patient.getId()) {
            patients.getAll()[i] = patient;
            break;
        }
    }

    FileHandler::updatePatients(patients);

    cout << "Balance updated. New balance: " << patient.getBalance() << endl;
}
void Hospital::viewPrescriptions(Patient& patient, Storage<Prescription>& prescriptions) {
    cout << "\nYour Prescriptions:\n\n";

    for (int i = 0; i < prescriptions.size(); i++) {
        Prescription& p = prescriptions.getAll()[i];

        if (p.getPatientId() == patient.getId()) {
            cout << p << endl;
        }
    }
}
void Hospital::payBill(Patient& patient, Storage<Patient>& patients, Storage<Bill>& bills) {
    bool found = false;

    cout << "\nUnpaid Bills:\n";

    // 🔹 Step 1: Display unpaid bills
    for (int i = 0; i < bills.size(); i++) {
        Bill& b = bills.getAll()[i];

        if (b.getPatientId() == patient.getId() &&
            b.getStatus() == "unpaid") {

            cout << "Bill ID: " << b.getId()
                << " | Amount: PKR " << b.getAmount()
                << " | Date: " << b.getDate() << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "No unpaid bills.\n";
        return;
    }

    // 🔹 Step 2: Input Bill ID
    int billId;
    cout << "\nEnter Bill ID to pay: ";
    cin >> billId;

    Bill* target = nullptr;

    for (int i = 0; i < bills.size(); i++) {
        if (bills.getAll()[i].getId() == billId &&
            bills.getAll()[i].getPatientId() == patient.getId() &&
            bills.getAll()[i].getStatus() == "unpaid") {

            target = &bills.getAll()[i];
            break;
        }
    }

    if (!target) {
        cout << "Invalid Bill ID.\n";
        return;
    }

    try {
        float amount = target->getAmount();

        // 🔹 Step 3: Check balance
        if (patient.getBalance() < amount) {
            throw InsufficientFundsException("Insufficient balance.");
        }

        // 🔹 Step 4: Deduct balance
        patient -= amount;

        // 🔹 Step 5: Update bill
        target->setStatus("paid");

        // 🔹 Step 6: Update patient in storage
        for (int i = 0; i < patients.size(); i++) {
            if (patients.getAll()[i].getId() == patient.getId()) {
                patients.getAll()[i] = patient;
                break;
            }
        }

        // 🔹 Step 7: Rewrite files
        FileHandler::updateBills(bills);
        FileHandler::updatePatients(patients);

        // 🔹 Step 8: Confirmation
        cout << "\nBill paid successfully.\n";
        cout << "Remaining balance: PKR " << patient.getBalance() << endl;
    }
    catch (InsufficientFundsException& e) {
        cout << e.what() << endl;
    }
}
void Hospital::cancelAppointment(Patient& patient, Storage<Patient>& patients,
    Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Doctor>& doctors)
{
    bool found = false;

    cout << "\nPending Appointments:\n";

    // 🔹 Step 1: Show pending appointments of this patient
    for (int i = 0; i < appointments.size(); i++)
    {
        cout << appointments[i]->getPatientId() << " vs " << patient.getId() << endl;

        if (appointments[i]->getPatientId() == patient.getId()
            && toLowerCompare(appointments[i]->getStatus(), "pending"))
        {
            Doctor* d = doctors.findById(appointments[i]->getDoctorId());

            cout << "ID: " << appointments[i]->getId()
                << " | Doctor: " << d->getName()
                << " | Date: " << appointments[i]->getDate()
                << " | Time: " << appointments[i]->getTimeSlot() << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "You have no pending appointments.\n";
        return;
    }

    // 🔹 Step 2: Ask for ID
    int appId;
    cout << "\nEnter Appointment ID to cancel: ";
    cin >> appId;

    Appointment* target = nullptr;

    for (int i = 0; i < appointments.size(); i++) {
        if (appointments[i]->getId() == appId &&
            appointments[i]->getPatientId() == patient.getId() &&
            appointments[i]->getStatus() == "pending") {

            target = appointments[i];
            break;
        }
    }

    if (!target) {
        cout << "Invalid appointment ID.\n";
        return;
    }

    // 🔹 Step 3: Get doctor fee
    Doctor* doc = doctors.findById(target->getDoctorId());

    float fee = 0;
    if (doc)
        fee = doc->getFee();

    // 🔹 Step 4: Cancel appointment
    target->setStatus("cancelled");

    // 🔹 Step 5: Refund patient
    patient += fee;

    // 🔹 Step 6: Update bill
    for (int i = 0; i < bills.size(); i++) {
        if (bills[i]->getAppointmentId() == appId) {
            bills[i]->setStatus("cancelled");
            break;
        }
    }

    // 🔹 Step 7: Update storage (patient)
    for (int i = 0; i < patients.size(); i++) {
        if (patients[i]->getId() == patient.getId()) {
            *(patients[i]) = patient;
            break;
        }
    }

    // 🔹 Step 8: Rewrite files
    FileHandler::updateAppointments(appointments);
    FileHandler::updateBills(bills);
    FileHandler::updatePatients(patients);

    // 🔹 Step 9: Confirmation
    cout << "\nAppointment cancelled.\n";
    cout << "PKR " << fee << " refunded to your balance.\n";
}


