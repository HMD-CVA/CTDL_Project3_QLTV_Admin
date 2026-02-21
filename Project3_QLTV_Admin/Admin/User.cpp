#include "User.h"

// Constructor không tham số
User::User() : _strUsername(""), _strPassword("") {}

// Constructor có tham số
User::User(string strUsername, string strPassword) {
    _strUsername = strUsername;
    _strPassword = strPassword;
}

// Setter cho Username
void User::setUsername(string strUsername) {
    _strUsername = strUsername;
}

// Getter cho Username
string User::getUsername() {
    return _strUsername;
}

// Setter cho Password
void User::setPassword(string strPassword) {
    _strPassword = strPassword;
}

// Getter cho Password
string User::getPassword() {
    return _strPassword;
}

// Overload toán tử so sánh ==
bool User::operator==(User Tmp) {
    return this->getUsername() == Tmp.getUsername() && this->getPassword() == Tmp.getPassword();
}
