// The one hospital that stores everything (Singleton)
// Singleton pattern: the constructor is private, so nobody can write "Hospital h;". Instead everyone calls Hospital::getInstance(), which always returns the same single hospital.
// Dynamic memory: the Hospital creates people and appointments with "new" (or receives them) and deletes all of them in its destructor.
#ifndef HOSPITAL_HPP
#define HOSPITAL_HPP
#include <string>
#include "Constants.hpp"
#include "Patient.hpp"
#include "Doctor.hpp"
#include "Receptionist.hpp"
#include "Department.hpp"
#include "Appointment.hpp"
using namespace std;

class Hospital
{
private:
    static Hospital* instance; // the single hospital object
    string name;
    // Each array stores pointers, the count says how many are used.
    Patient* patients[MAX_PATIENTS];
    int patientCount;
    Doctor* doctors[MAX_DOCTORS];
    int doctorCount;
    Receptionist* receptionists[MAX_RECEPTIONISTS];
    int receptionistCount;
    Department departments[MAX_DEPARTMENTS]; // real objects (not pointers) because they are small and fixed-size
    int departmentCount;
    Appointment* appointments[MAX_APPOINTMENTS];
    int appointmentCount;
    Hospital(); // private constructor (Singleton)

    // Helpers for loading and saving each file 
    void saveDepartments();
    void saveDoctors();
    void saveReceptionists();
    void savePatients();
    void saveAppointments();
    void loadDepartments();
    void loadDoctors();
    void loadReceptionists();
    void loadPatients();
    void loadAppointments();

public:
    //  Singleton access
    static Hospital* getInstance();
    static void destroyInstance();
    ~Hospital();
    // Copying is not allowed, so there is only ever one owner of the data
    Hospital(const Hospital& other) = delete;
    Hospital& operator=(const Hospital& other) = delete;
    string getName() const;
    //  Patients
    bool addPatient(Patient* patient);
    Patient* findPatient(int id);          // overload 1: by ID
    Patient* findPatient(string name);     // overload 2: by name (first match)
    Patient* findPatientByUsername(string username);
    bool isUsernameTaken(string username);
    void listAllPatients();

    bool addDoctor(Doctor* doctor);        // overload 1: an existing Doctor object
    Doctor* addDoctor(string name, int age, string gender, string phone,string specialization, string departmentName, double fee); // overload 2
    bool removeDoctor(int doctorId);
    bool moveDoctor(int doctorId, string newDepartmentName);
    Doctor* findDoctor(int id);
    void listAllDoctors();
    void listDoctorsByDepartment(string departmentName);

    bool addReceptionist(Receptionist* receptionist);
    Receptionist* findReceptionist(int id);

    bool addDepartment(string departmentName);
    Department* findDepartment(string departmentName);
    Department* getDepartment(int index);
    int getDepartmentCount() const;
    void listDepartments();

    bool addAppointment(Appointment* appointment);
    Appointment* findAppointment(int id);
    void listAllAppointments();
    void listAppointmentsOfPatient(Patient* patient);
    void listBillsOfPatient(Patient* patient);

    void displayAllPeople(); // shows polymorphism with Person*
    void showSummary();

    void saveData();
    void loadData();
    void createSampleData();
};

#endif
