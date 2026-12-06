// A Receptionist is a Person (inheritance).
// Registers patients, books appointments and records bill payments.
#ifndef RECEPTIONIST_HPP
#define RECEPTIONIST_HPP
#include "Person.hpp"

class Patient;
class Doctor;
class Appointment;
class Bill;

class Receptionist : public Person
{
private:
    string shift; 
public:
    Receptionist();
    Receptionist(string name, int age, string gender, string phone, string shift);
    string getShift() const;
    void setShift(string newShift);
    // Creates a new Patient object with the given details
    Patient* registerPatient(string name, int age, string gender, string phone, string address, string bloodGroup,string username, string password);
    // Creates a new in-person appointment (nullptr if the slot is taken)
    Appointment* bookAppointment(Patient* patient, Doctor* doctor, string date, string slot);
    // Marks a bill as paid in cash at the counter
    bool recordPayment(Bill* bill);
    void displayInfo() const override;
    string getRole() const override;
    void saveToFile(ofstream& out) const override;
};

#endif
