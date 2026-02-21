#pragma once
#include <iostream>
using namespace std;

class User {
private:
    string _strUsername; // Tên người dùng
    string _strPassword; // Mật khẩu

public:
    User();
    User(string strUsername, string strPassword);

    void setUsername(string strUsername);
    string getUsername();

    void setPassword(string strPassword);
    string getPassword();

    bool operator==(User Tmp);
};
