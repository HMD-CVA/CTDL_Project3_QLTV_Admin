#include "Book.h"

// Constructor không tham số
Book::Book()
    : _strID(""), _strTitle(""), _strAuthor(""), _strPublisher(""), _strImportDate(""),
    _strPrice(""), _iYear(0), _iPages(0), _iStatus(0) {
}

// Constructor có tham số
Book::Book(string strID, string strTitle, string strAuthor, string strPublisher, string strImportDate, int iPage, int iYear, string strPrice, int iStatus)
    : _strID(strID), _strTitle(strTitle), _strAuthor(strAuthor), _strPublisher(strPublisher),
    _strImportDate(strImportDate), _iPages(iPage), _iYear(iYear), _strPrice(strPrice), _iStatus(iStatus) {
}

// Setter và getter cho ID
void Book::setID(string strID) {
    _strID = strID;
}
string Book::getID() {
    return _strID;
}

// Setter và getter cho Title
void Book::setTitle(string strTitle) {
    _strTitle = strTitle;
}
string Book::getTitle() {
    return _strTitle;
}

// Setter và getter cho Author
void Book::setAuthor(string strAuthor) {
    _strAuthor = strAuthor;
}
string Book::getAuthor() {
    return _strAuthor;
}

// Setter và getter cho Publisher
void Book::setPublisher(string strPublisher) {
    _strPublisher = strPublisher;
}
string Book::getPublisher() {
    return _strPublisher;
}

// Setter và getter cho ImportDate
void Book::setImportDate(string strImportDate) {
    _strImportDate = strImportDate;
}
string Book::getImportDate() {
    return _strImportDate;
}

// Setter và getter cho Year
void Book::setYear(int iYear) {
    _iYear = iYear;
}
int Book::getYear() {
    return _iYear;
}

// Setter và getter cho Price
void Book::setPrice(string strPrice) {
    _strPrice = strPrice;
}
string Book::getPrice() {
    return _strPrice;
}

// Setter và getter cho Status
void Book::setStatus(int iStatus) {
    _iStatus = iStatus;
}
int Book::getStatus() {
    return _iStatus;
}

// Setter và getter cho Page
void Book::setPage(int iPages) {
    _iPages = iPages;
}
int Book::getPage() {
    return _iPages;
}

// Overload toán tử <
bool Book::operator<(Book A) {
    return this->getID() < A.getID();
}
