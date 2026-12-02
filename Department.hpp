// Department.hpp
// A hospital department (e.g. Cardiology).
// AGGREGATION: a Department only holds POINTERS to doctors.
// The Hospital owns the doctors, so when a department is gone
// (or a doctor moves) the doctor objects still exist.
#ifndef DEPARTMENT_HPP
#define DEPARTMENT_HPP

#include <string>
#include "Constants.hpp"
using namespace std;

class Doctor;

class Department
{
private:
    string name;
    Doctor* doctors[MAX_DOCTORS_PER_DEPT];
    int doctorCount;

public:
    Department(); // needed because Hospital keeps an array of departments
    Department(string name);

    string getName() const;
    void setName(string newName);

    bool addDoctor(Doctor* doctor);
    bool removeDoctor(int doctorId); // only removes the pointer, does NOT delete the doctor
    bool hasDoctor(int doctorId) const;
    int getDoctorCount() const;
    Doctor* getDoctor(int index) const;

    void listDoctors() const;
};

#endif
