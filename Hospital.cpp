#include "OnlineAppointment.hpp"
#include "Hospital.hpp"
#include "Bill.hpp"
#include "Utils.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
// done by Ahmad

// The static pointer starts empty, getInstance() fills it the first time.
Hospital* Hospital::instance = nullptr;

Hospital::Hospital()
{
    name = "Object Oriented Hospital and disease methodologies";
    patientCount = 0;
    doctorCount = 0;
    receptionistCount = 0;
    departmentCount = 0;
    appointmentCount = 0;
}

Hospital* Hospital::getInstance()
{
    if (instance == nullptr)
    {
        instance = new Hospital(); // created only once
    }
    return instance;
}

void Hospital::destroyInstance()
{
    if (instance != nullptr)
    {
        delete instance;
        instance = nullptr;
    }
}

// The hospital owns everything it stores, so it deletes it all.
// Appointments are deleted first because they point to patients and doctors.
Hospital::~Hospital()
{
    for (int i = 0; i < appointmentCount; i++)
    {
        delete appointments[i]; // destructor also deletes the bill
    }
    for (int i = 0; i < patientCount; i++)
    {
        delete patients[i];
    }
    for (int i = 0; i < doctorCount; i++)
    {
        delete doctors[i];
    }
    for (int i = 0; i < receptionistCount; i++)
    {
        delete receptionists[i];
    }
}

string Hospital::getName() const
{
    return name;
}

bool Hospital::addPatient(Patient* patient)
{
    if (patientCount >= MAX_PATIENTS)
    {
        cout << "Hospital cannot hold more patients." << endl;
        return false;
    }
    patients[patientCount] = patient;
    patientCount++;
    return true;
}

// Overload 1: find by ID
Patient* Hospital::findPatient(int id)
{
    for (int i = 0; i < patientCount; i++)
    {
        if (patients[i]->getId() == id)
        {
            return patients[i];
        }
    }
    return nullptr; // not found
}

// Overload 2: find by name. Part of the name is enough ("Ali" finds "Ali Hassan").

Patient* Hospital::findPatient(string name)
{
    for (int i = 0; i < patientCount; i++)
    {
        if (patients[i]->getName().find(name) != string::npos)
        {
            return patients[i];
        }
    }
    return nullptr;
}

Patient* Hospital::findPatientByUsername(string username)
{
    for (int i = 0; i < patientCount; i++)
    {
        if (patients[i]->getUsername() == username)
        {
            return patients[i];
        }
    }
    return nullptr;
}

bool Hospital::isUsernameTaken(string username)
{
    if (findPatientByUsername(username) != nullptr)
    {
        return true;
    }
    return false;
}

void Hospital::listAllPatients()
{
    cout << endl;
    cout << "--- All patients ---" << endl;
    if (patientCount == 0)
    {
        cout << "No patients registered.\n";
    }
    for (int i = 0; i < patientCount; i++)
    {
        cout << "  " << *patients[i] << endl; // uses Person's operator<<
    }
}

// Overload 1: add a Doctor object that already exists
bool Hospital::addDoctor(Doctor* doctor)
{
    if (doctorCount >= MAX_DOCTORS)
    {
        cout << "Hospital cannot hold more doctors." << endl;
        return false;
    }
    Department* department = findDepartment(doctor->getDepartmentName());
    if (department == nullptr)
    {
        cout << "Department " << doctor->getDepartmentName() << " does not exist.\n";
        return false;
    }
    if (!department->addDoctor(doctor))
    {
        return false;
    }
    doctors[doctorCount] = doctor;
    doctorCount++;
    return true;
}

// Overload 2: give the details and the hospital creates the Doctor
Doctor* Hospital::addDoctor(string name, int age, string gender, string phone,string specialization, string departmentName, double fee)
{
    Doctor* doctor = new Doctor(name, age, gender, phone, specialization, departmentName, fee);
    if (addDoctor(doctor)) // calls overload 1
    {
        return doctor;
    }
    delete doctor; // could not add it, so free the memory
    return nullptr;
}

bool Hospital::removeDoctor(int doctorId)
{
    int index = -1;
    for (int i = 0; i < doctorCount; i++)
    {
        if (doctors[i]->getId() == doctorId)
        {
            index = i;
        }
    }
    if (index == -1)
    {
        cout << "No doctor with that ID." << endl;
        return false;
    }

    // Appointments point to this doctor, so we cannot delete him/her.
    if (doctors[index]->getAppointmentCount() > 0)
    {
        cout << "Cannot remove: this doctor has appointments on record.\n";
        return false;
    }

    Department* department = findDepartment(doctors[index]->getDepartmentName());
    if (department != nullptr)
    {
        department->removeDoctor(doctorId);
    }

    delete doctors[index];

    // shift the rest of the array left
    for (int i = index; i < doctorCount - 1; i++)
    {
        doctors[i] = doctors[i + 1];
    }
    doctorCount--;
    cout << "Doctor removed." << endl;
    return true;
}

bool Hospital::moveDoctor(int doctorId, string newDepartmentName)
{
    Doctor* doctor = findDoctor(doctorId);
    if (doctor == nullptr)
    {
        cout << "No doctor with that ID." << endl;
        return false;
    }
    Department* newDepartment = findDepartment(newDepartmentName);
    if (newDepartment == nullptr)
    {
        cout << "That department does not exist." << endl;
        return false;
    }
    if (doctor->getDepartmentName() == newDepartmentName)
    {
        cout << "The doctor is already in that department." << endl;
        return false;
    }

    Department* oldDepartment = findDepartment(doctor->getDepartmentName());
    if (!newDepartment->addDoctor(doctor))
    {
        return false;
    }
    if (oldDepartment != nullptr)
    {
        oldDepartment->removeDoctor(doctorId);
    }
    doctor->setDepartmentName(newDepartmentName);
    cout << "Dr. " << doctor->getName() << " moved to " << newDepartmentName << "." << endl;
    return true;
}

Doctor* Hospital::findDoctor(int id)
{
    for (int i = 0; i < doctorCount; i++)
    {
        if (doctors[i]->getId() == id)
        {
            return doctors[i];
        }
    }
    return nullptr;
}

void Hospital::listAllDoctors()
{   
    cout << endl;
    cout << "--- All doctors ---" << endl;
    if (doctorCount == 0)
    {
        cout << "No doctors." << endl;
    }
    for (int i = 0; i < doctorCount; i++)
    {
        cout << "  ID " << doctors[i]->getId() << " | Dr. " << doctors[i]->getName() << " | " << doctors[i]->getDepartmentName()<< " | " << doctors[i]->getSpecialization() << endl;
    }
}

void Hospital::listDoctorsByDepartment(string departmentName)
{
    Department* department = findDepartment(departmentName);
    if (department == nullptr)
    {
        cout << "No department called " << departmentName << "." << endl;
        return;
    }
    department->listDoctors();
}

bool Hospital::addReceptionist(Receptionist* receptionist)
{
    if (receptionistCount >= MAX_RECEPTIONISTS)
    {
        cout << "Hospital cannot hold more receptionists." << endl;
        return false;
    }
    receptionists[receptionistCount] = receptionist;
    receptionistCount++;
    return true;
}

Receptionist* Hospital::findReceptionist(int id)
{
    for (int i = 0; i < receptionistCount; i++)
    {
        if (receptionists[i]->getId() == id)
        {
            return receptionists[i];
        }
    }
    return nullptr;
}

bool Hospital::addDepartment(string departmentName)
{
    if (departmentName == "")
    {
        cout << "Department name cannot be empty." << endl;
        return false;
    }
    if (findDepartment(departmentName) != nullptr)
    {
        cout << "That department already exists." << endl;
        return false;
    }
    if (departmentCount >= MAX_DEPARTMENTS)
    {
        cout << "Cannot add more departments." << endl;
        return false;
    }
    departments[departmentCount] = Department(departmentName);
    departmentCount++;
    return true;
}

Department* Hospital::findDepartment(string departmentName)
{
    for (int i = 0; i < departmentCount; i++)
    {
        if (departments[i].getName() == departmentName)
        {
            return &departments[i]; // & gives the address (a pointer)
        }
    }
    return nullptr;
}

Department* Hospital::getDepartment(int index)
{
    if (index < 0 || index >= departmentCount)
    {
        return nullptr;
    }
    return &departments[index];
}

int Hospital::getDepartmentCount() const
{
    return departmentCount;
}

void Hospital::listDepartments()
{   
    cout <<  endl;
    cout << "--- Departments ---" << endl;
    for (int i = 0; i < departmentCount; i++)
    {
        cout << "  " << (i + 1) << ". " << departments[i].getName() << " (" << departments[i].getDoctorCount() << " doctors)" << endl;
    }
}

// Stores the appointment AND puts it in the doctor's schedule
bool Hospital::addAppointment(Appointment* appointment)
{
    if (appointmentCount >= MAX_APPOINTMENTS)
    {
        cout << "Hospital cannot hold more appointments." << endl;
        return false;
    }
    if (!appointment->getDoctor()->addAppointment(appointment))
    {
        return false;
    }
    appointments[appointmentCount] = appointment;
    appointmentCount++;
    return true;
}

Appointment* Hospital::findAppointment(int id)
{
    for (int i = 0; i < appointmentCount; i++)
    {
        if (appointments[i]->getId() == id)
        {
            return appointments[i];
        }
    }
    return nullptr;
}

void Hospital::listAllAppointments()
{   
    cout <<  endl;
    cout << "--- All appointments ---" << endl;
    if (appointmentCount == 0)
    {
        cout << "No appointments." << endl;
    }
    for (int i = 0; i < appointmentCount; i++)
    {
        appointments[i]->display();
        cout << endl;
    }
}

void Hospital::listAppointmentsOfPatient(Patient* patient)
{   
    cout << endl;
    cout << "--- Appointments of " << patient->getName() << " ---" <<endl;
    int found = 0;
    for (int i = 0; i < appointmentCount; i++)
    {
        // operator== compares the patient IDs
        if (*appointments[i]->getPatient() == *patient)
        {
            appointments[i]->display();
            cout << endl;
            found++;
        }
    }
    if (found == 0)
    {
        cout << "No appointments." << endl;
    }
}

void Hospital::listBillsOfPatient(Patient* patient)
{   
    cout << endl;
    cout << "--- Bills of " << patient->getName() << " ---" << endl;
    int found = 0;
    for (int i = 0; i < appointmentCount; i++)
    {
        if (*appointments[i]->getPatient() == *patient && appointments[i]->hasBill())
        {
            cout << *appointments[i]->getBill(); 
            found++;
        }
    }
    if (found == 0)
    {
        cout << "No bills." << endl;
    }
}

void Hospital::displayAllPeople()
{
    Person* person = nullptr;

    printTitle("ALL PEOPLE IN THE HOSPITAL");
    for (int i = 0; i < doctorCount; i++)
    {
        person = doctors[i];   // a Doctor* fits into a Person*
        person->displayInfo(); // runs Doctor::displayInfo()
        cout << endl;
    }
    for (int i = 0; i < receptionistCount; i++)
    {
        person = receptionists[i];
        person->displayInfo(); // runs Receptionist::displayInfo()
        cout << endl;
    }
    for (int i = 0; i < patientCount; i++)
    {
        person = patients[i];
        person->displayInfo(); // runs Patient::displayInfo()
        cout << endl;
    }
}

void Hospital::showSummary()
{
    int scheduled = 0;
    int completed = 0;
    int cancelled = 0;
    int unpaidCount = 0;
    double unpaidTotal = 0;
    double paidTotal = 0;

    for (int i = 0; i < appointmentCount; i++)
    {
        Appointment* a = appointments[i];

        if (a->getStatus() == "Scheduled") scheduled++;
        else if (a->getStatus() == "Completed") completed++;
        else if (a->getStatus() == "Cancelled") cancelled++;


        if (a->hasBill())
        {
            if (a->getBill()->isPaid())
            {
                paidTotal = paidTotal + a->getBill()->getTotal();
            }
            else
            {
                unpaidTotal = unpaidTotal + a->getBill()->getTotal();
                unpaidCount++;
            }
        }
    }

    cout << fixed << setprecision(2);
    printTitle("HOSPITAL SUMMARY - " + name);
    cout << "Patients        : " << patientCount << endl;
    cout << "Doctors         : " << doctorCount << endl;
    cout << "Receptionists   : " << receptionistCount << endl;
    cout << "Departments     : " << departmentCount << endl;
    cout << "Appointments    : " << appointmentCount << endl;
    cout << "   Scheduled    : " << scheduled << endl;
    cout << "   Completed    : " << completed << endl;
    cout << "   Cancelled    : " << cancelled << endl;
    cout << "Unpaid bills    : " << unpaidCount << "  (total Rs " << unpaidTotal << ")" << endl;
    cout << "Money collected : Rs " << paidTotal << endl;
    cout << endl;
    cout << "Appointments per doctor:" << endl;
    for (int i = 0; i < doctorCount; i++)
    {
        cout << "  Dr. " << doctors[i]->getName() << " : "<< doctors[i]->getAppointmentCount() << endl;
    }
}

void Hospital::saveData()
{
    saveDepartments();
    saveDoctors();
    saveReceptionists();
    savePatients();
    saveAppointments();
    cout << "All data saved to text files." << endl;
}

void Hospital::saveDepartments()
{
    ofstream out("departments.txt");
    out << departmentCount << endl;
    for (int i = 0; i < departmentCount; i++)
    {
        out << departments[i].getName() << endl;
    }
    out.close();
}

void Hospital::saveDoctors()
{
    ofstream out("doctors.txt");
    out << fixed << setprecision(2);
    out << doctorCount << endl;
    for (int i = 0; i < doctorCount; i++)
    {
        doctors[i]->saveToFile(out);
    }
    out.close();
}

void Hospital::saveReceptionists()
{
    ofstream out("receptionists.txt");
    out << receptionistCount << endl;
    for (int i = 0; i < receptionistCount; i++)
    {
        receptionists[i]->saveToFile(out);
    }
    out.close();
}

void Hospital::savePatients()
{
    ofstream out("patients.txt");
    out << patientCount << endl;
    for (int i = 0; i < patientCount; i++)
    {
        patients[i]->saveToFile(out);
    }
    out.close();
}

void Hospital::saveAppointments()
{
    ofstream out("appointments.txt");
    out << fixed << setprecision(2);
    out << "HMS-APPOINTMENTS-2" << endl;
    out << appointmentCount << endl;
    for (int i = 0; i < appointmentCount; i++)
    {
        appointments[i]->saveToFile(out);
    }
    out.close();
}

void Hospital::loadData()
{
    ifstream test("departments.txt");
    if (!test)
    {
        // First run: no files yet
        cout << "No saved data found. Creating sample data..." << endl;
        createSampleData();
        return;
    }
    test.close();

    // Order matters here: departments before doctors and people before appointments (appointments point to people).
    loadDepartments();
    loadDoctors();
    loadReceptionists();
    loadPatients();
    loadAppointments();
    cout << "Data loaded from text files." << endl;
}

void Hospital::loadDepartments()
{
    ifstream in("departments.txt");
    if (!in) return;
    int count = readInt(in);
    for (int i = 0; i < count; i++)
    {
        addDepartment(readLine(in));
    }
}

void Hospital::loadDoctors()
{
    ifstream in("doctors.txt");
    if (!in) return;
    int count = readInt(in);
    for (int i = 0; i < count; i++)
    {
        int id = readInt(in);
        string doctorName = readLine(in);
        int age = readInt(in);
        string gender = readLine(in);
        string phone = readLine(in);
        string specialization = readLine(in);
        string departmentName = readLine(in);
        double fee = readDouble(in);

        Doctor* doctor = new Doctor(doctorName, age, gender, phone, specialization, departmentName, fee);
        doctor->setId(id); // give back the saved ID
        if (!addDoctor(doctor))
        {
            delete doctor;
        }
    }
}

void Hospital::loadReceptionists()
{
    ifstream in("receptionists.txt");
    if (!in) return;
    int count = readInt(in);
    for (int i = 0; i < count; i++)
    {
        int id = readInt(in);
        string receptionistName = readLine(in);
        int age = readInt(in);
        string gender = readLine(in);
        string phone = readLine(in);
        string shift = readLine(in);

        Receptionist* receptionist = new Receptionist(receptionistName, age, gender, phone, shift);
        receptionist->setId(id);
        if (!addReceptionist(receptionist))
        {
            delete receptionist;
        }
    }
}

void Hospital::loadPatients()
{
    ifstream in("patients.txt");
    if (!in) return;
    int count = readInt(in);
    for (int i = 0; i < count; i++)
    {
        int id = readInt(in);
        string patientName = readLine(in);
        int age = readInt(in);
        string gender = readLine(in);
        string phone = readLine(in);
        string address = readLine(in);
        string bloodGroup = readLine(in);
        string username = readLine(in);
        string password = readLine(in);

        Patient* patient = new Patient(patientName, age, gender, phone,address, bloodGroup, username, password);
        patient->setId(id);
        patient->loadRecords(in); // reads the medical records
        if (!addPatient(patient))
        {
            delete patient;
        }
    }
}

void Hospital::loadAppointments()
{
    ifstream in("appointments.txt");
    if (!in) return;
    bool hasChat = readLine(in) == "HMS-APPOINTMENTS-2";
    if (!hasChat) in.seekg(0);
    int count = readInt(in);
    for (int i = 0; i < count; i++)
    {
        // Read the appointment fields in the same order as Appointment::saveToFile
        int id = readInt(in);
        int patientId = readInt(in);
        int doctorId = readInt(in);
        int receptionistId = readInt(in);
        string date = readLine(in);
        string slot = readLine(in);
        string status = readLine(in);

        Patient* patient = findPatient(patientId);
        Doctor* doctor = findDoctor(doctorId);
        Receptionist* receptionist = findReceptionist(receptionistId); // nullptr if 0

        Appointment* appointment;
        if (receptionistId == 0) appointment = new OnlineAppointment(patient, doctor, date, slot);
        else appointment = new Appointment(patient, doctor, receptionist, date, slot);
        appointment->setId(id);
        appointment->setStatus(status);
        if (hasChat) appointment->loadExtraFromFile(in);
        else appointment->Appointment::loadExtraFromFile(in); // reads the bill if the appointment has one

        // If the patient or doctor is missing, the data is broken: skip it
        if (patient == nullptr || doctor == nullptr || !addAppointment(appointment))
        {
            delete appointment;
        }
    }
}

//                    SAMPLE DATA (first run only)
void Hospital::createSampleData()
{
    addDepartment("Cardiology");
    addDepartment("Pediatrics");
    addDepartment("General Medicine");
    addDepartment("Orthopedics");
    Doctor* d1 = addDoctor("Ayesha Khan", 45, "Female", "03001112233", "Heart Specialist", "Cardiology", 2500);
    Doctor* d2 = addDoctor("Bilal Ahmed", 38, "Male", "03004445566", "Child Specialist", "Pediatrics", 1800);
    Doctor* d3 = addDoctor("Sara Malik", 33, "Female", "03007778899", "Family Physician", "General Medicine", 1500);
    Doctor* d4 = addDoctor("Usman Raza", 50, "Male", "03009990011", "Bone Specialist", "Orthopedics", 2200);
    Receptionist* r1 = new Receptionist("Hina Shah", 28, "Female", "03211234567", "Morning");
    addReceptionist(r1);
    Patient* p1 = new Patient("Ali Hassan", 30, "Male", "03331234567","Gulshan-e-Iqbal, Karachi", "B+", "ali", "ali123");
    addPatient(p1);
    cout << endl;
    cout << "Sample logins you can use:" << endl;
    cout << "  Receptionist ID : " << r1->getId() << "  (" << r1->getName() << ")" << endl;
    cout << "  Doctor IDs      : " << d1->getId() << ", " << d2->getId() << ", "
         << d3->getId() << ", " << d4->getId() << endl;
    cout << "  Patient         : username ali, password ali123" << endl;
}
