// Account.hpp
// Stores the username and password of a patient.
// A Patient OWNS one Account (composition): the account is created
// and destroyed together with the patient.
#ifndef ACCOUNT_HPP
#define ACCOUNT_HPP

#include <string>
using namespace std;

class Account
{
private:
    string username;
    string password;

public:
    Account();
    Account(string username, string password);

    string getUsername() const;
    string getPassword() const;
    void setUsername(string newUsername);
    void setPassword(string newPassword);

    // Returns true when both the username and password match
    bool checkLogin(string enteredUsername, string enteredPassword) const;
};

#endif
