#include "general_functions.h"
#include "core_functions.h"
#include <iostream>
#include <fstream>
#include <conio.h> // For getch()
#include <cstdio>  // For remove() and rename()
#include <cctype>  // For tolower()
#include <chrono>
#include <iomanip> // for put_time
#include <sstream> // for stringstream

using namespace std;

// Function prototypes
void mainmenu();
void addbooks();
void deletebooks();
void searchbooks();
void viewbooks();
// void change_password(); // Assuming this is defined elsewhere
void adminsignup();  // Assuming this is defined elsewhere
void adminsignin();  // Assuming this is defined elsewhere
void creditNclose(); // Assuming this is defined elsewhere
void showLogs();

void showLogs()
{
    system("cls");
    ifstream logFile("activity.log");
    if (!logFile)
    {
        gotoxy(10, 5);
        cout << "No log file found.";
        getch();
        return;
    }

    gotoxy(10, 5);
    cout << "************************** Activity Log **************************";

    string line;
    int lineNumber = 6;
    while (getline(logFile, line))
    {
        gotoxy(10, lineNumber++);
        cout << line;
        if (lineNumber > 20) // Limit the number of lines shown on the screen
        {
            gotoxy(10, 22);
            cout << "Press any key to scroll...";
            getch();
            lineNumber = 6;
            system("cls");
            gotoxy(10, 5);
            cout << "************************** Activity Log **************************";
        }
    }
    logFile.close();

    gotoxy(10, lineNumber);
    cout << "Press ENTER to return to the main menu.";
    while (getch() != 13) // Wait for ENTER key to return to the main menu
    {
    }
    mainmenu();
}

// Logging function
void logActivity(const string &activity)
{
    ofstream logFile("activity.log", ios::app); // Open the log file in append mode
    if (!logFile)
    {
        cerr << "Error opening log file!" << endl;
        return;
    }

    // Get the current time
    auto now = chrono::system_clock::now();
    time_t now_time = chrono::system_clock::to_time_t(now);
    tm *local_time = localtime(&now_time);

    // Format the timestamp
    stringstream timestamp;
    timestamp << put_time(local_time, "%Y-%m-%d %H:%M:%S");

    // Write the log entry
    logFile << "[" << timestamp.str() << "] " << activity << endl;
    logFile.close();
}

int main()
{
    ifstream login("password.dat", ios::binary);
    if (!login)
    {
        gotoxy(10, 9);
        cout << "Database does not exist. Be an administrator. Sign Up";
        adminsignup();
    }
    else
    {
        adminsignin();
    }
    mainmenu();
    return 0;
}

void mainmenu()
{
    while (true)
    {
        system("cls");
        gotoxy(20, 3);
        cout << "\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2 MAIN MENU \xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2";
        gotoxy(20, 5);
        cout << "\xDB\xDB\xDB\xDB\xB2 1. Add Books";
        gotoxy(20, 7);
        cout << "\xDB\xDB\xDB\xDB\xB2 2. Delete Book";
        gotoxy(20, 9);
        cout << "\xDB\xDB\xDB\xDB\xB2 3. Search Book";
        gotoxy(20, 11);
        cout << "\xDB\xDB\xDB\xDB\xB2 4. View Book List";
        gotoxy(20, 13);
        cout << "\xDB\xDB\xDB\xDB\xB2 5. Change Password";
        gotoxy(20, 15);
        cout << "\xDB\xDB\xDB\xDB\xB2 6. Show Logs";
        gotoxy(20, 17);
        cout << "\xDB\xDB\xDB\xDB\xB2 7. Close Application";
        gotoxy(20, 19);
        cout << "\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2tima\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2";
        gotoxy(20, 21);
        cout << "Enter your choice:";
        switch (getch())
        {
        case '1':
            addbooks();
            break;
        case '2':
            deletebooks();
            break;
        case '3':
            searchbooks();
            break;
        case '4':
            viewbooks();
            break;
        case '5':
            change_password();
            gotoxy(10, 13);
            cout << "Press any key to continue....";
            getch();
            break;
        case '6':
            showLogs();
            break;
        case '7':
            creditNclose();
            return;
        default:
            gotoxy(10, 23);
            cout << "\aWrong Entry! Please re-enter the correct option";
            getch(); // Holds the screen until a key is pressed
        }
    }
}

void addbooks()
{
    system("cls");
    int choice;
    add_window();
    gotoxy(20, 22);
    cout << "Enter your choice:";
    cin >> choice;
    if (choice == 7)
        mainmenu();
    system("cls");

    fstream fp("Record.dat", ios::in | ios::out | ios::binary | ios::app);
    if (getdata(choice) == 1)
    {
        book.cat = catagories[choice - 1];
        fp.write(reinterpret_cast<char *>(&book), sizeof(book));
        fp.close();

        // Log the addition
        stringstream logEntry;
        logEntry << "Book added: ID " << book.id << ", Name " << book.name;
        logActivity(logEntry.str());

        gotoxy(21, 14);
        cout << "The record is successfully saved";
        gotoxy(21, 15);
        cout << "Save any more? (Y/N):";
        if (tolower(getch()) == 'n')
            mainmenu();
        else
        {
            system("cls");
            addbooks();
        }
    }
    fp.close();
}

void deletebooks()
{
    system("cls");
    int d;
    bool findBook = false;
    char another = 'y';
    while (tolower(another) == 'y')
    {
        system("cls");
        gotoxy(10, 5);
        cout << "Enter the Book ID to delete:";
        cin >> d;

        ifstream fp("Record.dat", ios::binary);
        ofstream ft("test.dat", ios::binary);

        while (fp.read(reinterpret_cast<char *>(&book), sizeof(book)))
        {
            if (book.id == d)
            {
                gotoxy(10, 7);
                cout << "The book record is available";
                gotoxy(10, 8);
                cout << "Book name is " << book.id;
                gotoxy(10, 9);
                cout << "Rack No. is " << book.rackno;
                findBook = true;
                gotoxy(10, 10);
                cout << "Do you want to delete it? (Y/N):";
                if (tolower(getch()) == 'y')
                {
                    // Log the deletion
                    stringstream logEntry;
                    logEntry << "Book deleted: ID " << book.id << ", Name " << book.name;
                    logActivity(logEntry.str());

                    continue; // Skip the current record
                }
            }
            ft.write(reinterpret_cast<char *>(&book), sizeof(book)); // Write all in temporary file except the one to delete
        }

        fp.close();
        ft.close();
        remove("Record.dat");
        rename("test.dat", "Record.dat"); // Rename the temp file to the original one
        if (findBook)
        {
            gotoxy(10, 11);
            cout << "The record is successfully deleted";
        }
        else
        {
            gotoxy(10, 10);
            cout << "No record is found";
            getch();
        }
        gotoxy(10, 12);
        cout << "Delete another record? (Y/N)";
        another = getch();
    }
}

void searchbooks()
{
    system("cls");
    gotoxy(20, 6);
    cout << "*****************************Search Books*********************************";
    gotoxy(20, 10);
    cout << "\xDB\xDB\xDB\xB2 1. Search By ID";
    gotoxy(20, 14);
    cout << "\xDB\xDB\xDB\xB2 2. Search By Name";
    gotoxy(15, 20);
    cout << "Enter Your Choice:";
    switch (getch())
    {
    case '1':
        searchByID(); // Assuming searchByID() is defined elsewhere
        break;
    case '2':
        searchByName(); // Assuming searchByName() is defined elsewhere
        break;
    default:
        gotoxy(15, 22);
        cout << "Invalid Choice. Choose again...";
        getch();
        searchbooks();
    }
}

void viewbooks()
{
    int j = 4;
    system("cls");
    gotoxy(1, 1);
    cout << "*********************************Book List*****************************";
    gotoxy(2, 2);
    cout << " CATEGORY     ID    BOOK NAME     AUTHOR       QTY     PRICE     RackNo ";

    ifstream fp("Record.dat", ios::binary);
    while (fp.read(reinterpret_cast<char *>(&book), sizeof(book)))
    {
        cout.precision(2);
        cout << fixed;
        gotoxy(3, j);
        cout << book.cat;
        gotoxy(16, j);
        cout << book.id;
        gotoxy(22, j);
        cout << book.name;
        gotoxy(36, j);
        cout << book.Author;
        gotoxy(50, j);
        cout << book.quantity;
        gotoxy(57, j);
        cout << book.Price;
        gotoxy(69, j);
        cout << book.rackno;
        cout << "\n\n";
        j++;
    }
    fp.close();
    gotoxy(35, 25);
    cout << "Press ENTER to return to main menu";
    while (getch() != 13)
    {
    }
    mainmenu();
}

// void change_password()
// {
//     // Change password logic here...

//     // Log the password change
//     logActivity("Password changed.");

//     gotoxy(10, 13);
//     cout << "Password successfully changed.";
// }
