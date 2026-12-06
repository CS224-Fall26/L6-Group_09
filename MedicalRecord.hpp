// One visit's diagnosis and prescription.
// A Patient owns an array of MedicalRecord objects (composition).
#ifndef MEDICALRECORD_HPP
#define MEDICALRECORD_HPP

#include "Prescription.hpp"
#include <string>
#include <fstream>
using namespace std;

class MedicalRecord
{
private:
    int appointmentId;     // which appointment this record came from
    string date;
    string doctorName;
    string diagnosis;
    Prescription prescription; // composition: record owns its prescription

public:
    MedicalRecord(); 
    MedicalRecord(int appointmentId, string date, string doctorName,string diagnosis, Prescription prescription);
    int getAppointmentId() const;
    string getDate() const;
    string getDoctorName() const;
    string getDiagnosis() const;
    string getPrescription() const;
    void displayPrescription() const;
    void display() const;
    // Saves this record as an e-prescription text file the patient can keep
    bool saveAsTextFile(string fileName, string patientName) const;
    // Save and load the record inside patients.txt
    void saveToFile(ofstream& out) const;
    void loadFromFile(ifstream& in);
};

#endif
