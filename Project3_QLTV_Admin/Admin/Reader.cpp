#include "Reader.h"

// Constructor không tham số
Reader::Reader() : _strReaderID(""), _strReaderName(""), _strReaderRegisterDay("") {}

// Constructor có tham số
Reader::Reader(string strID, string strName, string strDate) {
    _strReaderID = strID;
    _strReaderName = strName;
    _strReaderRegisterDay = strDate;
}

// Setter và getter cho ID
void Reader::setID(string strID) {
    _strReaderID = strID;
}
string Reader::getID() {
    return _strReaderID;
}

// Setter và getter cho Name
void Reader::setName(string strName) {
    _strReaderName = strName;
}
string Reader::getName() {
    return _strReaderName;
}

// Setter và getter cho Day
void Reader::setDay(string strDate) {
    _strReaderRegisterDay = strDate;
}
string Reader::getDay() {
    return _strReaderRegisterDay;
}

// Overload toán tử <
bool Reader::operator<(Reader a) {
    if (this->getDay() == a.getDay())
        return this->getID() < a.getID();
    return this->getDay() < a.getDay();
}
