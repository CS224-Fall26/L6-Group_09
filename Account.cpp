// Account.cpp
#include "Account.hpp"

Account::Account()
{
    username = "";
    password = "";
}

Account::Account(string username, string password)
{
    this->username = username;
    this->password = password;
}

string Account::getUsername() const {
    return username;
}
string Account::getPassword() const {
    return password;
}
void Account::setUsername(string newUsername) {
    username = newUsername;
}
void Account::setPassword(string newPassword) {
    password = newPassword;
}

bool Account::checkLogin(string enteredUsername, string enteredPassword) const
{
    if (enteredUsername == username && enteredPassword == password)
    {
        return true;
    }
    return false;
}
