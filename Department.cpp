// done by Ahmad
#include "Department.hpp"
#include "Doctor.hpp"
#include <iostream>

Department::Department()
{
    name = "";
    doctorCount = 0;
}

Department::Department(string name)
{
    this->name = name;
    doctorCount = 0;
}

string Department::getName() const {
    return name;
}
void Department::setName(string newName) {
    name = newName;
}

bool Department::addDoctor(Doctor* doctor)
{
    if (doctorCount >= MAX_DOCTORS_PER_DEPT)
    {
        cout << "Department " << name << " is full. " << endl;
        return false;
    }
    if (hasDoctor(doctor->getId()))
    {
        return false; // already here
    }
    doctors[doctorCount] = doctor;
    doctorCount++;
    return true;
}

// Removes the doctor's pointer and shifts the others left to fill the gap.
// Example: [A, B, C] remove B  ->  [A, C]
bool Department::removeDoctor(int doctorId)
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
        return false; 
    }
    for (int i = index; i < doctorCount - 1; i++)
    {
        doctors[i] = doctors[i + 1];
    }
    doctorCount--;
    return true;
}

bool Department::hasDoctor(int doctorId) const
{
    for (int i = 0; i < doctorCount; i++)
    {
        if (doctors[i]->getId() == doctorId)
        {
            return true;
        }
    }
    return false;
}

int Department::getDoctorCount() const
{
    return doctorCount;
}

Doctor* Department::getDoctor(int index) const
{
    if (index < 0 || index >= doctorCount)
    {
        return nullptr;
    }
    return doctors[index];
}

void Department::listDoctors() const
{   
    cout << endl;
    cout << "Doctors in " << name << ": " << endl;
    if (doctorCount == 0)
    {
        cout << "  (no doctors yet) " << endl;
        return;
    }
    for (int i = 0; i < doctorCount; i++)
    {
        cout << "  ID " << doctors[i]->getId()
             << " | Dr. " << doctors[i]->getName()
             << " | " << doctors[i]->getSpecialization()
             << " | Fee Rs " << doctors[i]->getConsultationFee() << endl;
    }
}
