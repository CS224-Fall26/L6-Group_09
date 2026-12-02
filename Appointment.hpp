// Appointment.hpp
// Represents one in-person appointment between a Patient and a Doctor.
//  - Association: points to one Patient, one Doctor, and the Receptionist
//    who booked it (they exist independently of the appointment).
//  - Composition: OWNS its Bill (created on completion, deleted with it).
//  - Function overloading: two versions of reschedule().
//  - Static member: nextId gives every appointment a unique ID.
//
// Status rules: "Scheduled" can become "Completed" or "Cancelled",
// and can never go back.
#ifndef APPOINTMENT_HPP
#define APPOINTMENT_HPP

#include <string>
#include <iostream>
#include <fstream>
using namespace std;

class Patient;
class Doctor;
class Receptionist;
class Bill;

class Appointment
{
private:
    int id; // 
    Patient* patient;
    Doctor* doctor;
    Receptionist* bookedBy; // receptionist who booked the appointment
    string date;
    string slot;
    string status;          // "Scheduled", "Completed" or "Cancelled"
    Bill* bill;             // nullptr until the appointment is completed

    static int nextId;

public:
    Appointment(Patient* patient, Doctor* doctor, Receptionist* bookedBy,
                string date, string slot);
    ~Appointment(); // deletes the bill it owns

    // ----- Getters -----
    int getId() const;
    Patient* getPatient() const;
    Doctor* getDoctor() const;
    Receptionist* getBookedBy() const;
    string getDate() const;
    string getSlot() const;
    string getStatus() const;
    bool hasBill() const;
    Bill* getBill() const;

    // ----- Used only when loading from file -----
    void setId(int newId);
    void setStatus(string newStatus);

    // ----- Appointment info -----
    string getType() const;
    void display() const;

    // ----- Function overloading -----
    bool reschedule(string newSlot);                 // same date, new slot
    bool reschedule(string newDate, string newSlot); // new date and slot

    bool cancel();
    bool complete(double consultationFee, double medicineCharges, double testCharges);

    // ----- Files -----
    void saveToFile(ofstream& out) const;
    void loadExtraFromFile(ifstream& in); // reads the bill if present
};

#endif
