// Appointment.cpp
#include "Appointment.hpp"
#include "Patient.hpp"
#include "Doctor.hpp"
#include "Receptionist.hpp"
#include "Bill.hpp"
#include "Utils.hpp"

int Appointment::nextId = 1;

Appointment::Appointment(Patient* patient, Doctor* doctor, Receptionist* bookedBy,
                         string date, string slot)
{
    id = nextId;
    nextId++;
    this->patient = patient;
    this->doctor = doctor;
    this->bookedBy = bookedBy;
    this->date = date;
    this->slot = slot;
    status = "Scheduled"; // every new appointment starts as Scheduled
    bill = nullptr;       // no bill yet
}

// The appointment owns its bill, so it deletes it.
// (Patient, Doctor and Receptionist are NOT deleted: we only point to them.)
Appointment::~Appointment()
{
    if (bill != nullptr)
    {
        delete bill;
        bill = nullptr;
    }
}

// ----- Getters -----
int Appointment::getId() const {
    return id;
}
Patient* Appointment::getPatient() const {
    return patient;
}
Doctor* Appointment::getDoctor() const {
    return doctor;
}
Receptionist* Appointment::getBookedBy() const {
    return bookedBy;
}
string Appointment::getDate() const {
    return date;
}
string Appointment::getSlot() const {
    return slot;
}
string Appointment::getStatus() const {
    return status;
}
Bill* Appointment::getBill() const {
    return bill;
}

bool Appointment::hasBill() const
{
    return bill != nullptr;
}

// ----- Setters used while loading -----
void Appointment::setId(int newId)
{
    id = newId;
    if (newId >= nextId)
    {
        nextId = newId + 1;
    }
}

void Appointment::setStatus(string newStatus)
{
    status = newStatus;
}

// ----- Appointment info -----
string Appointment::getType() const
{
    return "In-Person";
}

void Appointment::display() const
{
    cout << "Appointment #" << id << " [" << getType() << "]\n";
    cout << "  Patient : " << patient->getName() << " (ID " << patient->getId() << ")\n";
    cout << "  Doctor  : Dr. " << doctor->getName() << " (" << doctor->getDepartmentName() << ")\n";
    cout << "  Date    : " << date << "   Slot: " << slot << "\n";
    cout << "  Status  : " << status << "\n";
    if (bookedBy != nullptr)
    {
        cout << "  Booked by receptionist: " << bookedBy->getName() << "\n";
    }
}

// ----- Overload 1: keep the same date, change only the slot -----
bool Appointment::reschedule(string newSlot)
{
    return reschedule(date, newSlot); // re-use overload 2
}

// ----- Overload 2: change the date and the slot -----
bool Appointment::reschedule(string newDate, string newSlot)
{
    if (status != "Scheduled")
    {
        cout << "Only a Scheduled appointment can be rescheduled.\n";
        return false;
    }
    if (newDate == date && newSlot == slot)
    {
        cout << "That is already the time of this appointment.\n";
        return false;
    }
    if (!doctor->isSlotFree(newDate, newSlot))
    {
        cout << "The doctor is already booked at that time.\n";
        return false;
    }
    // The old slot becomes free automatically, because the doctor
    // checks the date/slot stored inside each appointment.
    date = newDate;
    slot = newSlot;
    cout << "Appointment moved to " << date << " at " << slot << ".\n";
    return true;
}

bool Appointment::cancel()
{
    if (status != "Scheduled")
    {
        cout << "Only a Scheduled appointment can be cancelled.\n";
        return false;
    }
    status = "Cancelled"; // cancelled appointments never get a bill
    cout << "Appointment #" << id << " cancelled.\n";
    return true;
}

// Marks the appointment as Completed and creates its bill.
bool Appointment::complete(double consultationFee, double medicineCharges, double testCharges)
{
    if (status != "Scheduled")
    {
        cout << "Only a Scheduled appointment can be completed.\n";
        return false;
    }
    status = "Completed";

    bill = new Bill(id); // composition: the appointment creates its own bill
    bill->addCharge("Consultation fee", consultationFee);
    if (medicineCharges > 0)
    {
        bill->addCharge("Medicines", medicineCharges);
    }
    if (testCharges > 0)
    {
        bill->addCharge("Tests", testCharges);
    }
    return true;
}

// ------------------------------------------------------------
// Save order (one value per line):
// id, patientId, doctorId, receptionistId (0 = none),
// date, slot, status, hasBill (1/0), [bill data]
// ------------------------------------------------------------
void Appointment::saveToFile(ofstream& out) const
{
    out << id << "\n";
    out << patient->getId() << "\n";
    out << doctor->getId() << "\n";
    if (bookedBy != nullptr)
    {
        out << bookedBy->getId() << "\n";
    }
    else
    {
        out << 0 << "\n";
    }
    out << date << "\n";
    out << slot << "\n";
    out << status << "\n";

    if (bill != nullptr)
    {
        out << 1 << "\n";
        bill->saveToFile(out);
    }
    else
    {
        out << 0 << "\n";
    }
}

// The Hospital reads the first part (ids, date, slot, status).
// This function reads the rest: the bill if the appointment has one.
void Appointment::loadExtraFromFile(ifstream& in)
{
    int hasBillValue = readInt(in);
    if (hasBillValue == 1)
    {
        bill = new Bill(id);
        bill->loadFromFile(in);
    }
}
