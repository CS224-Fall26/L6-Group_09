#include "Person.hpp"
using namespace std; 


int Person::nextId = 1; // A static member must be given its starting value OUTSIDE the class.
Person::Person() // Default constructor: empty person, but still gets a unique ID
{
    id = nextId;
    nextId++;
    name = "";
    age = 0;
    gender = "";
    phone = "";
}

Person::Person(string name, int age, string gender, string phone) // Constructor with details
{
    id = nextId; // take the next free ID
    nextId++; // move the counter forward for the next person
    this->name = name; // "this pointer's name" is the member, "name" is the parameter
    this->age = age;
    this->gender = gender;
    this->phone = phone;
}

Person::~Person()
{
} // Nothing to clean up here, but it is virtual so children clean up too.


int Person::getId() const {
    return id;
}
string Person::getName() const {
    return name;
}
int Person::getAge() const {
    return age;
}
string Person::getGender() const {
    return gender;
}
string Person::getPhone() const {
    return phone;
}


void Person::setName(string newName) {
    name = newName;
}
void Person::setAge(int newAge) {
    age = newAge;
}
void Person::setGender(string newGender) {
    gender = newGender;
}
void Person::setPhone(string newPhone) {
    phone = newPhone;
}

void Person::setId(int newId) // When we load a person from a file we give back their old ID. We also make sure the counter stays bigger than any used ID, so a new person never gets an ID that already exists.
{
    id = newId;
    if (newId >= nextId)
    {
        nextId = newId + 1;
    }
}

void Person::saveToFile(ofstream& out) const // Writes the common data, one value per line
{
    out << id << endl;
    out << name << endl;
    out << age << endl;
    out << gender << endl;
    out << phone << endl;
}

bool Person::operator==(const Person& other) const // Two people are "equal" if they have the same ID
{
    return id == other.id;
}

ostream& operator<<(ostream& out, const Person& person) // Lets us write: cout << somePerson; Output looks like: [ID 5] Ali Hassan (Patient) Note: getRole() is virtual, so the correct child version is called.
{
    out << "[ID " << person.id << "] " << person.name << " (" << person.getRole() << ")";
    return out;
}


// completed by Naqvi On saturday 11:10 pm