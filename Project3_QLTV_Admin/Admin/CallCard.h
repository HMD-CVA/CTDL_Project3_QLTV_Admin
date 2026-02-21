#pragma once

#include <iostream>
using namespace std;

#include "Reader.h"
#include "Book.h"

class CallCard {
private:
    int     _iCardID;
    Reader  _Reader;
    Book    _Book;
    string  _strBorrowDay;
    string  _strPaymentDate;
    int     _iStatus;

public:
    // Constructors
    CallCard();
    CallCard(int iID, string strReader, string strBookID, string strBorrowDay, string strPaymentDate, int iStatus);

    // Getters and Setters
    int getCardID();
    void setCardID(int iID);

    string getReaderID();
    void setReaderID(string strReader);

    string getBookID();
    void setBookID(string strBookID);

    string getBorrowDay();
    void setBorrowDay(string strBorrowDay);

    string getPaymentDate();
    void setPaymentDate(string strPaymentDate);

    int getStatus();
    void setStatus(int iStatus);
};
