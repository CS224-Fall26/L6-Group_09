#include "Receptionist.hpp"
#include "Patient.hpp"
#include "Doctor.hpp"
#include "Appointment.hpp"
#include "Bill.hpp"
// done by Ahmad

Receptionist::Receptionist() : Person()
{
    shift = "";
}

Receptionist::Receptionist(string name, int age, string gender, string phone, string shift)
    : Person(name, age, gender, phone)
{
    this->shift = shift;
}

string Receptionist::getShift() const {
    return shift;
}
void Receptionist::setShift(string newShift) {
    shift = newShift;
}

Patient* Receptionist::registerPatient(string name, int age, string gender, string phone,string address, string bloodGroup,string username, string password)
{
    // new creates the object in dynamic memory, the Hospital will store this pointer and delete it at the end of the program.
    Patient* patient = new Patient(name, age, gender, phone, address,bloodGroup, username, password);
    return patient;
}

Appointment* Receptionist::bookAppointment(Patient* patient, Doctor* doctor,string date, string slot)
{
    if ((!doctor->isSlotFree(date, slot)))
    {
        cout << "That slot is already booked for this doctor." << endl;
        return nullptr;
    }
    // "this" is the receptionist who booked it
    return new Appointment(patient, doctor, this, date, slot);
}

bool Receptionist::recordPayment(Bill* bill)
{
    return bill->payByCash();
}

void Receptionist::displayInfo() const
{
    cout << "----- Receptionist -----" << endl;
    cout << "ID     : " << id << endl;
    cout << "Name   : " << name << endl;
    cout << "Age    : " << age << endl;
    cout << "Gender : " << gender << endl;
    cout << "Phone  : " << phone << endl;
    cout << "Shift  : " << shift << endl;
}

string Receptionist::getRole() const
{
    return "Receptionist";
}

void Receptionist::saveToFile(ofstream& out) const
{
    Person::saveToFile(out);
    out << shift << endl;
}
