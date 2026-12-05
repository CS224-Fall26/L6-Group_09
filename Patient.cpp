#include "Patient.hpp"
#include "Utils.hpp"

Patient::Patient() : Person() // ": Person()" calls the PARENT constructor first (this gives the unique ID)
{
    address = "";
    bloodGroup = "";
    recordCount = 0;
}

Patient::Patient(string name, int age, string gender, string phone,
                 string address, string bloodGroup, string username, string password)
    : Person(name, age, gender, phone)
{
    this->address = address;
    this->bloodGroup = bloodGroup;
    account = Account(username, password); // create the owned account
    recordCount = 0;
}

string Patient::getAddress() const {
    return address;
}
string Patient::getBloodGroup() const {
    return bloodGroup;
}
string Patient::getUsername() const {
    return account.getUsername();
}
void Patient::setAddress(string newAddress) {
    address = newAddress;
}
void Patient::setBloodGroup(string newBloodGroup) {
    bloodGroup = newBloodGroup;
}

bool Patient::checkLogin(string username, string password) const // The Account object does the real checking
{
    return account.checkLogin(username, password);
}

bool Patient::addRecord(MedicalRecord record)
{
    if (recordCount >= MAX_RECORDS)
    {
        cout << "Cannot add record: this patient's record list is full." << endl;
        return false;
    }
    records[recordCount] = record;
    recordCount++;
    return true;
}

int Patient::getRecordCount() const
{
    return recordCount;
}

void Patient::viewHistory() const
{
    cout << endl << "--- Medical history of " << name << " ---" << endl;
    if (recordCount == 0)
    {
        cout << "No medical records yet." << endl;
        return;
    }
    for (int i = 0; i < recordCount; i++)
    {
        cout << "Record " << (i + 1) << ":" << endl;
        records[i].display();
        cout << endl;
    }
}

void Patient::viewPrescriptions() const
{
    cout << endl << "--- Prescriptions of " << name << " ---" << endl;
    if (recordCount == 0)
    {
        cout << "No prescriptions yet." << endl;
        return;
    }
    for (int i = 0; i < recordCount; i++)
    {
        cout << (i + 1) << ". " << records[i].getDate() << " | "
             << records[i].getDoctorName() << " | "
             << records[i].getPrescription() << endl;
        records[i].displayPrescription();
    }
}

string Patient::savePrescription(int index) const // Saves record number "index" (0 = first) as a text file. File name example: prescription_6_1.txt
{
    if (index < 0 || index >= recordCount)
    {
        cout << "Invalid record number." << endl;
        return "";
    }
    string fileName = "prescription_" + to_string(id) + "_" + to_string(index + 1) + ".txt";
    if (records[index].saveAsTextFile(fileName, name))
    {
        return fileName;
    }
    cout << "Could not create the file." << endl;
    return "";
}

void Patient::displayInfo() const
{
    cout << "----- Patient -----" << endl;
    cout << "ID          : " << id << endl;
    cout << "Name        : " << name << endl;
    cout << "Age         : " << age << endl;
    cout << "Gender      : " << gender << endl;
    cout << "Phone       : " << phone << endl;
    cout << "Address     : " << address << endl;
    cout << "Blood group : " << bloodGroup << endl;
    cout << "Username    : " << account.getUsername() << endl;
    cout << "Records     : " << recordCount << endl;
}

string Patient::getRole() const
{
    return "Patient";
}

void Patient::saveToFile(ofstream& out) const
{
    Person::saveToFile(out); // first save id, name, age, gender, phone
    out << address << endl;
    out << bloodGroup << endl;
    out << account.getUsername() << endl;
    out << account.getPassword() << endl;
    out << recordCount << endl;
    for (int i = 0; i < recordCount; i++)
    {
        records[i].saveToFile(out);
    }
}

void Patient::loadRecords(ifstream& in)
{
    int count = readInt(in);
    for (int i = 0; i < count; i++)
    {
        MedicalRecord record;
        record.loadFromFile(in);
        addRecord(record);
    }
}
