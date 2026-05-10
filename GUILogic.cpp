#include "GUI.h"
#include "FileHandler.h"
#include "Validator.h"
#include "HospitalException.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <fstream>


// Convert to YYYY-MM-DD for  comparison.
static std::string dateToSortKey(const std::string& d)
{
    if (d.size() != 10 || d[2] != '-' || d[5] != '-') return d;
    return d.substr(6, 4) + "-" + d.substr(3, 2) + "-" + d.substr(0, 2);
}

void GUI::loadData()
{
    try
    {
        FileHandler::loadPatients(patients);
        FileHandler::loadDoctors(doctors);
        FileHandler::loadAdmins(admins);
        FileHandler::loadAppointments(appointments);
        FileHandler::loadBills(bills);
        FileHandler::loadPrescriptions(prescriptions);
    }
    catch (exception& ex)
    {
        setStatus(ex.what(), true);
    }
}

void GUI::validateAddDoctorFields()
{
    if (formCount < 5)
        throw InvalidInputException("Fill all doctor fields.");
    if (formValues[0].empty() || formValues[1].empty())
        throw InvalidInputException("Name and specialization are required.");
    float fee = 0.f;
    if (!parseFloat(formValues[4], fee) || !Validator::isPositive(fee))
        throw InvalidInputException("Fee must be a positive number.");
    if (!Validator::isValidContact(formValues[2]))
        throw InvalidInputException("Contact must be exactly 11 digits.");
    if (!Validator::isValidPassword(formValues[3]))
        throw InvalidInputException("Password must be at least 6 characters.");
}

void GUI::validateBookAppointmentFields()
{
    if (formCount < 4)
        throw InvalidInputException("Fill all booking fields.");
    if (formValues[0].empty())
        throw InvalidInputException("Enter a specialization.");

    int docId = 0;
    if (!parseInt(formValues[1], docId))
        throw InvalidInputException("Doctor ID must be numeric.");

    Doctor* doctor = doctors.findById(docId);
    if (!doctor)
        throw InvalidInputException("Doctor not found.");

    std::string inputSpec = formValues[0];
    std::string docSpec = doctor->getSpecialization();
    for (char& c : inputSpec) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    for (char& c : docSpec)   c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (inputSpec != docSpec)
        throw InvalidInputException("No doctor found for that specialization.");

    if (!Validator::isValidDate(formValues[2]))
        throw InvalidInputException("Invalid date. Use DD-MM-YYYY.");
    if (!Validator::isValidTime(formValues[3], appointments))
        throw InvalidInputException("Invalid or unavailable time slot.");

    Patient* patient = patients.findById(currentUserId);
    if (!patient)
        throw InvalidInputException("Patient record not found.");
    if (patient->getBalance() < doctor->getFee())
        throw InsufficientFundsException("Insufficient balance for this booking.");

    for (int i = 0; i < appointments.size(); ++i)
    {
        if (appointments[i]->getDoctorId() == docId &&
            appointments[i]->getDate() == formValues[2] &&
            appointments[i]->getTimeSlot() == formValues[3] &&
            appointments[i]->getStatus() != "cancelled")
            throw SlotUnavailableException("That slot is already booked.");
    }
}

void GUI::goToMainMenu()
{
    screen = Screen::MainMenu;
    role = "";
    currentUserId = -1;
    currentUserName = "";
    idInput.clear();
    passwordInput.clear();
    focusId = true;
    showPassword = false;
    loginAttempts = 0;
    sidebarCount = 0;
    sidebarSelected = 0;
    formCount = 0;
    formFocused = -1;
    formUsePanelLayout = false;
    bookStep = BookStep::Specialization;
    bookDocId = -1;
    bookDate.clear();
    tableClear();
    setStatus("Select a role to log in.");
}

void GUI::goToLogin(const std::string& selectedRole)
{
    role = selectedRole;
    screen = Screen::Login;
    idInput.clear();
    passwordInput.clear();
    focusId = true;
    showPassword = false;
    loginAttempts = 0;
    setStatus("Enter your credentials for " + role + " login.");
}

void GUI::attemptLogin()
{
    int id = 0;
    if (!parseInt(idInput, id) || !Validator::isValidID(id))
    {
        setStatus("ID must be a positive number.", true);
        return;
    }
    if (passwordInput.size() < 1)
    {
        setStatus("Password cannot be empty.", true);
        return;
    }

    bool ok = false;
    if (role == "patient")
    {
        Patient* p = patients.findById(id);
        ok = (p && p->login(id, passwordInput));
        if (ok) currentUserName = p->getName();
    }
    else if (role == "doctor")
    {
        Doctor* d = doctors.findById(id);
        ok = (d && d->login(id, passwordInput));
        if (ok) currentUserName = d->getName();
    }
    else
    {
        Admin* a = admins.findById(id);
        ok = (a && a->login(id, passwordInput));
        if (ok) currentUserName = a->getName();
    }

    FileHandler::logSecurity(role, id, ok ? "SUCCESS" : "FAILED");

    if (!ok)
    {
        ++loginAttempts;
        if (loginAttempts >= 3)
        {
            setStatus("Account locked after 3 failed attempts. Contact admin.", true);
            goToMainMenu();
            return;
        }
        setStatus("Invalid credentials. Attempts remaining: " + std::to_string(3 - loginAttempts), true);
        return;
    }

    currentUserId = id;
    goToDashboard();
}

void GUI::goToDashboard()
{
    screen = Screen::Dashboard;
    sidebarSelected = 0;
    buildSidebar();
    buildForm();
    tableClear();
    setStatus("Welcome, " + currentUserName + ".");
}

void GUI::logout()
{
    goToMainMenu();
    setStatus("You have been logged out.");
}

void GUI::buildSidebar()
{
    sidebarCount = 0;

    if (role == "patient")
    {
        sidebarItems[sidebarCount++] = "Book Appointment";
        sidebarItems[sidebarCount++] = "Cancel Appointment";
        sidebarItems[sidebarCount++] = "My Appointments";
        sidebarItems[sidebarCount++] = "Medical Records";
        sidebarItems[sidebarCount++] = "My Bills";
        sidebarItems[sidebarCount++] = "Pay Bill";
        sidebarItems[sidebarCount++] = "Top Up Balance";
    }
    else if (role == "doctor")
    {
        sidebarItems[sidebarCount++] = "Today's Appointments";
        sidebarItems[sidebarCount++] = "Mark Complete";
        sidebarItems[sidebarCount++] = "Mark No-Show";
        sidebarItems[sidebarCount++] = "Write Prescription";
        sidebarItems[sidebarCount++] = "Patient History";
    }
    else
    {
        sidebarItems[sidebarCount++] = "Add Doctor";
        sidebarItems[sidebarCount++] = "Remove Doctor";
        sidebarItems[sidebarCount++] = "All Patients";
        sidebarItems[sidebarCount++] = "All Doctors";
        sidebarItems[sidebarCount++] = "All Appointments";
        sidebarItems[sidebarCount++] = "Unpaid Bills";
        sidebarItems[sidebarCount++] = "Discharge Patient";
        sidebarItems[sidebarCount++] = "Security Log";
        sidebarItems[sidebarCount++] = "Daily Report";
    }
}

void GUI::buildForm()
{
    formCount = 0;
    formFocused = -1;
    formUsePanelLayout = false;
    for (int i = 0; i < MAX_FIELDS; ++i)
    {
        formValues[i].clear();
        formPlaceholders[i].clear();
        formIsPassword[i] = false;
    }

    if (sidebarCount == 0) return;
    const std::string& action = sidebarItems[sidebarSelected];

    // Patient forms
    if (action == "Book Appointment")
    {
        formUsePanelLayout = true;
        switch (bookStep)
        {
        case BookStep::Specialization:
            formLabels[0] = "Specialization";
            formPlaceholders[0] = "e.g. Cardiology";
            formCount = 1;
            break;

        case BookStep::DoctorId:
            formLabels[0] = "Doctor ID  (choose from table above)";
            formPlaceholders[0] = "Numeric ID";
            formCount = 1;
            break;

        case BookStep::Date:
            formLabels[0] = "Appointment Date (DD-MM-YYYY)";
            formPlaceholders[0] = "e.g. 15-06-2026";
            formCount = 1;
            break;

        case BookStep::TimeSlot:
            formLabels[0] = "Time Slot  (choose from table above)";
            formPlaceholders[0] = "e.g. 09:00";
            formCount = 1;
            break;
        }
    }
    else if (action == "Cancel Appointment" ||
        action == "Mark Complete" ||
        action == "Mark No-Show")
    {
        formLabels[formCount++] = "Appointment ID";
    }
    else if (action == "Pay Bill")
    {
        formLabels[formCount++] = "Bill ID";
    }
    else if (action == "Top Up Balance")
    {
        formLabels[formCount++] = "Amount (PKR)";
    }
    else if (action == "Write Prescription")
    {
        formLabels[formCount++] = "Appointment ID";
        formLabels[formCount++] = "Medicines (semicolon-separated)";
        formLabels[formCount++] = "Notes";
    }
    else if (action == "Patient History" ||
        action == "Discharge Patient")
    {
        formLabels[formCount++] = "Patient ID";
    }
    else if (action == "Add Doctor")
    {
        formUsePanelLayout = true;
        formLabels[0] = "Name";
        formPlaceholders[0] = "Full name";
        formLabels[1] = "Specialization";
        formPlaceholders[1] = "e.g. Cardiology";
        formLabels[2] = "Contact (11 digits)";
        formPlaceholders[2] = "03001234567";
        formLabels[3] = "Password (min 6 chars)";
        formPlaceholders[3] = "min 6 characters";
        formLabels[4] = "Consultation Fee";
        formPlaceholders[4] = "e.g. 2500";
        formIsPassword[3] = true;
        formCount = 5;
    }
    else if (action == "Remove Doctor")
    {
        formLabels[formCount++] = "Doctor ID";
    }
    else if (action == "Daily Report")
    {
        formLabels[formCount++] = "Date (DD-MM-YYYY, blank = today)";
    }

    if (formCount > 0) formFocused = 0;
}

bool GUI::autoExecuteOnSelect(const std::string& action) const
{
    return action == "My Appointments" ||
        action == "Medical Records" ||
        action == "My Bills" ||
        action == "Today's Appointments" ||
        action == "All Patients" ||
        action == "All Doctors" ||
        action == "All Appointments" ||
        action == "Unpaid Bills" ||
        action == "Security Log" ||
        action == "Remove Doctor" ||
        action == "Cancel Appointment" ||
        action == "Pay Bill" ||
        action == "Mark Complete" ||
        action == "Mark No-Show";
}

void GUI::executeAction()
{
    if (sidebarCount == 0) return;

    if (role == "patient") executePatientAction(sidebarItems[sidebarSelected]);
    else if (role == "doctor") executeDoctorAction(sidebarItems[sidebarSelected]);
    else executeAdminAction(sidebarItems[sidebarSelected]);

    // Clear form values after execution 
    if (sidebarItems[sidebarSelected] != "Book Appointment")
    {
        for (int i = 0; i < formCount; ++i) formValues[i].clear();
    }
    tableScroll = 0;
}

void GUI::executePatientAction(const std::string& action)
{
    Patient* patient = patients.findById(currentUserId);
    if (!patient) { setStatus("Patient record not found.", true); return; }

    if (action == "Book Appointment")
    {
        if (bookStep == BookStep::Specialization)
        {
            const std::string spec = formValues[0];
            if (spec.empty())
            {
                setStatus("Enter a specialization first.", true); return;
            }

            // Case-insensitive search for matching doctors
            tableClear();
            const std::string hdr[4] = { "ID", "Name", "Specialization", "Fee" };
            tableSetHeaders(hdr, 4);

            for (int i = 0; i < doctors.size(); ++i)
            {
                std::string ds = doctors[i]->getSpecialization();
                std::string is = spec;
                for (char& c : ds) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                for (char& c : is) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                if (ds == is)
                {
                    const std::string row[4] = {
                        std::to_string(doctors[i]->getId()),
                        doctors[i]->getName(),
                        doctors[i]->getSpecialization(),
                        pkr(doctors[i]->getFee())
                    };
                    tableAddRow(row, 4);
                }
            }

            if (tableRows == 0)
            {
                setStatus("No doctors found for \"" + spec + "\".", true);
                return;   // stay on step 1
            }

            setStatus("Doctors shown above. Enter a Doctor ID.");
            bookStep = BookStep::DoctorId;
            buildForm();   // show field 2
            return;
        }

        if (bookStep == BookStep::DoctorId)
        {
            int docId = 0;
            if (!parseInt(formValues[0], docId))
            {
                setStatus("Doctor ID must be a number.", true); return;
            }

            bool foundInTable = false;              // Verify the ID exists in the table that was just shown
            for (int r = 0; r < tableRows; ++r)
                if (tableCells[tableCellIndex(r, 0)] == std::to_string(docId))
                {
                    foundInTable = true; break;
                }

            if (!foundInTable)
            {
                setStatus("Doctor ID " + std::to_string(docId) + " not in the list above.", true); return;
            }

            bookDocId = docId;
            Doctor* doc = doctors.findById(docId);
            setStatus("Doctor: " + doc->getName() + "  Fee: " + pkr(doc->getFee()) + ". Enter a date.");
            bookStep = BookStep::Date;
            buildForm();   // show field 3
            return;
        }

        if (bookStep == BookStep::Date)
        {
            const std::string date = formValues[0];
            if (!Validator::isValidDate(date))
            {
                setStatus("Invalid date. Use DD-MM-YYYY (year must be current or later).", true); return;
            }
            // Show available slots using == operator on Appointment
            tableClear();
            const std::string hdr[2] = { "Time Slot", "Status" };
            tableSetHeaders(hdr, 2);

            const char* allSlots[] = {
                "09:00","10:00","11:00","12:00","13:00","14:00","15:00","16:00"
            };
            for (const char* slot : allSlots)
            {
                Appointment probe;
                probe.setData(0, 0, bookDocId, date, slot, "pending");

                bool taken = false;
                for (int i = 0; i < appointments.size(); ++i)
                    if (*appointments[i] == probe)   
                    {
                        taken = true; break;
                    }

                const std::string row[2] = { slot, taken ? "booked" : "available" };
                tableAddRow(row, 2);
            }

            bookDate = date;
            setStatus("Slots shown. Enter an available time slot.");
            bookStep = BookStep::TimeSlot;
            buildForm();   // show field 4
            return;
        }

        if (bookStep == BookStep::TimeSlot)
        {
            const std::string slot = formValues[0];

            const char* validSlots[] = {
                "09:00","10:00","11:00","12:00","13:00","14:00","15:00","16:00"
            };
            bool slotOk = false;
            for (const char* s : validSlots)
                if (slot == s) { slotOk = true; break; }

            if (!slotOk)
            {
                setStatus("Invalid slot. Choose one shown in the table.", true); return;
            }

            Appointment probe;
            probe.setData(0, 0, bookDocId, bookDate, slot, "pending");
            for (int i = 0; i < appointments.size(); ++i)
                if (*appointments[i] == probe)
                {
                    setStatus("That slot is already booked. Choose another.", true); return;
                }

            Doctor* doctor = doctors.findById(bookDocId);
            if (!doctor)
            {
                setStatus("Doctor record missing. Restart.", true); return;
            }

            if (patient->getBalance() < doctor->getFee())
            {
                setStatus("Insufficient balance. Need " + pkr(doctor->getFee()) +
                    ", have " + pkr(patient->getBalance()) + ".", true);
                return;
            }

            int newAppId = 1;
            for (int i = 0; i < appointments.size(); ++i)
                if (appointments[i]->getId() >= newAppId)
                    newAppId = appointments[i]->getId() + 1;

            Appointment app;
            app.setData(newAppId, currentUserId, bookDocId, bookDate, slot, "pending");
            appointments.add(app);
            FileHandler::saveAppointment(app);

            // Create bill
            int newBillId = 1;
            for (int i = 0; i < bills.size(); ++i)
                if (bills[i]->getId() >= newBillId) newBillId = bills[i]->getId() + 1;

            Bill b;
            b.setData(newBillId, currentUserId, newAppId,
                doctor->getFee(), "unpaid", bookDate);
            bills.add(b);
            FileHandler::saveBill(b);

            *patient -= doctor->getFee();
            FileHandler::updatePatients(patients);

            setStatus("Appointment #" + std::to_string(newAppId) +
                " booked for " + bookDate + " at " + slot +
                ".  Fee deducted: " + pkr(doctor->getFee()));

            bookStep = BookStep::Specialization;
            bookDocId = -1;
            bookDate.clear();
            tableClear();
            buildForm();   // back to step 1
            return;
        }
    }

    else if (action == "Cancel Appointment")
    {
        tablePopulateAppointmentsForPatient();

        if (formValues[0].empty())
        {
            setStatus("Enter Appointment ID to cancel."); return;
        }

        int appId = 0;
        if (!parseInt(formValues[0], appId))
        {
            setStatus("Appointment ID must be numeric.", true); return;
        }

        bool done = false;
        for (int i = 0; i < appointments.size(); ++i)
        {
            if (appointments[i]->getId() == appId &&
                appointments[i]->getPatientId() == currentUserId &&
                appointments[i]->getStatus() == "pending")
            {
                appointments[i]->setStatus("cancelled");
                done = true;

                // Refund
                for (int j = 0; j < bills.size(); ++j)
                    if (bills[j]->getAppointmentId() == appId &&
                        bills[j]->getStatus() == "unpaid")
                    {
                        *patient += bills[j]->getAmount();
                        bills[j]->setStatus("cancelled");
                    }
            }
        }
        if (!done) { setStatus("Pending appointment not found.", true); return; }

        FileHandler::updateAppointments(appointments);
        FileHandler::updateBills(bills);
        FileHandler::updatePatients(patients);
        setStatus("Appointment cancelled. Balance refunded.");
    }

    else if (action == "My Appointments")
    {
        tablePopulateAppointmentsForPatient();
        setStatus("Your appointments are shown above.");
    }

    else if (action == "Medical Records")
    {
        tablePopulatePrescriptionsForPatient();
        setStatus("Your medical records are shown above.");
    }

    else if (action == "My Bills")
    {
        tablePopulateBillsForPatient(false);
        setStatus("Your bills are shown above.");
    }

    else if (action == "Pay Bill")
    {
        tablePopulateBillsForPatient(true);

        if (formValues[0].empty())
        {
            setStatus("Enter a Bill ID to pay."); return;
        }

        int billId = 0;
        if (!parseInt(formValues[0], billId))
        {
            setStatus("Bill ID must be numeric.", true); return;
        }

        Bill* target = nullptr;
        for (int i = 0; i < bills.size(); ++i)
            if (bills[i]->getId() == billId &&
                bills[i]->getPatientId() == currentUserId &&
                bills[i]->getStatus() == "unpaid")
            {
                target = bills[i]; break;
            }

        if (!target) { setStatus("Unpaid bill not found.", true); return; }

        if (patient->getBalance() < target->getAmount())
        {
            setStatus("Insufficient balance. Top up first.", true); return;
        }

        *patient -= target->getAmount();
        target->setStatus("paid");
        FileHandler::updateBills(bills);
        FileHandler::updatePatients(patients);
        tablePopulateBillsForPatient(false);
        setStatus("Bill #" + std::to_string(billId) + " paid. Balance: " +
            pkr(patient->getBalance()));
    }

    else if (action == "Top Up Balance")
    {
        float amount = 0.f;
        if (!parseFloat(formValues[0], amount) || !Validator::isPositive(amount))
        {
            setStatus("Enter a valid positive amount.", true); return;
        }

        *patient += amount;
        FileHandler::updatePatients(patients);
        setStatus("Balance topped up by " + pkr(amount) +
            ". New balance: " + pkr(patient->getBalance()));
    }
}

void GUI::executeDoctorAction(const std::string& action)
{
    if (action == "Today's Appointments")
    {
        std::string today = todayDate();
        tableClear();
        const std::string hdr[5] = { "ID", "Patient ID", "Date", "Time", "Status" };
        tableSetHeaders(hdr, 5);

        int* idx = new int[MAX_ROWS];
        int  idxCount = 0;
        for (int i = 0; i < appointments.size(); ++i)
            if (appointments[i]->getDoctorId() == currentUserId &&
                appointments[i]->getDate() == today)
                idx[idxCount++] = i;

        for (int a = 1; a < idxCount; ++a)
        {
            int key = idx[a], b = a - 1;
            while (b >= 0 && appointments[idx[b]]->getTimeSlot() > appointments[key]->getTimeSlot())
            {
                idx[b + 1] = idx[b]; --b;
            }
            idx[b + 1] = key;
        }

        for (int ii = 0; ii < idxCount; ++ii)
        {
            int i = idx[ii];
            const std::string row[5] = {
                std::to_string(appointments[i]->getId()),
                std::to_string(appointments[i]->getPatientId()),
                appointments[i]->getDate(),
                appointments[i]->getTimeSlot(),
                appointments[i]->getStatus()
            };
            tableAddRow(row, 5);
        }
        delete[] idx;
        if (tableRows == 0)
        {
            const std::string row[5] = { "-", "-", "No appointments today", "-", "-" };
            tableAddRow(row, 5);
        }
        setStatus("Today's appointments loaded.");
    }

    else if (action == "Mark Complete" || action == "Mark No-Show")
    {
        tableClear();
        const std::string hdr[5] = { "ID", "Patient ID", "Date", "Time", "Status" };
        tableSetHeaders(hdr, 5);

        int* idx = new int[MAX_ROWS];
        int  idxCount = 0;
        for (int i = 0; i < appointments.size(); ++i)
            if (appointments[i]->getDoctorId() == currentUserId &&
                appointments[i]->getStatus() == "pending")
                idx[idxCount++] = i;

        for (int a = 1; a < idxCount; ++a)
        {
            int key = idx[a], b = a - 1;
            std::string kkey = dateToSortKey(appointments[key]->getDate()) + appointments[key]->getTimeSlot();
            while (b >= 0 &&
                (dateToSortKey(appointments[idx[b]]->getDate()) + appointments[idx[b]]->getTimeSlot()) > kkey)
            {
                idx[b + 1] = idx[b]; --b;
            }
            idx[b + 1] = key;
        }

        for (int ii = 0; ii < idxCount; ++ii)
        {
            int i = idx[ii];
            const std::string row[5] = {
                std::to_string(appointments[i]->getId()),
                std::to_string(appointments[i]->getPatientId()),
                appointments[i]->getDate(),
                appointments[i]->getTimeSlot(),
                appointments[i]->getStatus()
            };
            tableAddRow(row, 5);
        }
        delete[] idx;

        if (formValues[0].empty())
        {
            setStatus("Enter Appointment ID from the table above."); return;
        }

        int appId = 0;
        if (!parseInt(formValues[0], appId))
        {
            setStatus("Appointment ID must be numeric.", true); return;
        }

        bool found = false;
        for (int i = 0; i < appointments.size(); ++i)
        {
            if (appointments[i]->getId() == appId &&
                appointments[i]->getDoctorId() == currentUserId &&
                appointments[i]->getStatus() == "pending")
            {
                appointments[i]->setStatus(
                    action == "Mark Complete" ? "completed" : "no-show");
                found = true;

                if (action == "Mark No-Show")
                    for (int j = 0; j < bills.size(); ++j)
                        if (bills[j]->getAppointmentId() == appId)
                            bills[j]->setStatus("cancelled");
            }
        }

        if (!found) { setStatus("Pending appointment not found.", true); return; }

        FileHandler::updateAppointments(appointments);
        if (action == "Mark No-Show") FileHandler::updateBills(bills);
        setStatus(action == "Mark Complete"
            ? "Appointment marked as completed."
            : "Appointment marked as no-show.");
    }

    else if (action == "Write Prescription")
    {
        if (formCount < 3 || formValues[0].empty())
        {
            setStatus("Fill all prescription fields.", true); return;
        }

        int appId = 0;
        if (!parseInt(formValues[0], appId))
        {
            setStatus("Appointment ID must be numeric.", true); return;
        }

        Appointment* app = nullptr;
        for (int i = 0; i < appointments.size(); ++i)
            if (appointments[i]->getId() == appId &&
                appointments[i]->getDoctorId() == currentUserId &&
                appointments[i]->getStatus() == "completed")
            {
                app = appointments[i]; break;
            }

        if (!app) { setStatus("Completed appointment not found.", true); return; }

        for (int i = 0; i < prescriptions.size(); ++i)
            if (prescriptions[i]->getAppointmentId() == appId)
            {
                setStatus("Prescription already written for this appointment.", true); return;
            }

        int newId = prescriptions.size() + 1;
        Prescription pr;
        pr.setData(newId, appId, app->getPatientId(),
            currentUserId, app->getDate(),
            formValues[1], formValues[2]);
        prescriptions.add(pr);
        FileHandler::savePrescription(pr);
        setStatus("Prescription saved. ID: " + std::to_string(newId));
    }

    else if (action == "Patient History")
    {
        int pid = 0;
        if (!parseInt(formValues[0], pid))
        {
            setStatus("Patient ID must be numeric.", true); return;
        }

        tableClear();
        const std::string hdr[5] = { "Rx ID", "Appt ID", "Date", "Medicines", "Notes" };
        tableSetHeaders(hdr, 5);

        int* idx = new int[MAX_ROWS];
        int  idxCount = 0;
        for (int i = 0; i < prescriptions.size(); ++i)
            if (prescriptions[i]->getPatientId() == pid &&
                prescriptions[i]->getDoctorId() == currentUserId)
                idx[idxCount++] = i;

        for (int a = 1; a < idxCount; ++a)
        {
            int key = idx[a], b = a - 1;
            while (b >= 0 && dateToSortKey(prescriptions[idx[b]]->getDate()) <
                dateToSortKey(prescriptions[key]->getDate()))
            {
                idx[b + 1] = idx[b]; --b;
            }
            idx[b + 1] = key;
        }

        for (int ii = 0; ii < idxCount; ++ii)
        {
            int i = idx[ii];
            const std::string row[5] = {
                std::to_string(prescriptions[i]->getId()),
                std::to_string(prescriptions[i]->getAppointmentId()),
                prescriptions[i]->getDate(),
                prescriptions[i]->getMedicine(),
                prescriptions[i]->getNotes()
            };
            tableAddRow(row, 5);
        }
        delete[] idx;
        if (tableRows == 0)
        {
            const std::string row[5] = { "-", "-", "No records found", "-", "-" };
            tableAddRow(row, 5);
        }
        setStatus("Patient history loaded.");
    }
}

void GUI::executeAdminAction(const std::string& action)
{
    if (action == "Add Doctor")
    {
        try
        {
            validateAddDoctorFields();

            int newId = 1;
            for (int i = 0; i < doctors.size(); ++i)
                if (doctors[i]->getId() >= newId) newId = doctors[i]->getId() + 1;

            float fee = 0.f;
            parseFloat(formValues[4], fee);

            Doctor d;
            d.setData(newId, formValues[0], formValues[1],
                formValues[2], formValues[3], fee);
            doctors.add(d);
            FileHandler::saveDoctor(d);
            setStatus("Doctor added. ID: " + std::to_string(newId));
        }
        catch (const InvalidInputException& ex)
        {
            setStatus(ex.what(), true);
        }
    }

    else if (action == "Remove Doctor")
    {
        tablePopulateDoctors();

        if (formValues[0].empty())
        {
            setStatus("Enter a Doctor ID to remove."); return;
        }

        int docId = 0;
        if (!parseInt(formValues[0], docId))
        {
            setStatus("Doctor ID must be numeric.", true); return;
        }

        for (int i = 0; i < appointments.size(); ++i)
            if (appointments[i]->getDoctorId() == docId &&
                appointments[i]->getStatus() == "pending")
            {
                setStatus("Cannot remove: doctor has pending appointments.", true); return;
            }

        if (!doctors.removeById(docId))
        {
            setStatus("Doctor not found.", true); return;
        }

        FileHandler::updateDoctors(doctors);
        tablePopulateDoctors();
        setStatus("Doctor removed.");
    }

    else if (action == "All Patients")
    {
        tablePopulatePatients();
        setStatus("All patients loaded.");
    }

    else if (action == "All Doctors")
    {
        tablePopulateDoctors();
        setStatus("All doctors loaded.");
    }

    else if (action == "All Appointments")
    {
        tableClear();
        const std::string hdr[6] = { "ID", "Patient", "Doctor", "Date", "Time", "Status" };
        tableSetHeaders(hdr, 6);

        int* idx = new int[MAX_ROWS];
        int  idxCount = 0;
        for (int i = 0; i < appointments.size(); ++i)
            idx[idxCount++] = i;

        for (int a = 1; a < idxCount; ++a)
        {
            int key = idx[a], b = a - 1;
            std::string kkey = dateToSortKey(appointments[key]->getDate()) + appointments[key]->getTimeSlot();
            while (b >= 0 &&
                (dateToSortKey(appointments[idx[b]]->getDate()) + appointments[idx[b]]->getTimeSlot()) > kkey)
            {
                idx[b + 1] = idx[b]; --b;
            }
            idx[b + 1] = key;
        }

        for (int ii = 0; ii < idxCount; ++ii)
        {
            int i = idx[ii];
            const std::string row[6] = {
                std::to_string(appointments[i]->getId()),
                std::to_string(appointments[i]->getPatientId()),
                std::to_string(appointments[i]->getDoctorId()),
                appointments[i]->getDate(),
                appointments[i]->getTimeSlot(),
                appointments[i]->getStatus()
            };
            tableAddRow(row, 6);
        }
        delete[] idx;
        if (tableRows == 0)
        {
            const std::string row[6] = { "-", "-", "-", "No appointments", "-", "-" };
            tableAddRow(row, 6);
        }
        setStatus("All appointments loaded.");
    }

    else if (action == "Unpaid Bills")
    {
        tableClear();
        const std::string hdr[5] = { "Bill ID", "Patient ID", "Appt ID", "Amount", "Date" };
        tableSetHeaders(hdr, 5);
        int cnt = 0;
        for (int i = 0; i < bills.size(); ++i)
        {
            if (bills[i]->getStatus() == "unpaid")
            {
                const std::string row[5] = {
                    std::to_string(bills[i]->getId()),
                    std::to_string(bills[i]->getPatientId()),
                    std::to_string(bills[i]->getAppointmentId()),
                    pkr(bills[i]->getAmount()),
                    bills[i]->getDate()
                };
                tableAddRow(row, 5);
                ++cnt;
            }
        }
        if (cnt == 0)
        {
            const std::string row[5] = { "-", "-", "-", "No unpaid bills", "-" };
            tableAddRow(row, 5);
        }
        setStatus("Unpaid bills loaded.");
    }

    else if (action == "Discharge Patient")
    {
        tablePopulatePatients();

        if (formValues[0].empty())
        {
            setStatus("Enter a Patient ID to discharge."); return;
        }

        int pid = 0;
        if (!parseInt(formValues[0], pid))
        {
            setStatus("Patient ID must be numeric.", true); return;
        }

        for (int i = 0; i < bills.size(); ++i)
            if (bills[i]->getPatientId() == pid && bills[i]->getStatus() == "unpaid")
            {
                setStatus("Cannot discharge: patient has unpaid bills.", true); return;
            }

        for (int i = 0; i < appointments.size(); ++i)
            if (appointments[i]->getPatientId() == pid &&
                appointments[i]->getStatus() == "pending")
            {
                setStatus("Cannot discharge: patient has pending appointments.", true); return;
            }

        if (!patients.removeById(pid))
        {
            setStatus("Patient not found.", true); return;
        }

        for (int i = 0; i < appointments.size(); )
            appointments.getAll()[i].getPatientId() == pid
            ? (void)appointments.removeById(appointments.getAll()[i].getId())
            : (void)++i;

        for (int i = 0; i < bills.size(); )
            bills.getAll()[i].getPatientId() == pid
            ? (void)bills.removeById(bills.getAll()[i].getId())
            : (void)++i;

        for (int i = 0; i < prescriptions.size(); )
            prescriptions.getAll()[i].getPatientId() == pid
            ? (void)prescriptions.removeById(prescriptions.getAll()[i].getId())
            : (void)++i;

        FileHandler::updatePatients(patients);
        FileHandler::updateAppointments(appointments);
        FileHandler::updateBills(bills);
        FileHandler::updatePrescriptions(prescriptions);
        tablePopulatePatients();
        setStatus("Patient #" + std::to_string(pid) + " discharged and archived.");
    }

    else if (action == "Security Log")
    {
        tableClear();
        const std::string hdr[1] = { "Security Log" };
        tableSetHeaders(hdr, 1);

        std::ifstream logFile("security_log.txt");
        if (!logFile.is_open())
        {
            const std::string row[1] = { "security_log.txt not found." };
            tableAddRow(row, 1);
            setStatus("Could not open security_log.txt.", true);
            return;
        }

        std::string line;
        int lineCount = 0;
        while (std::getline(logFile, line) && tableRows < MAX_ROWS)
        {
            if (line.empty()) continue;   // skip blank lines
            const std::string row[1] = { line };
            tableAddRow(row, 1);
            ++lineCount;
        }
        logFile.close();

        if (lineCount == 0)
        {
            const std::string row[1] = { "(Log is empty)" };
            tableAddRow(row, 1);
        }

        setStatus("Security log loaded. " + std::to_string(lineCount) + " entries shown.");
    }

    else if (action == "Daily Report")
    {
        std::string date = formValues[0].empty() ? todayDate() : formValues[0];
        if (!Validator::isValidDate(date))
        {
            setStatus("Use date format DD-MM-YYYY.", true); return;
        }

        int total = 0, pending = 0, completed = 0, noshow = 0, cancelled = 0;
        float revenue = 0.f;

        for (int i = 0; i < appointments.size(); ++i)
            if (appointments[i]->getDate() == date)
            {
                ++total;
                std::string s = appointments[i]->getStatus();
                if (s == "pending")   ++pending;
                else if (s == "completed") ++completed;
                else if (s == "no-show")   ++noshow;
                else if (s == "cancelled") ++cancelled;
            }

        for (int i = 0; i < bills.size(); ++i)
            if (bills[i]->getDate() == date && bills[i]->getStatus() == "paid")
                revenue += bills[i]->getAmount();

        tableClear();
        const std::string hdr[2] = { "Metric", "Value" };
        tableSetHeaders(hdr, 2);

        auto row = [&](const std::string& k, const std::string& v) {
            const std::string r[2] = { k, v };
            tableAddRow(r, 2);
            };

        row("Date", date);
        row("Total Appointments", std::to_string(total));
        row("Pending", std::to_string(pending));
        row("Completed", std::to_string(completed));
        row("No-Show", std::to_string(noshow));
        row("Cancelled", std::to_string(cancelled));
        row("Revenue Collected", pkr(revenue));

        // ── Doctor Summary 
        row("", "");
        row("--- DOCTOR SUMMARY ---", "Completed | Pending | No-Show");

        for (int d = 0; d < doctors.size(); ++d)
        {
            int dc = 0, dp = 0, dn = 0;
            for (int i = 0; i < appointments.size(); ++i)
            {
                if (appointments[i]->getDoctorId() == doctors[d]->getId() &&
                    appointments[i]->getDate() == date)
                {
                    const std::string& s = appointments[i]->getStatus();
                    if (s == "completed") ++dc;
                    else if (s == "pending")   ++dp;
                    else if (s == "no-show")   ++dn;
                }
            }
            if (dc + dp + dn > 0)
                row(doctors[d]->getName(),
                    std::to_string(dc) + " | " +
                    std::to_string(dp) + " | " +
                    std::to_string(dn));
        }

        //  Patient Summary 
        row("", "");   
        row("--- PATIENT SUMMARY ---", "Outstanding Unpaid Amount");

        for (int p = 0; p < patients.size(); ++p)
        {
            float owed = 0.f;
            for (int i = 0; i < bills.size(); ++i)
                if (bills[i]->getPatientId() == patients[p]->getId() &&
                    bills[i]->getStatus() == "unpaid")
                    owed += bills[i]->getAmount();

            if (owed > 0.f)
                row(patients[p]->getName(), pkr(owed));
        }

        setStatus("Daily report for " + date);
    }
}

void GUI::tableClear()
{
    tableCols = 0;
    tableRows = 0;
    tableScroll = 0;
}

void GUI::tableSetHeaders(const std::string* headers, int count)
{
    tableClear();
    tableCols = std::min(count, MAX_COLS);
    for (int c = 0; c < tableCols; ++c) tableHeaders[c] = headers[c];
}

void GUI::tableAddRow(const std::string* row, int count)
{
    if (tableRows >= MAX_ROWS) return;
    int cc = std::min(count, MAX_COLS);
    if (cc > tableCols) tableCols = cc;
    for (int c = 0; c < cc; ++c)
        tableCells[tableCellIndex(tableRows, c)] = row[c];
    for (int c = cc; c < tableCols; ++c)
        tableCells[tableCellIndex(tableRows, c)].clear();
    ++tableRows;
}

void GUI::tablePopulateDoctors()
{
    tableClear();
    const std::string hdr[5] = { "ID", "Name", "Specialization", "Contact", "Fee" };
    tableSetHeaders(hdr, 5);
    for (int i = 0; i < doctors.size(); ++i)
    {
        const std::string row[5] = {
            std::to_string(doctors[i]->getId()),
            doctors[i]->getName(),
            doctors[i]->getSpecialization(),
            doctors[i]->getContact(),
            pkr(doctors[i]->getFee())
        };
        tableAddRow(row, 5);
    }
    if (tableRows == 0)
    {
        const std::string row[5] = { "-", "No doctors found", "-", "-", "-" };
        tableAddRow(row, 5);
    }
}

void GUI::tablePopulatePatients()
{
    tableClear();
    const std::string hdr[6] = { "ID", "Name", "Age", "Gender", "Contact", "Balance" };
    tableSetHeaders(hdr, 6);
    for (int i = 0; i < patients.size(); ++i)
    {
        const std::string row[6] = {
            std::to_string(patients[i]->getId()),
            patients[i]->getName(),
            std::to_string(patients[i]->getAge()),
            std::string(1, patients[i]->getGender()),
            patients[i]->getContact(),
            pkr(patients[i]->getBalance())
        };
        tableAddRow(row, 6);
    }
    if (tableRows == 0)
    {
        const std::string row[6] = { "-", "No patients found", "-", "-", "-", "-" };
        tableAddRow(row, 6);
    }
}

void GUI::tablePopulateAppointmentsForPatient()
{
    tableClear();
    const std::string hdr[5] = { "ID", "Doctor ID", "Date", "Time", "Status" };
    tableSetHeaders(hdr, 5);

    int* idx = new int[MAX_ROWS];
    int  idxCount = 0;
    for (int i = 0; i < appointments.size(); ++i)
        if (appointments[i]->getPatientId() == currentUserId)
            idx[idxCount++] = i;

    for (int a = 1; a < idxCount; ++a)
    {
        int key = idx[a], b = a - 1;
        std::string kkey = dateToSortKey(appointments[key]->getDate()) + appointments[key]->getTimeSlot();
        while (b >= 0 &&
            (dateToSortKey(appointments[idx[b]]->getDate()) + appointments[idx[b]]->getTimeSlot()) > kkey)
        {
            idx[b + 1] = idx[b]; --b;
        }
        idx[b + 1] = key;
    }

    for (int ii = 0; ii < idxCount; ++ii)
    {
        int i = idx[ii];
        const std::string row[5] = {
            std::to_string(appointments[i]->getId()),
            std::to_string(appointments[i]->getDoctorId()),
            appointments[i]->getDate(),
            appointments[i]->getTimeSlot(),
            appointments[i]->getStatus()
        };
        tableAddRow(row, 5);
    }
    delete[] idx;
    if (tableRows == 0)
    {
        const std::string row[5] = { "-", "-", "No appointments found", "-", "-" };
        tableAddRow(row, 5);
    }
}

void GUI::tablePopulatePrescriptionsForPatient()
{
    tableClear();
    const std::string hdr[5] = { "Rx ID", "Appt ID", "Date", "Medicines", "Notes" };
    tableSetHeaders(hdr, 5);

    int* idx = new int[MAX_ROWS];
    int  idxCount = 0;
    for (int i = 0; i < prescriptions.size(); ++i)
        if (prescriptions[i]->getPatientId() == currentUserId)
            idx[idxCount++] = i;

    for (int a = 1; a < idxCount; ++a)
    {
        int key = idx[a], b = a - 1;
        while (b >= 0 && dateToSortKey(prescriptions[idx[b]]->getDate()) <
            dateToSortKey(prescriptions[key]->getDate()))
        {
            idx[b + 1] = idx[b]; --b;
        }
        idx[b + 1] = key;
    }

    for (int ii = 0; ii < idxCount; ++ii)
    {
        int i = idx[ii];
        const std::string row[5] = {
            std::to_string(prescriptions[i]->getId()),
            std::to_string(prescriptions[i]->getAppointmentId()),
            prescriptions[i]->getDate(),
            prescriptions[i]->getMedicine(),
            prescriptions[i]->getNotes()
        };
        tableAddRow(row, 5);
    }
    delete[] idx;
    if (tableRows == 0)
    {
        const std::string row[5] = { "-", "-", "No medical records found", "-", "-" };
        tableAddRow(row, 5);
    }
}

void GUI::tablePopulateBillsForPatient(bool unpaidOnly)
{
    tableClear();
    const std::string hdr[5] = { "Bill ID", "Appt ID", "Amount", "Status", "Date" };
    tableSetHeaders(hdr, 5);
    for (int i = 0; i < bills.size(); ++i)
    {
        if (bills[i]->getPatientId() == currentUserId &&
            (!unpaidOnly || bills[i]->getStatus() == "unpaid"))
        {
            const std::string row[5] = {
                std::to_string(bills[i]->getId()),
                std::to_string(bills[i]->getAppointmentId()),
                pkr(bills[i]->getAmount()),
                bills[i]->getStatus(),
                bills[i]->getDate()
            };
            tableAddRow(row, 5);
        }
    }
    if (tableRows == 0)
    {
        const std::string row[5] = { "-", "-", "No bills found", "-", "-" };
        tableAddRow(row, 5);
    }
}

std::string GUI::todayDate()
{
    time_t now = time(nullptr);
    tm     t{};
#ifdef _WIN32
    localtime_s(&t, &now);
#else
    localtime_r(&now, &t);
#endif
    char buf[11];
    strftime(buf, sizeof(buf), "%d-%m-%Y", &t);
    return std::string(buf);
}

std::string GUI::pkr(float v)
{
    std::ostringstream ss;
    ss << "PKR " << std::fixed << std::setprecision(2) << v;
    return ss.str();
}

bool GUI::parseInt(const std::string& s, int& out)
{
    if (s.empty()) return false;
    std::istringstream ss(s);
    ss >> out;
    return !ss.fail() && ss.eof();
}

bool GUI::parseFloat(const std::string& s, float& out)
{
    if (s.empty()) return false;
    std::istringstream ss(s);
    ss >> out;
    return !ss.fail() && ss.eof();
}