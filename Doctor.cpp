// Doctor.cpp
#include "Doctor.hpp"
#include "Appointment.hpp"
#include "Patient.hpp"
#include "MedicalRecord.hpp"

Doctor::Doctor() : Person()
{
    specialization = "";
    departmentName = "";
    consultationFee = 0;
    appointmentCount = 0;
}

Doctor::Doctor(string name, int age, string gender, string phone,
               string specialization, string departmentName, double consultationFee)
    : Person(name, age, gender, phone)
{
    this->specialization = specialization;
    this->departmentName = departmentName;
    this->consultationFee = consultationFee;
    appointmentCount = 0;
}

// ----- Getters / setters -----
string Doctor::getSpecialization() const {
    return specialization;
}
string Doctor::getDepartmentName() const {
    return departmentName;
}
double Doctor::getConsultationFee() const {
    return consultationFee;
}
void Doctor::setSpecialization(string newSpecialization) {
    specialization = newSpecialization;
}
void Doctor::setDepartmentName(string newDepartmentName) {
    departmentName = newDepartmentName;
}
void Doctor::setConsultationFee(double newFee) {
    consultationFee = newFee;
}

// ------------------------------------------------------------
// A slot is free if NO "Scheduled" appointment of this doctor
// has the same date and slot. Cancelled / completed ones don't block it.
// ------------------------------------------------------------
bool Doctor::isSlotFree(string date, string slot) const
{
    for (int i = 0; i < appointmentCount; i++)
    {
        Appointment* a = appointments[i];
        if (a->getStatus() == "Scheduled" && a->getDate() == date && a->getSlot() == slot)
        {
            return false;
        }
    }
    return true;
}

// Prints all slots of a day, e.g.  "2. 10:00 AM  (booked)"
void Doctor::showSlots(string date) const
{
    cout << "Slots for Dr. " << name << " on " << date << ":\n";
    for (int i = 0; i < SLOT_COUNT; i++)
    {
        cout << "  " << (i + 1) << ". " << SLOTS[i];
        if (isSlotFree(date, SLOTS[i]))
        {
            cout << "  (free)\n";
        }
        else
        {
            cout << "  (booked)\n";
        }
    }
}

bool Doctor::addAppointment(Appointment* appointment)
{
    if (appointmentCount >= MAX_DOCTOR_APPOINTMENTS)
    {
        cout << "This doctor's schedule is full.\n";
        return false;
    }
    appointments[appointmentCount] = appointment;
    appointmentCount++;
    return true;
}

int Doctor::getAppointmentCount() const
{
    return appointmentCount;
}

void Doctor::viewSchedule() const
{
    cout << "\n--- Schedule of Dr. " << name << " ---\n";
    if (appointmentCount == 0)
    {
        cout << "No appointments.\n";
        return;
    }
    for (int i = 0; i < appointmentCount; i++)
    {
        appointments[i]->display();
        cout << "\n";
    }
}

void Doctor::viewPatientHistory(Patient* patient) const
{
    patient->viewHistory();
}

// ------------------------------------------------------------
// The doctor records a diagnosis + prescription:
//   1. a MedicalRecord is added to the patient
//   2. the appointment becomes "Completed" and makes its bill
// ------------------------------------------------------------
bool Doctor::conductConsultation(Appointment* appointment, string diagnosis,
                                 string prescription, double medicineCharges, double testCharges)
{
    // operator== from Person compares the IDs of the two doctors
    if (!(*appointment->getDoctor() == *this))
    {
        cout << "This appointment belongs to another doctor.\n";
        return false;
    }
    if (appointment->getStatus() != "Scheduled")
    {
        cout << "Only a Scheduled appointment can be completed.\n";
        return false;
    }

    MedicalRecord record(appointment->getId(), appointment->getDate(),
                         "Dr. " + name, diagnosis, prescription);

    Patient* patient = appointment->getPatient();
    if (!patient->addRecord(record))
    {
        return false;
    }

    // complete() changes status and creates the bill
    return appointment->complete(consultationFee, medicineCharges, testCharges);
}

// ----- Overridden functions -----
void Doctor::displayInfo() const
{
    cout << "----- Doctor -----\n";
    cout << "ID             : " << id << "\n";
    cout << "Name           : Dr. " << name << "\n";
    cout << "Age            : " << age << "\n";
    cout << "Gender         : " << gender << "\n";
    cout << "Phone          : " << phone << "\n";
    cout << "Specialization : " << specialization << "\n";
    cout << "Department     : " << departmentName << "\n";
    cout << "Fee            : Rs " << consultationFee << "\n";
    cout << "Appointments   : " << appointmentCount << "\n";
}

string Doctor::getRole() const
{
    return "Doctor";
}

void Doctor::saveToFile(ofstream& out) const
{
    Person::saveToFile(out); // id, name, age, gender, phone
    out << specialization << "\n";
    out << departmentName << "\n";
    out << consultationFee << "\n";
    // Appointments are saved in appointments.txt, not here.
}
