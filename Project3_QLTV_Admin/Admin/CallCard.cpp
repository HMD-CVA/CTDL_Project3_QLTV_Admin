#include "CallCard.h"

// Default constructor
CallCard::CallCard() : _iCardID(0), _Reader(), _Book(), _strBorrowDay(""), _strPaymentDate(""), _iStatus(0) {}

// Parameterized constructor
CallCard::CallCard(int iID, string strReader, string strBookID, string strBorrowDay, string strPaymentDate, int iStatus) {
    _iCardID = iID;
    _Reader.setID(strReader);
    _Book.setID(strBookID);
    _strBorrowDay = strBorrowDay;
    _strPaymentDate = strPaymentDate;
    _iStatus = iStatus;
}

// Getters and Setters
int CallCard::getCardID() {
    return _iCardID;
}

void CallCard::setCardID(int iID) {
    _iCardID = iID;
}

string CallCard::getReaderID() {
    return _Reader.getID();
}

void CallCard::setReaderID(string strReader) {
    _Reader.setID(strReader);
}

string CallCard::getBookID() {
    return _Book.getID();
}

void CallCard::setBookID(string strBookID) {
    _Book.setID(strBookID);
}

string CallCard::getBorrowDay() {
    return _strBorrowDay;
}

void CallCard::setBorrowDay(string strBorrowDay) {
    _strBorrowDay = strBorrowDay;
}

string CallCard::getPaymentDate() {
    return _strPaymentDate;
}

void CallCard::setPaymentDate(string strPaymentDate) {
    _strPaymentDate = strPaymentDate;
}

int CallCard::getStatus() {
    return _iStatus;
}

void CallCard::setStatus(int iStatus) {
    _iStatus = iStatus;
}
