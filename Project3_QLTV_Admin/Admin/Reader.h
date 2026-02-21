#pragma once
#include <iostream>
using namespace std;

class Reader {
private:
    string _strReaderID;
    string _strReaderName;
    string _strReaderRegisterDay;

public:
    Reader();
    Reader(string strID, string strName, string strDate);

    void setID(string strID);
    string getID();

    void setName(string strName);
    string getName();

    void setDay(string strDate);
    string getDay();

    bool operator<(Reader a);
};
