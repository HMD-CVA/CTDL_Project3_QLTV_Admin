#pragma once
#include <iostream>
using namespace std;

class Book {
private:
    string  _strID;         // ma sach 
    string  _strTitle;      // ten sach
    string  _strAuthor;     // tac gia
    string  _strPublisher;  // nha xuat ban
    string  _strImportDate; // ngay nhap sach
    string  _strPrice;      // gia ban
    int     _iPages;        // so trang 
    int     _iYear;         // nam xuat ban
    int     _iStatus;       // tinh trang sach (0: co san; 1: dang duoc muon)

public:
    Book();
    Book(string strID, string strTitle, string strAuthor, string strPublisher, string strImportDate, int iPage, int iYear, string strPrice, int iStatus);

    void setID(string strID);
    string getID();

    void setTitle(string strTitle);
    string getTitle();

    void setAuthor(string strAuthor);
    string getAuthor();

    void setPublisher(string strPublisher);
    string getPublisher();

    void setImportDate(string strImportDate);
    string getImportDate();

    void setYear(int iYear);
    int getYear();

    void setPrice(string strPrice);
    string getPrice();

    void setStatus(int iStatus);
    int getStatus();

    void setPage(int iPages);
    int getPage();

    bool operator<(Book A);
};
