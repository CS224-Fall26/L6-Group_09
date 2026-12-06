// done by Ahmad
#include "MedicalRecord.hpp"
#include "Utils.hpp"
#include <iostream>

MedicalRecord::MedicalRecord()
{
    appointmentId = 0;
    date = "";
    doctorName = "";
    diagnosis = "";
}

MedicalRecord::MedicalRecord(int appointmentId, string date, string doctorName,string diagnosis, Prescription prescription)
{
    this->appointmentId = appointmentId;
    this->date = date;
    this->doctorName = doctorName;
    this->diagnosis = diagnosis;
    this->prescription = prescription;
}

int MedicalRecord::getAppointmentId() const {
    return appointmentId;
}
string MedicalRecord::getDate() const {
    return date;
}
string MedicalRecord::getDoctorName() const {
    return doctorName;
}
string MedicalRecord::getDiagnosis() const {
    return diagnosis;
}
string MedicalRecord::getPrescription() const {
    return prescription.getSummary();
}

void MedicalRecord::displayPrescription() const
{
    prescription.display(cout);
}

void MedicalRecord::display() const
{
    cout << "  Date         : " << date << "  (Appointment #" << appointmentId << ")" << endl;
    cout << "  Doctor       : " << doctorName << endl;
    cout << "  Diagnosis    : " << diagnosis << endl;
    cout << "  Prescription : "<< endl;
    prescription.display(cout);
}

// Writes a nicely formatted e-prescription into its own text file.
bool MedicalRecord::saveAsTextFile(string fileName, string patientName) const
{
    ofstream file(fileName.c_str());
    if (!file)
    {
        return false; // could not create the file
    }

    file << "========================================" << endl;
    file << "        HMS E-PRESCRIPTION" << endl;
    file << "========================================" << endl;
    file << "Patient       : " << patientName << endl;
    file << "Doctor        : " << doctorName << endl;
    file << "Date          : " << date << endl;
    file << "Appointment # : " << appointmentId << endl;
    file << "----------------------------------------" << endl;
    file << "Diagnosis     : " << diagnosis << endl;
    file << "Prescription  :" << endl;
    prescription.display(file);
    file << "========================================" <<endl;

    file.close();
    return true;
}

// Save: one value on each line
void MedicalRecord::saveToFile(ofstream& out) const
{
    out << appointmentId << "\n";
    out << date << "\n";
    out << doctorName << "\n";
    out << diagnosis << "\n";
    prescription.saveToFile(out);
}

// Load: read the values back in the SAME order we saved them
void MedicalRecord::loadFromFile(ifstream& in)
{
    appointmentId = readInt(in);
    date = readLine(in);
    doctorName = readLine(in);
    diagnosis = readLine(in);
    prescription.loadFromFile(in);
}
