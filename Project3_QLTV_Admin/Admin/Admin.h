#pragma once
#include "Book.h"
#include "CallCard.h"
#include "LinkedList.h"
#include "User.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string>
#include <thread>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <ctgmath>

using namespace std;
namespace ch = chrono;

class Admin {
private:
    LinkedList<User> listUsers;
    LinkedList<Book> listBook;
    LinkedList<CallCard> listCard;
    LinkedList<Reader> listReader;
    bool readAdminAccount() {
        ifstream fr("Admin.txt");
        string strUsername, strPassword;
        while (fr >> strUsername >> strPassword) {
            User strRes;
            strRes.setUsername(strUsername);
            strRes.setPassword(strPassword);
            listUsers.addTail(strRes);
        }
        fr.close();
        return true;
    }

public:
    void openFile(string strFileName);
    void closeFile(string strFileName);
    void clearFile(string strFileName);
    void showCursor(bool bIsVisible);
    // Hàm lấy ngày hiện tại của hệ thống
    string getCurrentDate();
    // Hàm tính ngày phải trả bằng cách cộng thêm số ngày vào ngày hiện tại
    string getDueDate(int iDaysToAdd);
    void setDelayTime(int iMilliseconds);
    void setTextColor(int iColor);
    void resetTextColor();
    void setXY(int iColumn, int iLine);
    void printRString(string strRes, int iX, int iY);
    void drawFrame(int iX, int iY, int iChieuDai, int iChieuRong);
    void drawLoginDisplay(int iX, int iY);
    bool isValidDate(string strDate);
    int getMove();

    bool checkLogin(string strUsername, string strPassword);
    bool processAdd(string& strRes, bool bCheck); 

    void displayBooks(LinkedList<Book> listBook, int iPage, int iTotalPages);
    void displayBookEntryForm(int iHeight, int iWeight); 
    void readListBook();
    bool checkBookID(LinkedList<Book> listBook, string strID);
    void updateListBook();
    void addBook();
    void showBook();
    void deleteBook();
    
    void displayCards(LinkedList<CallCard> listCard, int iPage, int iTotalPages);
    void displayCardEntryForm(int iHeight, int iWeight);
    int checkCard(LinkedList<CallCard> listCard, LinkedList<Book> listBook, int iCardID);
    int checkBookStatus(LinkedList<Book> listBook, string strID);
    void updateBookStatus(LinkedList<Book> listBook, string strID, int iNumber);
    bool checkReaderID(LinkedList<Reader> listReader, string strID);
    void addCard();
    void readListCard();
    void showCard();
    void payCard();
    void updateListCard();

    void displayReader(LinkedList<Reader> listReader, int iPage, int iTotalPages);
    void displayReaderEntryForm(int iHeight, int iWeight);
    void updateListReader();
    void readListReader();
    void addReader();
    void showReader();
    bool checkReaderBorrowStatus(LinkedList<CallCard> listCard, string strID);
    void deleteReader();

    void displayMenu(string* pListMenu, int iNumberOfItem, int iSelected, int iX, int iY);
    string* getMenu1();
    string* getMenu2();
    string* getMenu3();
    string* getMenu4();

    void Start();
};
