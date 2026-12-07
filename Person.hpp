#ifndef PERSON_HPP
#define PERSON_HPP

#include <string>
#include <iostream>
#include <fstream>
using namespace std;

class Person // BASE CLASS for Doctor, Patient and Receptionist. OOP concepts used here: Abstraction: Person is ABSTRACT (it has pure virtual functions), so you can never create a plain "Person" object. Encapsulation: data is protected/private, accessed with getters/setters. Static member: nextId is shared by ALL persons and gives unique IDs. Operator overloading: == compares IDs, << prints a short line. Polymorphism: displayInfo() and getRole() are virtual.
{
protected:
    int id; // "protected" means: child classes (Doctor, Patient...) can use these directly
    string name;
    int age;
    string gender;
    string phone;

    static int nextId; // ONE shared counter for every Person ever created. Each new person takes the current value, then it goes up by 1.

public:
    Person();
    Person(string name, int age, string gender, string phone);
    virtual ~Person(); // virtual so the child's destructor also runs

    int getId() const;
    string getName() const;
    int getAge() const;
    string getGender() const;
    string getPhone() const;

    void setName(string newName);
    void setAge(int newAge);
    void setGender(string newGender);
    void setPhone(string newPhone);
    void setId(int newId); // only used when loading from file

    virtual void displayInfo() const = 0; // Every child class MUST write its own version.
    virtual string getRole() const = 0;

    virtual void saveToFile(ofstream& out) const; // Writes the common data (id, name, age, gender, phone) to a file. Children override it to add their own extra data.

    bool operator==(const Person& other) const; // compares IDs
    friend ostream& operator<<(ostream& out, const Person& person); // prints short line
};

#endif
