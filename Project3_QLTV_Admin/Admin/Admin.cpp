#include "Admin.h"
string g_strTitle = R"(
 _       ___   ____    ____       _      ____   __   __
| |     |_ _| | __ )  |  _ \     / \    |  _ \  \ \ / /
| |      | |  |  _ \  | |_) |   / _ \   | |_) |  \ V / 
| |___   | |  | |_) | |  _ <   / ___ \  |  _ <    | |  
|_____| |___| |____/  |_| \_\ /_/   \_\ |_| \_\   |_|  
)";
string g_strCity = R"(
                                                                                                              ___    
  __                   ___        ___                                                              ___       |"""|
 |""|  ___    _   __  |"""|  __  |"""|           _     _           _     +	    _         _   |"""|  __  |"""|   _
 |""| |"""|  |"| |""| |"""| |""| |"""|  ___     ( )   ( )     _	  ( )    A_____    ( )   _   ( )  |"""| |""| |"""|  ( )
 |""| |"""|  |"| |""| |"""| |""| |"""| |"""|   (_X_) (_X_)    |  (_X_)  / \ __ \  (_X_)  |  (_X_) |"""| |""| |"""| (_X_)
 |""| |"""|  |"| |""| |"""| |""| |"""| |"""|     |     |      |    |    | | "" |    |    |    |   |"""| |""| |"""|   | 
 "'''"''"'""'"""''"''''"""'""'"" ""''""''"""''''"""''"""''''"""''"""''""'""""'""''"""'''"""''""""''""''"'"""'""""'""""""
)";
string g_strBook = R"(
	   .--.
   .---|__|     
.--|===|--|_          
|  |TKW|  |'\     .---.
|CT|   |CT|.'\    |LTW|
|DL|   |DL|\.'\   |   |
|  |   |  | \  \  |===|
|  |   |__|  \.'\ |   |
|  |===|--|   \.'\|===|
^--^---'--^    `-'`---^
)";
string g_strPhieuMuon = R"(
                .----.
	.---------. | == |
	|.-"""""-.| |----|
	||  QL   || | == |
	||  PM   || |----|
	|'-.....-'| |::::|
	`"")---(""` |___.|
	/:::::::::::\" _  "
/:::=======:::\`\`\
`"""""""""""""`  '-'
)";
string g_strLogo = R"(
 _____ ___ _____                _   _  ____ __  __ _   _ _____ 
|  ___|_ _|_   _|    __  __    | | | |/ ___|  \/  | | | | ____|
| |_   | |  | |      \ \/ /    | |_| | |   | |\/| | | | |  _|  
|  _|  | |  | |       >  <     |  _  | |___| |  | | |_| | |___ 
|_|   |___| |_|      /_/\_\    |_| |_|\____|_|  |_|\___/|_____|
)";
int maxSetWidthDisplayBook[9] = { 9,11,13,16,11,16,11,12,8 };
int maxSetWidthDisplayCard[6] = { 7,11,9,14,8,6 };
int maxSetWidthDisplayReader[3] = { 11,9,17 };
const string FILE_SACH = "Sach.txt";
const string FILE_PHIEU_MUON = "PhieuMuon.txt";
const string FILE_BAN_DOC = "BanDoc.txt";
fstream file;
void Admin :: openFile(string strFileName) {
    file.open(strFileName, ios::in | ios::out | ios::app); // Open for both reading and writing
    if (!file) {
        cerr << "Could not open the file!" << endl;
    }
}
void Admin :: closeFile(string strFileName) {
    if (file.is_open()) file.close();
}
void Admin :: clearFile(string strFileName) {
    ofstream file(strFileName, ios::trunc); // Open in truncate mode
    file.close(); // Close the file after truncating
}
void Admin :: showCursor(bool bIsVisible) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE); // Lấy handle của console
    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(hConsole, &cursorInfo); // Lấy thông tin con trỏ hiện tại
    cursorInfo.bVisible = bIsVisible;            // Đặt trạng thái hiển thị
    SetConsoleCursorInfo(hConsole, &cursorInfo); // Cập nhật thông tin
}
// Hàm lấy ngày hiện tại của hệ thống
string Admin :: getCurrentDate() {
    auto now = ch::system_clock::now();
    time_t now_time = ch::system_clock::to_time_t(now);
    tm localTime;

    // Sử dụng localtime_s để tránh cảnh báo
    localtime_s(&localTime, &now_time);

    stringstream date;
    date << put_time(&localTime, "%d/%m/%Y");
    return date.str();
}
// Hàm tính ngày phải trả bằng cách cộng thêm số ngày vào ngày hiện tại
string Admin :: getDueDate(int iDaysToAdd) {
    auto now = ch::system_clock::now();
    auto due_time = now + ch::hours(24 * iDaysToAdd);
    time_t due_time_t = ch::system_clock::to_time_t(due_time);
    tm dueDate;

    // Sử dụng localtime_s để tránh cảnh báo
    localtime_s(&dueDate, &due_time_t);

    stringstream date;
    date << put_time(&dueDate, "%d/%m/%Y");
    return date.str();
}
void Admin :: setDelayTime(int iMilliseconds) {
    this_thread::sleep_for(chrono::milliseconds(iMilliseconds));
}
void Admin :: setTextColor(int iColor) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), iColor);
}
void Admin :: resetTextColor() {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7); // Màu mặc định (trắng)
}
void Admin :: setXY(int iColumn, int iLine) {
    COORD coord;
    coord.X = iColumn;
    coord.Y = iLine;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
void Admin :: printRString(string strRes, int iX, int iY) {
    stringstream ss(strRes);
    string strLine;
    while (getline(ss, strLine)) {
        setXY(iX, iY++);
        cout << strLine;
    }
}
void Admin :: drawFrame(int iX, int iY, int iChieuDai, int iChieuRong) {
    setXY(iX, iY); cout << char(201);  // Góc trên trái
    for (int i = 0; i < iChieuDai; i++) cout << char(205);  // Đường ngang trên
    cout << char(187);  // Góc trên phải

    for (int i = 1; i < iChieuRong; i++) {
        setXY(iX, iY + i); cout << char(186);  // Đường dọc trái
        setXY(iX + iChieuDai + 1, iY + i); cout << char(186);  // Đường dọc phải
    }

    setXY(iX, iY + iChieuRong); cout << char(200);  // Góc dưới trái
    for (int i = 0; i < iChieuDai; i++) cout << char(205);  // Đường ngang dưới
    cout << char(188);  // Góc dưới phải
}
void Admin :: drawLoginDisplay(int iX, int iY) {
    int iChieuDai = 40, iChieuRong = 2;

    // Tiêu đề
    setTextColor(6);  // Màu đỏ
    setXY(iX + 15, iY - 2); cout << "ADMIN LOGIN";

    // Vẽ khung nhập Username
    setTextColor(4);
    drawFrame(iX, iY, iChieuDai, iChieuRong);
    setXY(iX + 5, iY + 1); cout << "Username: ";

    // Vẽ khung nhập Password
    drawFrame(iX, iY + 4, iChieuDai, iChieuRong);
    setXY(iX + 5, iY + 5); cout << "Password: ";

    // Vẽ nút đăng nhập
    drawFrame(iX, iY + 8, iChieuDai, iChieuRong);
    setTextColor(11);  // Màu xanh dương
    setXY(iX + 17, iY + 9); cout << "SIGN UP";

    // Di chuyển con trỏ đến vị trí nhập Username
    setXY(iX + 16, iY + 1);
}
bool Admin :: isValidDate(string strDate) {
    // Kiểm tra độ dài chuỗi
    if (strDate.length() != 10) return false;

    // Kiểm tra ký tự '/' ở vị trí thứ 3 và 6
    if (strDate[2] != '/' || strDate[5] != '/') return false;

    // Lấy ngày, tháng, năm từ chuỗi
    int iDay = stoi(strDate.substr(0, 2));
    int iMonth = stoi(strDate.substr(3, 2));
    int iYear = stoi(strDate.substr(6, 4));

    // Kiểm tra năm trong khoảng hợp lệ
    if (iYear < 1000 || iYear > 2024) return false;

    // Kiểm tra tháng hợp lệ (1 - 12)
    if (iMonth < 1 || iMonth > 12) return false;

    // Kiểm tra ngày hợp lệ dựa trên từng tháng
    int iMaxDays;
    if (iMonth == 4 || iMonth == 6 || iMonth == 9 || iMonth == 11)
        iMaxDays = 30;
    else if (iMonth == 2) {
        // Kiểm tra năm nhuận
        if ((iYear % 4 == 0 && iYear % 100 != 0) || (iYear % 400 == 0))
            iMaxDays = 29;
        else
            iMaxDays = 28;
    }
    else {
        iMaxDays = 31;
    }

    // Kiểm tra ngày hợp lệ
    if (iDay < 1 || iDay > iMaxDays) return false;

    return true;
}
int Admin :: getMove() {
    char cKey = _getch();
    if ((int)cKey == -32) cKey = _getch();
    switch ((int)cKey) {
    case 80:
        return 1;//xuong
    case 72:
        return 2;//len
    case 77:
        return 3;//phai
    case 75:
        return 4;//trai
    case 27:
        return 8;//esc
    case 13:
        return 5;//enter
    default:
        return 0;//sai
    }
}


bool Admin :: checkLogin(string strUsername, string strPassword) {
    if (!readAdminAccount()) {
        cout << "Read error file Admin.txt" << endl;
        return false;
    }
    User strRes;
    strRes.setUsername(strUsername);
    strRes.setPassword(strPassword);
    return listUsers.searchData(strRes);
}
bool Admin :: processAdd(string& strRes, bool bCheck) {
    while (true) {
        strRes.clear();
        char cKey;
        while (true) {
            cKey = _getch();  // Đọc ký tự mà không hiển thị trên màn hình
            if (cKey == 27) {  // 27 là mã ASCII của phím ESC
                system("cls");
                return false;
            }
            else if (cKey == 13 && strRes != "") { // 13 là mã ASCII của phím Enter
                return true; // Kết thúc nhập dữ liệu
            }
            else if (cKey == 8) { // 8 là mã ASCII của phím Backspace
                if (!strRes.empty()) {
                    strRes.pop_back();
                    // Xóa ký tự trên màn hình
                    cout << "\b \b";
                }
            }
            else {
                // Kiểm tra ký tự có thể in được
                if (bCheck) {
                    if (cKey >= 32 && cKey <= 126) {
                        strRes += cKey;
                        cout << cKey; // Hiển thị ký tự trên màn hình
                    }
                }
                else {
                    if (cKey >= 48 && cKey <= 57) {
                        strRes += cKey;
                        cout << cKey; // Hiển thị ký tự trên màn hình
                    }
                }
            }
        }
    }
}

void Admin :: displayBooks(LinkedList<Book> listBook, int iPage, int iTotalPages) {
    system("cls");
    int iRes = 0, iPos = 5, iColumn = 8;
    setTextColor(4);
    for (int i = 0;i < 9;i++) iRes += maxSetWidthDisplayBook[i];
    cout << "\n"; // 16
    for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 7;i++) cout << " ";
    cout << "LIBRARY MANAGER";
    for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 7;i++) cout << " ";
    cout << "\n\n";
    for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 7;i++) cout << " ";
    cout << "~LIST OF BOOKS~";
    for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 7;i++) cout << " ";
    cout << "\n";
    setTextColor(7);
    setTextColor(3);
    for (int i = 0;i < iRes + iPos * iColumn;i++) cout << "-"; cout << "\n";
    setTextColor(7);
    setTextColor(3);
    cout << left << setw(maxSetWidthDisplayBook[0] + iPos) << "BOOK'S ID"
        << setw(maxSetWidthDisplayBook[1] + iPos) << "BOOK'S NAME"
        << setw(maxSetWidthDisplayBook[2] + iPos) << "AUTHOR'S NAME"
        << setw(maxSetWidthDisplayBook[3] + iPos) << "PUBLISHER'S NAME"
        << setw(maxSetWidthDisplayBook[4] + iPos) << "PRICE (VND)"
        << setw(maxSetWidthDisplayBook[5] + iPos) << "PUBLISHER'S YEAR"
        << setw(maxSetWidthDisplayBook[6] + iPos) << "PAGE NUMBER"
        << setw(maxSetWidthDisplayBook[7] + iPos) << "IMPORTED DAY"
        << right << "STATUS" << "\n";
    setTextColor(7);
    setTextColor(3);
    for (int i = 0;i < iRes + iPos * iColumn;i++) cout << "-"; cout << "\n";
    setTextColor(7);
    if (listBook.getSize() == 0) {
        for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 8;i++) cout << " ";
        cout << "Invalid Data";
        for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 8;i++) cout << " ";
        cout << "\n\n";
    }
    else {
        Node<Book>* pTemp = listBook.getHead();
        for (int i = 0;i < iPage * 10;i++) pTemp = pTemp->getNext();
        for (int i = iPage * 10; i < (iPage + 1) * 10 && i < listBook.getSize(); i++) {
            Book book = pTemp->getData();
            pTemp = pTemp->getNext();
            cout << left << setw(maxSetWidthDisplayBook[0] + iPos) << book.getID()
                << setw(maxSetWidthDisplayBook[1] + iPos) << book.getTitle()
                << setw(maxSetWidthDisplayBook[2] + iPos) << book.getAuthor()
                << setw(maxSetWidthDisplayBook[3] + iPos) << book.getPublisher()
                << setw(maxSetWidthDisplayBook[4] + iPos) << book.getPrice()
                << setw(maxSetWidthDisplayBook[5] + iPos) << book.getYear()
                << setw(maxSetWidthDisplayBook[6] + iPos) << book.getPage()
                << setw(maxSetWidthDisplayBook[7] + iPos) << book.getImportDate()
                << right << (book.getStatus() == 0 ? "Co San" : "Da Muon") << "\n";
        }
        setTextColor(3);
        for (int i = 0;i < iRes + iPos * iColumn;i++) cout << "-"; cout << "\n";
        cout << "\n\n";
        setTextColor(7);
        cout << "Page " << iPage + 1 << " Up " << iTotalPages << "\n";
        cout << "<- Pre Page    Next iPage ->\n";
    }
    cout << "\nPress ESC to Exit\n";
}
void Admin :: displayBookEntryForm(int iHeight, int iWeight) {
    string strTitle = "~TYPE BOOK'S INFORMATION~";
    system("cls");
    setXY(20, 3);
    setTextColor(13);
    drawFrame(31, 4, iHeight, iWeight);

    setTextColor(13);
    drawFrame(45, 3, strTitle.length(), 2);
    setXY(46, 4);
    setTextColor(7);
    cout << strTitle << "\n";
}
void Admin :: readListBook() {
    string strLine, strRes;
    openFile(FILE_SACH);
    while (getline(file, strLine)) {
        Book newBook;
        strLine += '|';
        if (strLine == "|") continue;
        newBook.setStatus(0);
        int iCnt = 0;
        for (int i = 0;i < strLine.length();i++) {
            if (strLine[i] == '|') {
                switch (iCnt)
                {
                case 0:
                    newBook.setID(strRes);
                    maxSetWidthDisplayBook[0] = max(maxSetWidthDisplayBook[0], strRes.length());
                    break;
                case 1:
                    newBook.setTitle(strRes);
                    maxSetWidthDisplayBook[1] = max(maxSetWidthDisplayBook[1], strRes.length());
                    break;
                case 2:
                    newBook.setAuthor(strRes);
                    maxSetWidthDisplayBook[2] = max(maxSetWidthDisplayBook[2], strRes.length());
                    break;
                case 3:
                    newBook.setPublisher(strRes);
                    maxSetWidthDisplayBook[3] = max(maxSetWidthDisplayBook[3], strRes.length());
                    break;
                case 4:
                    newBook.setPrice(strRes);
                    maxSetWidthDisplayBook[4] = max(maxSetWidthDisplayBook[4], strRes.length());
                    break;
                case 5:
                    newBook.setYear(stoi(strRes));
                    maxSetWidthDisplayBook[5] = max(maxSetWidthDisplayBook[5], strRes.length());
                    break;
                case 6:
                    newBook.setPage(stoi(strRes));
                    maxSetWidthDisplayBook[6] = max(maxSetWidthDisplayBook[6], strRes.length());
                    break;
                case 7:
                    newBook.setImportDate(strRes);
                    maxSetWidthDisplayBook[7] = max(maxSetWidthDisplayBook[7], strRes.length());
                    break;
                }
                iCnt++; strRes = "";
            }
            else strRes += strLine[i];
        }
        listBook.addTail(newBook);
    }
    listBook.SelectionSort();
    closeFile(FILE_SACH);
}
bool Admin :: checkBookID(LinkedList<Book> listBook, string strID) {
    Node<Book>* pTemp = listBook.getHead();
    while (pTemp != NULL) {
        if (pTemp->getData().getID() == strID) return true;
        pTemp = pTemp->getNext();
    }
    return false;
}
void Admin :: updateListBook() {
    openFile(FILE_SACH);
    clearFile(FILE_SACH);
    if (listBook.getSize() == 0) {
        file << "Invalid Data";
    }
    else {
        Node<Book>* pTemp = listBook.getHead();
        for (int i = 0; i < listBook.getSize(); i++) {
            Book newBook = pTemp->getData();
            pTemp = pTemp->getNext();
            file << newBook.getID() << "|" << newBook.getTitle() << "|" << newBook.getAuthor() << "|" << newBook.getPublisher() <<
                "|" << newBook.getPrice() << "|" << newBook.getYear() << "|" << newBook.getPage() << "|" << newBook.getImportDate() << "\n";
        }
    }
    closeFile(FILE_SACH);
}
void Admin :: addBook() {
    Book newBook;
    string strID, strTitle, strAuthor, strPublisher, strImportDate, strYear, strPrice, strPages;
    while (true) {
        bool bCheck = true;
        string strInvalidError = "Book has existed. Please type again !";
        while (true) {
            displayBookEntryForm(55, 19);
            setTextColor(4);
            if (!bCheck) {
                setXY(40, 25);
                cout << strInvalidError;
            }
            setXY(36, 7);
            cout << "Type Book ID: ";
            if (!processAdd(strID, true)) return;
            if (checkBookID(listBook, strID)) {
                bCheck = false;
            }
            else {
                setXY(40, 25);
                for (char c : strInvalidError) cout << " ";
                break;
            }
        }
        displayBookEntryForm(55, 19);
        setTextColor(4);

        setXY(36, 7);
        cout << "Book's ID: " << strID << "\n";
        setTextColor(4);

        setXY(36, 9);
        cout << "Type Book's Name: ";
        if (!processAdd(strTitle, true)) return;
        displayBookEntryForm(55, 19);
        setTextColor(4);

        setXY(36, 7);
        cout << "Book's ID: " << strID << "\n";
        setTextColor(4);

        setXY(36, 9);
        cout << "Book's Name: " << strTitle << "\n";
        setTextColor(4);

        setXY(36, 11);
        cout << "Type Author's Name: ";
        if (!processAdd(strAuthor, true)) return;
        displayBookEntryForm(55, 19);
        setTextColor(4);

        setXY(36, 7);
        cout << "Book's ID: " << strID << "\n";
        setTextColor(4);

        setXY(36, 9);
        cout << "Book's Name: " << strTitle << "\n";
        setTextColor(4);

        setXY(36, 11);
        cout << "Author's Name: " << strAuthor << "\n";
        setTextColor(4);

        setXY(36, 13);
        cout << "Type Publisher's Name: ";
        if (!processAdd(strPublisher, true)) return;
        displayBookEntryForm(55, 19);
        setTextColor(4);

        setXY(36, 7);
        cout << "Book's ID: " << strID << "\n";
        setTextColor(4);

        setXY(36, 9);
        cout << "Book's Name: " << strTitle << "\n";
        setTextColor(4);

        setXY(36, 11);
        cout << "Author's Name: " << strAuthor << "\n";
        setTextColor(4);

        setXY(36, 13);
        cout << "Publisher's Name: " << strPublisher << "\n";
        setTextColor(4);

        setXY(36, 15);
        cout << "Type Price (VND): ";
        if (!processAdd(strPrice, false)) return;
        displayBookEntryForm(55, 19);
        setTextColor(4);

        setXY(36, 7);
        cout << "Book's Id: " << strID << "\n";
        setTextColor(4);

        setXY(36, 9);
        cout << "Book's Name: " << strTitle << "\n";
        setTextColor(4);

        setXY(36, 11);
        cout << "Author's Name: " << strAuthor << "\n";
        setTextColor(4);

        setXY(36, 13);
        cout << "Publisher's Name: " << strPublisher << "\n";
        setTextColor(4);

        while (strPrice[0] == '0') strPrice.erase(0, 1);
        setTextColor(4);

        setXY(36, 15);
        cout << "Price: " << strPrice << "\n";
        setTextColor(4);

        setXY(36, 17);
        cout << "Type Published Year: ";
        if (!processAdd(strYear, false)) return;
        displayBookEntryForm(55, 19);
        setTextColor(4);

        setXY(36, 7);
        cout << "Book's ID: " << strID << "\n";
        setTextColor(4);

        setXY(36, 9);
        cout << "Book's Name: " << strTitle << "\n";
        setTextColor(4);

        setXY(36, 11);
        cout << "Author's Name: " << strAuthor << "\n";
        setTextColor(4);

        setXY(36, 13);
        cout << "Publisher's Name: " << strPublisher << "\n";
        setTextColor(4);

        setXY(36, 15);
        cout << "Price: " << strPrice << "\n";
        setTextColor(4);

        setXY(36, 17);
        cout << "Published Year: " << strYear << "\n";
        setTextColor(4);

        setXY(36, 19);
        cout << "Type Page number: ";
        if (!processAdd(strPages, false)) return;
        displayBookEntryForm(55, 19);
        setTextColor(4);

        setXY(36, 7);
        cout << "Book's ID: " << strID << "\n";
        setTextColor(4);

        setXY(36, 9);
        cout << "Book's Name: " << strTitle << "\n";
        setTextColor(4);

        setXY(36, 11);
        cout << "Author's Name: " << strAuthor << "\n";
        setTextColor(4);

        setXY(36, 13);
        cout << "Publisher's Name: " << strPublisher << "\n";
        setTextColor(4);

        setXY(36, 15);
        cout << "Price: " << strPrice << "\n";
        setTextColor(4);

        setXY(36, 17);
        cout << "Published Year: " << strYear << "\n";
        setTextColor(4);

        setXY(36, 19);
        cout << "Page Number: " << strPages << "\n";
        setTextColor(4);

        setXY(36, 21);
        cout << "Type Imported Day (DD/MM/YYYY): ";
        while (true) {
            strImportDate.clear();
            if (!processAdd(strImportDate, true)) return;
            if (isValidDate(strImportDate)) break;
            else {
                setXY(68, 21);
                for (int i = 0;i < strImportDate.length();i++) cout << " ";
                setXY(53, 25);
                string strRes = "Invalid Time!";
                cout << strRes;
                setXY(68, 21);
            }
        }
        displayBookEntryForm(55, 19);
        setTextColor(4);

        setXY(36, 7);
        cout << "Book's ID: " << strID << "\n";
        setXY(36, 9);
        cout << "Book's Name: " << strTitle << "\n";
        setXY(36, 11);
        cout << "Author's Name: " << strAuthor << "\n";
        setXY(36, 13);
        cout << "Publisher's Name: " << strPublisher << "\n";
        setXY(36, 15);
        cout << "Price: " << strPrice << "\n";
        setXY(36, 17);
        cout << "Publided Year: " << strYear << "\n";
        setXY(36, 19);
        cout << "Page Number: " << strPages << "\n";
        setXY(36, 21);
        cout << "Imported Day (DD/MM/YYYY): " << strImportDate << "\n";

        newBook.setID(strID);
        newBook.setTitle(strTitle);
        newBook.setAuthor(strAuthor);
        newBook.setPublisher(strPublisher);
        newBook.setPrice(strPrice);
        newBook.setYear(stoi(strYear));
        newBook.setPage(stoi(strPages));
        newBook.setImportDate(strImportDate);
        newBook.setStatus(0);

        maxSetWidthDisplayBook[0] = max(maxSetWidthDisplayBook[0], strID.length());
        maxSetWidthDisplayBook[1] = max(maxSetWidthDisplayBook[1], strTitle.length());
        maxSetWidthDisplayBook[2] = max(maxSetWidthDisplayBook[2], strAuthor.length());
        maxSetWidthDisplayBook[3] = max(maxSetWidthDisplayBook[3], strPublisher.length());
        maxSetWidthDisplayBook[4] = max(maxSetWidthDisplayBook[4], strPrice.length());
        maxSetWidthDisplayBook[5] = max(maxSetWidthDisplayBook[5], strYear.length());
        maxSetWidthDisplayBook[6] = max(maxSetWidthDisplayBook[6], strPages.length());
        maxSetWidthDisplayBook[7] = max(maxSetWidthDisplayBook[7], strImportDate.length());

        listBook.addTail(newBook);
        setXY(48, 25);
        cout << "Sucessfully Imported!";
        listBook.SelectionSort();
        updateListBook();
        setXY(43, 27);
        cout << "Press ESC to EXIT or R to RELOAD: ";
        while (true) {
            char cKey = _getch();
            if (cKey == 27) {
                system("cls");
                return;
            }
            else if (cKey == 'r' || cKey == 'R') break;
        }
    }
}
void Admin :: showBook() {
    int iPage = 0;
    int iTotalPages = (listBook.getSize() + 9) / 10;
    displayBooks(listBook, iPage, iTotalPages);
    while (true) {
        int cKey = _getch();
        if (cKey == 224) {
            cKey = _getch();
            switch (cKey) {
            case 75: // Left arrow
                if (iPage > 0) iPage--;
                break;
            case 77: // Right arrow
                if (iPage < iTotalPages - 1 > 0) iPage++;
                break;
            }
        }
        else if (cKey == 27) break;
        displayBooks(listBook, iPage, iTotalPages);
    }
    system("cls");
}
void Admin :: deleteBook() {
    char cKey;
    while (true) {
        string strID;
        bool bCheckBorrowingError = true, bCheckInvalidError = true;
        while (true) {
            strID.clear();
            string strInvalidError = "Invalid Books. Please type again !";
            string strBorrowingError = "Book is borrowing! Can't be Deleted!";
            displayBookEntryForm(55, 5);
            setTextColor(4);
            if (!bCheckBorrowingError) {
                setXY(40, 11);
                cout << strBorrowingError;
            }
            else if (!bCheckInvalidError) {
                setXY(42, 11);
                cout << strInvalidError;
            }
            bCheckBorrowingError = true;
            bCheckInvalidError = true;
            setXY(36, 7);
            cout << "Type Book's ID to Delete: ";
            while (true)
            {
                cKey = _getch();  // Đọc ký tự mà không hiển thị trên màn hình
                if (cKey == 27) {  // 27 là mã ASCII của phím ESC
                    system("cls");
                    return;
                }
                else if (cKey == 13 && strID != "") { // 13 là mã ASCII của phím Enter
                    break; // Kết thúc nhập dữ liệu
                }
                else if (cKey == 8) { // 8 là mã ASCII của phím Backspace
                    if (!strID.empty()) {
                        strID.pop_back();
                        // Xóa ký tự trên màn hình
                        cout << "\b \b";
                    }
                }
                else {
                    // Kiểm tra ký tự có thể in được
                    if (cKey >= 32 && cKey <= 126) {
                        strID += cKey;
                        cout << cKey; // Hiển thị ký tự trên màn hình
                    }
                }
            }
            if (!checkBookID(listBook, strID)) {
                bCheckInvalidError = false;
                bCheckBorrowingError = true;
            }
            else {
                bCheckInvalidError = true;
                Node<Book>* pTemp = listBook.getHead();
                while (pTemp != NULL) {
                    if (pTemp->getData().getID() == strID) break;
                    pTemp = pTemp->getNext();
                }
                if (pTemp->getData().getStatus() == 0) {
                    pTemp = listBook.searchPreNode(pTemp);
                    if (pTemp == NULL) {
                        listBook.removeHead();
                    }
                    else {
                        listBook.removeAfter(pTemp);
                    }
                    setXY(40, 11);
                    for (char c : strInvalidError) cout << " ";
                    setXY(40, 11);
                    for (char c : strBorrowingError) cout << " ";
                    setXY(40, 11);
                    cout << "Deleted Book Which ID's " << strID << "\n";
                    break;
                }
                else {
                    bCheckBorrowingError = false;
                }
            }
        }
        updateListBook();
        setXY(40, 13);
        cout << "Press ESC to EXIT or R to RELOAD: ";
        while (true) {
            char cKey = _getch();
            if (cKey == 27) {
                system("cls");
                return;
            }
            else if (cKey == 'r' || cKey == 'R') break;
        }
    }
}

void Admin :: displayCards(LinkedList<CallCard> listCard, int iPage, int iTotalPages) {
    system("cls");
    int iRes = 0, iPos = 5, iColumn = 5;
    setTextColor(4);
    for (int i = 0;i < 6;i++) iRes += maxSetWidthDisplayCard[i];
    cout << "\n"; // 16
    for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 7;i++) cout << " ";
    cout << "LIBRARY MANAGER";
    for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 7;i++) cout << " ";
    cout << "\n\n";
    for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 12;i++) cout << " ";
    cout << "~LIST OF BOOK LOAN FORM~";
    for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 12;i++) cout << " ";
    cout << "\n";
    setTextColor(7);

    setTextColor(3);
    for (int i = 0;i < iRes + iPos * iColumn;i++) cout << "-"; cout << "\n";
    setTextColor(7);
    setTextColor(3);
    cout << left << setw(maxSetWidthDisplayCard[0] + iPos) << "LOAN ID"
        << setw(maxSetWidthDisplayCard[1] + iPos) << "READER'S ID"
        << setw(maxSetWidthDisplayCard[2] + iPos) << "BOOK'S ID"
        << setw(maxSetWidthDisplayCard[3] + iPos) << "BORROWING DATE"
        << setw(maxSetWidthDisplayCard[4] + iPos) << "DUA DATE"
        << right << "STATUS" << "\n";
    setTextColor(7);
    setTextColor(3);
    for (int i = 0;i < iRes + iPos * iColumn;i++) cout << "-"; cout << "\n";
    setTextColor(7);
    if (listCard.getSize() == 0) {
        for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 8;i++) cout << " ";
        cout << "Invalid Data";
        for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 8;i++) cout << " ";
        cout << "\n\n";
    }
    else {
        Node<CallCard>* pTemp = listCard.getHead();
        for (int i = 0;i < iPage * 10;i++) pTemp = pTemp->getNext();
        for (int i = iPage * 10; i < (iPage + 1) * 10 && i < listCard.getSize(); i++) {
            CallCard card = pTemp->getData();
            pTemp = pTemp->getNext();
            cout << left << setw(maxSetWidthDisplayCard[0] + iPos) << card.getCardID()
                << setw(maxSetWidthDisplayCard[1] + iPos) << card.getReaderID()
                << setw(maxSetWidthDisplayCard[2] + iPos) << card.getBookID()
                << setw(maxSetWidthDisplayCard[3] + iPos) << card.getBorrowDay()
                << setw(maxSetWidthDisplayCard[4] + iPos) << card.getPaymentDate()
                << right << card.getStatus() << "\n";
        }
        setTextColor(3);
        for (int i = 0;i < iRes + iPos * iColumn;i++) cout << "-"; cout << "\n";
        cout << "\n\n";
        setTextColor(7);
        cout << "Page " << iPage + 1 << " Up " << iTotalPages << "\n";
        cout << "<- Pre Page    Next Page ->\n";
    }
    cout << "Press ESC to Exit";
}
void Admin :: displayCardEntryForm(int iHeight, int iWeight) {
    string strTitle = "~TYPE SLIPS'S INFORMATION~";
    system("cls");
    setXY(20, 3);
    setTextColor(14);
    drawFrame(31, 4, iHeight, iWeight);

    setTextColor(14);
    drawFrame(45, 3, strTitle.length(), 2);
    setXY(46, 4);
    setTextColor(7);
    cout << strTitle << "\n";
}
int Admin :: checkCard(LinkedList<CallCard> listCard, LinkedList<Book> listBook, int iCardID) {
    Node<CallCard>* pTemp = listCard.getHead();
    while (pTemp != NULL) {
        if (pTemp->getData().getCardID() == iCardID) {
            if (pTemp->getData().getStatus() == 0) return 0;
            updateBookStatus(listBook, pTemp->getData().getBookID(), 0);
            CallCard newCard = pTemp->getData();
            newCard.setStatus(0);
            pTemp->setData(newCard);
            return iCardID;
        }
        pTemp = pTemp->getNext();
    }
    return -1;
}
int Admin :: checkBookStatus(LinkedList<Book> listBook, string strID) {
    Node<Book>* pTemp = listBook.getHead();
    while (pTemp != NULL) {
        if (pTemp->getData().getID() == strID) {
            return pTemp->getData().getStatus();
        }
        pTemp = pTemp->getNext();
    }
    return -1;
}
void Admin :: updateBookStatus(LinkedList<Book> listBook, string strID, int iNumber) {
    Node<Book>* pTemp = listBook.getHead();
    while (pTemp != NULL) {
        if (pTemp->getData().getID() == strID) {
            Book newBook = pTemp->getData();
            newBook.setStatus(iNumber);
            pTemp->setData(newBook);
            return;
        }
        pTemp = pTemp->getNext();
    }
}
bool Admin :: checkReaderID(LinkedList<Reader> listReader, string strID) {
    Node<Reader>* pTemp = listReader.getHead();
    while (pTemp != NULL) {
        if (pTemp->getData().getID() == strID) return false;
        pTemp = pTemp->getNext();
    }
    return true;
}
void Admin :: addCard() {
    CallCard newCard;
    string strBookID, strReaderID;
    while (true) {
        bool bCheckBorrowingError = true, bCheckInvalidError = true;
        while (true) {
            strBookID.clear();
            displayCardEntryForm(55, 7);
            setTextColor(4);
            if (!bCheckBorrowingError) {
                setTextColor(4);
                setXY(43, 13);
                cout << "Invalid Book. Please Type Again!";
            }
            else if (!bCheckInvalidError) {
                setTextColor(4);
                setXY(38, 13);
                cout << "Book is being borrowed. Please Type Again!";
            }
            setTextColor(4);
            setXY(36, 7);
            cout << "Type Book's ID: ";
            if (!processAdd(strBookID, true)) return;
            int status = checkBookStatus(listBook, strBookID);
            if (status == 0) break;
            if (status == -1) {
                bCheckBorrowingError = false;
                bCheckInvalidError = true;
            }
            else {
                bCheckInvalidError = false;
                bCheckBorrowingError = true;
            }
        }
        displayCardEntryForm(55, 7);
        setTextColor(4);
        setXY(36, 7);
        cout << "Book's ID: " << strBookID << "\n";
        bCheckInvalidError = true;
        while (true) {
            strReaderID.clear();
            displayCardEntryForm(55, 7);
            if (!bCheckInvalidError) {
                setTextColor(4);
                setXY(39, 13);
                cout << "Reader Does Not Exist. Please Type Again!";
            }
            setTextColor(4);
            setXY(36, 7);
            cout << "Book's ID: " << strBookID << "\n";
            setTextColor(4);
            setXY(36, 9);
            cout << "Type Reader's ID: ";
            if (!processAdd(strReaderID, true)) return;
            if (checkReaderID(listReader, strReaderID)) {
                bCheckInvalidError = false;
            }
            else break;
        }
        displayCardEntryForm(55, 7);
        setTextColor(4);
        setXY(36, 7);
        cout << "Book's ID: " << strBookID << "\n";
        setTextColor(4);
        setXY(36, 9);
        cout << "Reader's ID: " << strReaderID << "\n";
        newCard.setBookID(strBookID);
        newCard.setReaderID(strReaderID);
        newCard.setCardID(listCard.getSize() + 1);
        newCard.setStatus(1);
        newCard.setBorrowDay(getCurrentDate());
        newCard.setPaymentDate(getDueDate(7));
        listCard.addTail(newCard);
        updateBookStatus(listBook, newCard.getBookID(), listCard.getSize());
        setTextColor(4);
        setXY(37, 13);
        cout << "The loan slip has been successfully borrowed!";
        updateListCard();
        maxSetWidthDisplayCard[0] = max(maxSetWidthDisplayCard[0], strBookID.length());
        maxSetWidthDisplayCard[1] = max(maxSetWidthDisplayCard[1], strReaderID.length());
        setTextColor(4);
        setXY(40, 15);
        cout << "Press ESC to EXIT or R to RELOAD: ";
        while (true) {
            char cKey = _getch();
            if (cKey == 27) {
                system("cls");
                return;
            }
            else if (cKey == 'r' || cKey == 'R') break;
        }
    }
}
void Admin :: readListCard() {
    string strLine, strRes;
    openFile(FILE_PHIEU_MUON);
    while (getline(file, strLine)) {
        strLine += '|';
        if (strLine == "|") continue;
        CallCard newCard;
        int iCnt = 0;
        for (int i = 0;i < strLine.length();i++) {
            if (strLine[i] == '|') {
                switch (iCnt)
                {
                case 0:
                    newCard.setCardID(stoi(strRes));
                    maxSetWidthDisplayCard[0] = max(maxSetWidthDisplayCard[0], strRes.length());
                    break;
                case 1:
                    newCard.setReaderID(strRes);
                    maxSetWidthDisplayCard[1] = max(maxSetWidthDisplayCard[1], strRes.length());
                    break;
                case 2:
                    newCard.setBookID(strRes);
                    updateBookStatus(listBook, strRes, listCard.getSize() + 1);
                    maxSetWidthDisplayCard[2] = max(maxSetWidthDisplayCard[2], strRes.length());
                    break;
                case 3:
                    newCard.setBorrowDay(strRes);
                    maxSetWidthDisplayCard[3] = max(maxSetWidthDisplayCard[3], strRes.length());
                    break;
                case 4:
                    newCard.setPaymentDate(strRes);
                    maxSetWidthDisplayCard[4] = max(maxSetWidthDisplayCard[4], strRes.length());
                    break;
                case 5:
                    newCard.setStatus(stoi(strRes));
                    if (newCard.getStatus() == 0) updateBookStatus(listBook, newCard.getBookID(), 0);
                    break;
                }
                iCnt++; strRes = "";
            }
            else strRes += strLine[i];
        }
        listCard.addTail(newCard);
    }
    closeFile(FILE_PHIEU_MUON);
}
void Admin :: showCard() {
    int iPage = 0;
    int iTotalPages = (listCard.getSize() + 9) / 10;
    displayCards(listCard, iPage, iTotalPages);
    while (true) {
        int cKey = _getch();
        if (cKey == 224) {
            cKey = _getch();
            switch (cKey) {
            case 75: // Left arrow
                if (iPage > 0) iPage--;
                break;
            case 77: // Right arrow
                if (iPage < iTotalPages - 1 > 0) iPage++;
                break;
            }
        }
        else if (cKey == 27) break;
        displayCards(listCard, iPage, iTotalPages);
    }
    system("cls");
}
void Admin :: payCard() {
    string strCardID;
    while (true) {
        bool bCheckInvalidError = true, bCheckBrowwingError = true;
        while (true) {
            displayCardEntryForm(55, 5);
            if (!bCheckInvalidError) {
                setTextColor(4);
                setXY(43, 11);
                cout << "The loan slips does not existed!";
            }
            else if (!bCheckBrowwingError) {
                setTextColor(4);
                setXY(43, 11);
                cout << "The loan slip has been returned!";
            }
            if (bCheckInvalidError && bCheckBrowwingError) displayCardEntryForm(55, 5);
            setTextColor(4);
            setXY(38, 7);
            cout << "Enter the loan ID to return the book: ";
            if (!processAdd(strCardID, false)) return;
            int iRes = checkCard(listCard, listBook, stoi(strCardID));
            if (iRes == -1) {
                bCheckInvalidError = false;
                bCheckBrowwingError = true;
            }
            else if (iRes == 0) {
                bCheckBrowwingError = false;
                bCheckInvalidError = true;
            }
            else {
                setXY(43, 11);
                for (int i = 0; i < 100; i++) cout << " ";
                setTextColor(4);
                setXY(46, 11);
                cout << "Book successfully returned!";
                break;
            }
        }
        updateListCard();
        setXY(43, 13);
        cout << "Press ESC to EXIT or R to RELOAD: ";
        while (true) {
            char cKey = _getch();
            if (cKey == 27) {
                system("cls");
                return;
            }
            else if (cKey == 'r' || cKey == 'R') break;
        }
    }
}
void Admin :: updateListCard() {
    openFile(FILE_PHIEU_MUON);
    clearFile(FILE_PHIEU_MUON);
    if (listCard.getSize() == 0) {
        file << "Invalid Data";
    }
    else {
        Node<CallCard>* pTemp = listCard.getHead();
        for (int i = 0; i < listCard.getSize(); i++) {
            CallCard newCard = pTemp->getData();
            pTemp = pTemp->getNext();
            file << newCard.getCardID() << "|" << newCard.getReaderID() << "|" << newCard.getBookID() << "|" << newCard.getBorrowDay() <<
                "|" << newCard.getPaymentDate() << "|" << newCard.getStatus() << "\n";
        }
    }
    closeFile(FILE_PHIEU_MUON);
}

void Admin :: displayReader(LinkedList<Reader> listReader, int iPage, int iTotalPages) {
    system("cls");
    int iRes = 0, iPos = 5, iColumn = 2;
    setTextColor(4);
    for (int i = 0;i < 3;i++) iRes += maxSetWidthDisplayReader[i];
    cout << "\n"; // 16
    for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 7;i++) cout << " ";
    cout << "LIBRARY MANAGER";
    for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 7;i++) cout << " ";
    cout << "\n\n";
    for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 7;i++) cout << " ";
    cout << "~ACCOUNT LIST~";
    for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 7;i++) cout << " ";
    cout << "\n";
    setTextColor(7);
    setTextColor(3);
    for (int i = 0;i < iRes + iPos * iColumn;i++) cout << "-"; cout << "\n";
    setTextColor(7);
    setTextColor(3);
    cout << left << setw(maxSetWidthDisplayReader[0] + iPos) << "RENDER'S ID"
        << setw(maxSetWidthDisplayReader[1] + iPos) << "FULL NAME"
        << right << "REGISTRATION DATE" << "\n";
    setTextColor(7);
    setTextColor(3);
    for (int i = 0;i < iRes + iPos * iColumn;i++) cout << "-"; cout << "\n";
    setTextColor(7);
    if (listReader.getSize() == 0) {
        for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 8;i++) cout << " ";
        cout << "Invalid Data";
        for (int i = 0;i < (iRes + iPos * iColumn) / 2 - 8;i++) cout << " ";
        cout << "\n\n";
    }
    else {
        Node<Reader>* pTemp = listReader.getHead();
        for (int i = 0;i < iPage * 10;i++) pTemp = pTemp->getNext();
        for (int i = iPage * 10; i < (iPage + 1) * 10 && i < listReader.getSize(); i++) {
            Reader reader = pTemp->getData();
            pTemp = pTemp->getNext();
            cout << left << setw(maxSetWidthDisplayReader[0] + iPos) << reader.getID()
                << setw(maxSetWidthDisplayReader[1] + iPos) << reader.getName()
                << right << reader.getDay() << "\n";
        }
        setTextColor(3);
        for (int i = 0;i < iRes + iPos * iColumn;i++) cout << "-"; cout << "\n";
        cout << "\n\n";
        setTextColor(7);
        cout << "Page " << iPage + 1 << " up " << iTotalPages << "\n";
        cout << "<- Pre Page    Next Page ->\n";
    }
    cout << "Press ESC to Exit";
}
void Admin :: displayReaderEntryForm(int iHeight, int iWeight) {
    string strTitle = "~TYPE USER'S INFORMATION~";
    system("cls");
    setXY(20, 3);
    setTextColor(10);
    drawFrame(31, 4, iHeight, iWeight);
    setTextColor(10);
    drawFrame(45, 3, strTitle.length(), 2);
    setXY(46, 4);
    setTextColor(7);
    cout << strTitle << "\n";
}
void Admin :: updateListReader() {
    openFile(FILE_BAN_DOC);
    clearFile(FILE_BAN_DOC);
    if (listReader.getSize() == 0) {
        file << "Invalid Data";
    }
    else {
        Node<Reader>* pTemp = listReader.getHead();
        for (int i = 0; i < listReader.getSize(); i++) {
            Reader newReader = pTemp->getData();
            pTemp = pTemp->getNext();
            file << newReader.getID() << "|" << newReader.getName() << "|" << newReader.getDay() << "\n";
        }
    }
    closeFile(FILE_BAN_DOC);
}
void Admin :: readListReader() {
    string strLine, strRes;
    openFile(FILE_BAN_DOC);
    while (getline(file, strLine)) {
        Reader newReader;
        strLine += '|';
        if (strLine == "|") continue;
        int iCnt = 0;
        for (int i = 0;i < strLine.length();i++) {
            if (strLine[i] == '|') {
                switch (iCnt)
                {
                case 0:
                    newReader.setID(strRes);
                    maxSetWidthDisplayReader[0] = max(maxSetWidthDisplayReader[0], strRes.length());
                    break;
                case 1:
                    newReader.setName(strRes);
                    maxSetWidthDisplayReader[1] = max(maxSetWidthDisplayReader[1], strRes.length());
                    break;
                case 2:
                    newReader.setDay(strRes);
                    maxSetWidthDisplayReader[2] = max(maxSetWidthDisplayReader[2], strRes.length());
                    break;
                }
                iCnt++; strRes = "";
            }
            else strRes += strLine[i];
        }
        listReader.addTail(newReader);
    }
    closeFile(FILE_BAN_DOC);
}
void Admin :: addReader() {
    Reader newReader;
    string strReaderID, strReaderName, strReaderDay;
    while (true) {
        bool bCheckInvalidError = true;
        while (true) {
            strReaderID.clear();
            displayReaderEntryForm(55, 9);
            setTextColor(4);
            if (!bCheckInvalidError) {
                setXY(43, 16);
                cout << "Reader's ID Has Been Duplicated";
            }
            setXY(36, 7);
            cout << "Enter Reader's ID: ";
            if (!processAdd(strReaderID, true)) return;
            if (checkReaderID(listReader, strReaderID)) break;
            else bCheckInvalidError = false;
        }
        displayReaderEntryForm(55, 9);
        setTextColor(4);

        setXY(36, 7);
        cout << "Reader's ID: " << strReaderID << "\n";

        setXY(36, 9);
        cout << "Enter Reader's Name: ";
        if (!processAdd(strReaderName, true)) return;
        displayReaderEntryForm(55, 9);
        setTextColor(4);

        setXY(36, 7);
        cout << "Reader's ID: " << strReaderID << "\n";
        setXY(36, 9);
        cout << "Reader's Name: " << strReaderName << "\n";
        strReaderDay = getCurrentDate();
        setXY(36, 11);
        cout << "Registration Date: " << strReaderDay << "\n";

        newReader.setID(strReaderID);
        newReader.setName(strReaderName);
        newReader.setDay(strReaderDay);

        listReader.addTail(newReader);
        setXY(48, 15);
        cout << "Sign Up Successfully!";
        updateListReader();
        listReader.SelectionSort();

        maxSetWidthDisplayReader[0] = max(maxSetWidthDisplayReader[0], strReaderID.length());
        maxSetWidthDisplayReader[1] = max(maxSetWidthDisplayReader[1], strReaderName.length());

        setXY(42, 17);
        cout << "Press ESC to EXIT or R to RELOAD: ";
        while (true) {
            char cKey = _getch();
            if (cKey == 27) {
                system("cls");
                return;
            }
            else if (cKey == 'r' || cKey == 'R') break;
        }
    }
}
void Admin :: showReader() {
    int iPage = 0;
    int iTotalPages = (listReader.getSize() + 9) / 10;
    displayReader(listReader, iPage, iTotalPages);
    while (true) {
        int cKey = _getch();
        if (cKey == 224) {
            cKey = _getch();
            switch (cKey) {
            case 75: // Left arrow
                if (iPage > 0) iPage--;
                break;
            case 77: // Right arrow
                if (iPage < iTotalPages - 1 > 0) iPage++;
                break;
            }
        }
        else if (cKey == 27) break;
        displayReader(listReader, iPage, iTotalPages);
    }
    system("cls");
}
bool Admin :: checkReaderBorrowStatus(LinkedList<CallCard> listCard, string strID) {
    Node<CallCard>* pTemp = listCard.getHead();
    while (pTemp != NULL) {
        if (pTemp->getData().getReaderID() == strID && pTemp->getData().getStatus() == 1) {
            return false;
        }
        pTemp = pTemp->getNext();
    }
    return true;
}
void Admin :: deleteReader() {
    char cKey;
    while (true) {
        string strID;
        bool bCheckInvalidError = true, bCheckBorrowingError = true;
        while (true) {
            strID.clear();
            string strInvalidError = "Invalid Reader. Please type again !";
            string strBorrowingError = "Reader is borrowing book! Can't be Deleted!";
            displayReaderEntryForm(55, 5);
            setTextColor(4);
            if (!bCheckBorrowingError) {
                setXY(40, 11);
                cout << strBorrowingError;
            }
            else if (!bCheckInvalidError) {
                setXY(42, 11);
                cout << strInvalidError;
            }
            bCheckBorrowingError = true;
            bCheckInvalidError = true;
            setXY(36, 7);
            cout << "Type Reader's ID to Delete: ";
            while (true)
            {
                cKey = _getch();  // Đọc ký tự mà không hiển thị trên màn hình
                if (cKey == 27) {  // 27 là mã ASCII của phím ESC
                    system("cls");
                    return;
                }
                else if (cKey == 13 && strID != "") { // 13 là mã ASCII của phím Enter
                    break; // Kết thúc nhập dữ liệu
                }
                else if (cKey == 8) { // 8 là mã ASCII của phím Backspace
                    if (!strID.empty()) {
                        strID.pop_back();
                        // Xóa ký tự trên màn hình
                        cout << "\b \b";
                    }
                }
                else {
                    // Kiểm tra ký tự có thể in được
                    if (cKey >= 32 && cKey <= 126) {
                        strID += cKey;
                        cout << cKey; // Hiển thị ký tự trên màn hình
                    }
                }
            }
            if (checkReaderID(listReader, strID)) {
                bCheckInvalidError = false;
                bCheckBorrowingError = true;
            }
            else {
                bCheckInvalidError = true;
                Node<Reader>* pTemp = listReader.getHead();
                while (pTemp != NULL) {
                    if (pTemp->getData().getID() == strID) break;
                    pTemp = pTemp->getNext();
                }
                if (checkReaderBorrowStatus(listCard, strID)) {
                    pTemp = listReader.searchPreNode(pTemp);
                    if (pTemp == NULL) {
                        listReader.removeHead();
                    }
                    else {
                        listReader.removeAfter(pTemp);
                    }
                    setXY(40, 11);
                    for (char c : strInvalidError) cout << " ";
                    setXY(40, 11);
                    for (char c : strBorrowingError) cout << " ";
                    setXY(40, 11);
                    cout << "Deleted Reader Which ID's " << strID << "\n";
                    break;
                }
                else {
                    bCheckBorrowingError = false;
                }
            }
        }
        updateListReader();
        setXY(40, 13);
        cout << "Press ESC to EXIT or R to RELOAD: ";
        while (true) {
            char cKey = _getch();
            if (cKey == 27) {
                system("cls");
                return;
            }
            else if (cKey == 'r' || cKey == 'R') break;
        }
    }
}

void Admin :: displayMenu(string* pListMenu, int iNumberOfItem, int iSelected, int iX, int iY) {
    for (int i = 0;i < iNumberOfItem;i++) {
        setXY(37, 8 + i * 5);
        if (i == iSelected) {
            setTextColor(14);
            cout << ">> " << pListMenu[i];
            resetTextColor();
        }
        else cout << "   " << pListMenu[i];
    }
}
string* Admin:: getMenu1() {
    string* pRes = new string[3];
    pRes[0] = "Book Manage";
    pRes[1] = "Manage Loan Slips";
    pRes[2] = "Register";
    return pRes;
}
string* Admin:: getMenu2() {
    string* pRes = new string[3];
    pRes[0] = "Book Display";
    pRes[1] = "Add Books";
    pRes[2] = "Delete Books";
    return pRes;
}
string* Admin:: getMenu3() {
    string* pRes = new string[3];
    pRes[0] = "Display Loan Slips";
    pRes[1] = "Borrow Books";
    pRes[2] = "Return books";
    return pRes;
}
string* Admin :: getMenu4() {
    string* pRes = new string[3];
    pRes[0] = "Show account";
    pRes[1] = "Register an account";
    pRes[2] = "Delete an account";
    return pRes;
}

void Admin :: Start() {
    int iCnt = 0, iX = 45, iY = 15; // Y la doc, X la ngang
    Admin Admin;
    Admin.readListBook();
    Admin.readListCard();
    Admin.readListReader();

    string* pMenu1 = getMenu1();
    string* pMenu2 = getMenu2();
    string* pMenu3 = getMenu3();
    string* pMenu4 = getMenu4();

    while (true) {
        string strUsername, strPassword;
        int iLine1 = 0, iLine2 = 0, iLine3 = 0, iLine4 = 0;
        bool bExit1 = false, bExit2 = false, bExit3 = false, bExit4 = false;

        setTextColor(8);
        printRString(g_strTitle, 33, 0);
        setXY(0, 0);

        printRString(g_strCity, 0, 26);
        setXY(0, 0);

        setTextColor(3);
        drawLoginDisplay(39, 10);

        setTextColor(3);
        drawFrame(30, 7, 58, 16);

        setXY(54, 11);
        strUsername.clear();
        char cKey;
        while (true) {
            while (true) {
                cKey = _getch();  // Đọc ký tự mà không hiển thị trên màn hình
                if (cKey == 27) {  // 27 là mã ASCII của phím ESC
                    // Người dùng đã nhấn ESC
                    system("cls");
                    return;
                }
                else if (cKey == 13) { // 13 là mã ASCII của phím Enter  
                    break; // Kết thúc nhập dữ liệu
                }
                else if (cKey == 8) { // 8 là mã ASCII của phím Backspace
                    if (!strUsername.empty()) {
                        strUsername.pop_back();
                        // Xóa ký tự trên màn hình
                        cout << "\b \b";
                    }
                }
                else {
                    // Kiểm tra ký tự có thể in được
                    strUsername += cKey;
                    cout << cKey; // Hiển thị ký tự trên màn hình
                }
            }
            if (strUsername == "") {
                setXY(54, 11);
            }
            else break;
        }

        strPassword.clear();
        setXY(54, 15);
        while (true) {
            while (true) {
                cKey = _getch();  // Đọc ký tự mà không hiển thị trên màn hình
                if (cKey == 27) {  // 27 là mã ASCII của phím ESC
                    // Người dùng đã nhấn ESC
                    system("cls");
                    return;
                }
                else if (cKey == 13) { // 13 là mã ASCII của phím Enter
                    break; // Kết thúc nhập dữ liệu
                }
                else if (cKey == 8) { // 8 là mã ASCII của phím Backspace
                    if (!strPassword.empty()) {
                        strPassword.pop_back();
                        // Xóa ký tự trên màn hình
                        cout << "\b \b";
                    }
                }
                else {
                    // Kiểm tra ký tự có thể in được
                    strPassword += cKey;
                    cout << "*"; // Hiển thị ký tự trên màn hình
                }
            }
            if (strPassword == "") {
                setXY(54, 15);
            }
            else break;
        }

        if (Admin.checkLogin(strUsername, strPassword)) {
            setXY(49, 25);
            cout << "Login Successfully" << endl;
            setDelayTime(1000);
            system("cls");
            setXY(51, 5);
            setTextColor(3);
            showCursor(false);
            cout << "MAIN MENU";
            setXY(0, 0);

            setTextColor(12);
            drawFrame(31, 4, 50, 17);
            drawFrame(35, 7, 42, 2);
            drawFrame(35, 12, 42, 2);
            drawFrame(35, 17, 42, 2);
            displayMenu(pMenu1, 3, 0, iX, iY);
            setTextColor(3);
            printRString(g_strLogo, 26, 22);
            setXY(0, 0);
            while (!bExit1) {
                if (_kbhit()) {
                    int x = getMove();
                    switch (x) {
                    case 1:
                        iLine1++;
                        if (iLine1 >= 3) iLine1 = 0;
                        break;
                    case 2:
                        iLine1--;
                        if (iLine1 < 0) iLine1 = 3 - 1;
                        break;
                    case 5:
                        system("cls");
                        if (iLine1 == 0) {
                            showCursor(false);
                            bExit2 = false;
                            setXY(52, 5);
                            setTextColor(4);
                            cout << "BOOK MANAGEMENT" << endl;
                            setTextColor(11);
                            drawFrame(30, 4, 58, 17);
                            drawFrame(34, 7, 50, 2);
                            drawFrame(34, 12, 50, 2);
                            drawFrame(34, 17, 50, 2);
                            displayMenu(pMenu2, 3, 0, iX, iY);
                            setTextColor(7);
                            printRString(g_strBook, 92, 8);
                            while (!bExit2) {
                                if (_kbhit()) {
                                    int x = getMove();
                                    switch (x)
                                    {
                                    case 1:
                                        iLine2++;
                                        if (iLine2 >= 3) iLine2 = 0;
                                        break;
                                    case 2:
                                        iLine2--;
                                        if (iLine2 < 0) iLine2 = 3 - 1;
                                        break;
                                    case 5:
                                        showCursor(true);
                                        if (iLine2 == 0) Admin.showBook();
                                        else if (iLine2 == 1) Admin.addBook();
                                        else Admin.deleteBook();
                                        break;
                                    case 8:
                                        showCursor(false);
                                        iLine2 = 0;
                                        bExit2 = true;
                                        break;
                                    }
                                    showCursor(false);
                                    setXY(52, 5);
                                    setTextColor(4);
                                    cout << "BOOK MANAGEMENT" << endl;
                                    setTextColor(11);
                                    drawFrame(30, 4, 58, 17);
                                    drawFrame(34, 7, 50, 2);
                                    drawFrame(34, 12, 50, 2);
                                    drawFrame(34, 17, 50, 2);
                                    displayMenu(pMenu2, 3, iLine2, iX, iY);
                                    setTextColor(7);
                                    printRString(g_strBook, 92, 8);
                                }
                            }
                        }
                        else if (iLine1 == 1) {
                            showCursor(false);
                            bExit3 = false;
                            setTextColor(13);
                            setXY(52, 5);
                            setTextColor(4);
                            cout << "MANAGE LOAN SLIPS" << endl;
                            setTextColor(13);
                            drawFrame(30, 4, 58, 17);
                            drawFrame(34, 7, 50, 2);
                            drawFrame(34, 12, 50, 2);
                            drawFrame(34, 17, 50, 2);
                            displayMenu(pMenu3, 3, 0, iX, iY);
                            setTextColor(7);
                            printRString(g_strPhieuMuon, 92, 8);
                            while (!bExit3) {
                                if (_kbhit()) {
                                    int x = getMove();
                                    switch (x)
                                    {
                                    case 1:
                                        iLine3++;
                                        if (iLine3 >= 3) iLine3 = 0;
                                        break;
                                    case 2:
                                        iLine3--;
                                        if (iLine3 < 0) iLine3 = 3 - 1;
                                        break;
                                    case 5:
                                        showCursor(true);
                                        if (iLine3 == 0) Admin.showCard();
                                        else if (iLine3 == 1) Admin.addCard();
                                        else Admin.payCard();
                                        system("cls");
                                        break;
                                    case 8:
                                        showCursor(false);
                                        iLine3 = 0;
                                        bExit3 = true;
                                        break;
                                    }
                                    showCursor(false);
                                    setTextColor(13);
                                    setXY(52, 5);
                                    setTextColor(4);
                                    cout << "MANAGE LOAN SLIPS" << endl;
                                    setTextColor(13);
                                    drawFrame(30, 4, 58, 17);
                                    drawFrame(34, 7, 50, 2);
                                    drawFrame(34, 12, 50, 2);
                                    drawFrame(34, 17, 50, 2);
                                    displayMenu(pMenu3, 3, iLine3, iX, iY);
                                    setTextColor(7);
                                    printRString(g_strPhieuMuon, 92, 8);
                                }
                            }
                        }
                        else if (iLine1 == 2) {
                            showCursor(false);
                            bExit4 = false;
                            setTextColor(9);
                            setXY(55, 5);
                            setTextColor(4);
                            cout << "REGISTER" << endl;
                            setTextColor(9);
                            drawFrame(30, 4, 58, 17);
                            drawFrame(34, 7, 50, 2);
                            drawFrame(34, 12, 50, 2);
                            drawFrame(34, 17, 50, 2);
                            displayMenu(pMenu4, 3, 0, iX, iY);
                            while (!bExit4) {
                                if (_kbhit()) {
                                    int x = getMove();
                                    switch (x)
                                    {
                                    case 1:
                                        iLine4++;
                                        if (iLine4 >= 3) iLine4 = 0;
                                        break;
                                    case 2:
                                        iLine4--;
                                        if (iLine4 < 0) iLine4 = 3 - 1;
                                        break;
                                    case 5:
                                        showCursor(true);
                                        if (iLine4 == 0) Admin.showReader();
                                        else if (iLine4 == 1) Admin.addReader();
                                        else if (iLine4 == 2) Admin.deleteReader();
                                        system("cls");
                                        break;
                                    case 8:
                                        showCursor(false);
                                        iLine4 = 0;
                                        bExit4 = true;
                                        break;
                                    }
                                    showCursor(false);
                                    setTextColor(9);
                                    setXY(55, 5);
                                    setTextColor(4);
                                    cout << "REGISTER" << endl;
                                    setTextColor(9);
                                    drawFrame(30, 4, 58, 17);
                                    drawFrame(34, 7, 50, 2);
                                    drawFrame(34, 12, 50, 2);
                                    drawFrame(34, 17, 50, 2);
                                    displayMenu(pMenu4, 3, iLine4, iX, iY);
                                }
                            }
                        }
                        system("cls");
                        break;
                    case 8:
                        showCursor(true);
                        iLine1 = 0;
                        bExit1 = true;
                        break;
                    }
                    showCursor(false);
                    setXY(51, 5);
                    setTextColor(3);
                    cout << "MAIN MENU";
                    setTextColor(12);
                    drawFrame(31, 4, 50, 17);
                    drawFrame(35, 7, 42, 2);
                    drawFrame(35, 12, 42, 2);
                    drawFrame(35, 17, 42, 2);
                    displayMenu(pMenu1, 3, iLine1, iX, iY);
                    setTextColor(3);
                    printRString(g_strLogo, 26, 22);
                    setXY(0, 0);
                }
            }
            showCursor(true);
            system("cls");
        }
        else {
            setXY(47, 25);
            cout << "Wrong username or password!" << endl;
            setDelayTime(1000);
            iCnt++;
            if (iCnt == 3) {
                setXY(29, 27);
                cout << "You have entered incorrectly too many times. Exit the program.!" << endl;
                setDelayTime(1000);
                break;
            }
            system("cls");
        }
    }
}