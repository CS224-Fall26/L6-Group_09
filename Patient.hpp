#ifndef PATIENT_HPP
#define PATIENT_HPP

#include "Person.hpp"
#include "Account.hpp"
#include "MedicalRecord.hpp"
#include "Constants.hpp"

class Patient : public Person // A Patient IS A Person (inheritance). A Patient OWNS (composition): one Account (username + password) an array of MedicalRecord objects
{
private:
    string address;
    string bloodGroup;
    Account account; // composition: owned object

    MedicalRecord records[MAX_RECORDS]; // composition: owned array of records
    int recordCount; // how many records are filled

public:
    Patient();
    Patient(string name, int age, string gender, string phone,string address, string bloodGroup, string username, string password);

    string getAddress() const;
    string getBloodGroup() const;
    string getUsername() const;
    void setAddress(string newAddress);
    void setBloodGroup(string newBloodGroup);

    bool checkLogin(string username, string password) const;

    bool addRecord(MedicalRecord record);
    int getRecordCount() const;
    void viewHistory() const; // prints all records in full
    void viewPrescriptions() const; // prints a short numbered list
    string savePrescription(int index) const; // returns file name, or  on failure

    void displayInfo() const override;
    string getRole() const override;
    void saveToFile(ofstream& out) const override;

    void loadRecords(ifstream& in);
};

#endif
