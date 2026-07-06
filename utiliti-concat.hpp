#ifndef __utiliti__
#define __utiliti__
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#define max_num 100
using namespace std;
struct Number
{
    string Name;
    string Addr;
    string number;
    int type;
} TelBook[max_num];

enum MENUE
{
    VIEW = 1,
    SRCH,
    ADD,
    EDIT,
    DEL,
    SAVE,
    EXIT
};
enum TYPE
{
    HOME = 1,
    WORK,
    PUBLIC
};
enum SEARCH
{
    BYNAME = 1,
    BYNUM,
    BYTYPE
};
int info_size = 0;
bool info_change = false;
vector<string> split(string s, const string &delimiter)
{
    vector<string> tokens;
    size_t pos = 0;
    string token;
    while ((pos = s.find(delimiter)) != string::npos)
    {
        token = s.substr(0, pos);
        tokens.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    tokens.push_back(s);
    return tokens;
}

MENUE menue()
{
    int ch;
    do
    {
        system("cls");
        cout << setfill('*') << setw(70) << "*\n"
             << setfill(' ');
        cout << setw(35) << "Telphone Book\n";
        cout << setfill('*') << setw(70) << "*\n"
             << setfill(' ');
        cout << "1- View Numbers\n"
             << "2- Search a Number\n"
             << "3- Add New Numbers\n"
             << "4- Edit a Number\n"
             << "5- Delete a Number\n"
             << "6- Save Numbers\n"
             << "7- Exit.\n"
             << "Please choose an item(1-7): ";
        cin >> ch;
        if (ch < 1 || ch > 7)
        {
            cout << "Error: Your choice is invalid...\n";
            system("pause");
        }
    } while (ch < 1 || ch > 7);
    return (MENUE)ch;
}
bool saveInfo(string file_name)
{
    ofstream outFile(file_name);
    if (!outFile)
    {
        cout << "Error: Can not open <" << file_name << ">.\n";
        return false;
    }
    outFile << info_size << endl;
    for (int i = 0; i < info_size; i++)
    {
        outFile << TelBook[i].Name << ","
                << TelBook[i].Addr << ","
                << TelBook[i].number << ","
                << TelBook[i].type << "\n";
    }
    outFile.close();
    info_change = false;
    return true;
}

bool loadInfo(string file_name)
{
    ifstream inFile(file_name);
    if (!inFile)
    {
        cout << "Error: Can not open <" << file_name << ">.\n";
        return false;
    }
    vector<string> tokens;
    inFile >> info_size;
    inFile.ignore(100, '\n');
    string tmp;
    for (int i = 0; i < info_size; i++)
    {
        getline(inFile, tmp);
        tokens = split(tmp, ",");
        TelBook[i].Name = tokens[0];
        TelBook[i].Addr = tokens[1];
        TelBook[i].number = tokens[2];
        TelBook[i].type = atoi(tokens[3].c_str());
    }
    inFile.close();
    return true;
}

void printTelBook(int index = -1)
{
    cout << setfill('-') << setw(80) << "-" << endl
         << setfill(' ') << setw(45) << "Telephone Book" << endl
         << setfill('-') << setw(80) << "-" << endl
         << setfill(' ');
    cout << setw(25) << "Name" << setw(25) << "Address" << setw(20) << "Number" << setw(10) << "type" << endl
         << setfill('-') << setw(80) << "-" << endl
         << setfill(' ');
    if (index < 0)
    {
        for (int i = 0; i < info_size; i++)
            cout << setw(25) << TelBook[i].Name
                 << setw(25) << TelBook[i].Addr
                 << setw(20) << TelBook[i].number
                 << setw(10) << TelBook[i].type << endl
                 << setfill('-') << setw(80) << "-" << endl
                 << setfill(' ');
    }
    else
    {
        cout << setw(25) << TelBook[index].Name
             << setw(25) << TelBook[index].Addr
             << setw(20) << TelBook[index].number
             << setw(10) << TelBook[index].type << endl
             << setfill('-') << setw(80) << "-" << endl
             << setfill(' ');
    }
}
// Type=1  ==> By Name
// Type=2  ==> By Number
int search(string x, SEARCH type)
{
    for (int i = 0; i < info_size; i++)
    {
        if ((type == BYNAME && x == TelBook[i].Name) ||
            (type == BYNUM && x == TelBook[i].number))
            return i;
    }
    return -1;
}
int searchType(int type)
{
    for (int i = 0; i < info_size; i++)
    {
        if (TelBook[i].type == type)
            printTelBook(i);
    }
    return -1;
}
void searchMenue(string title = "Search a Number\n")
{
    system("cls");
    int ch;
    do
    {
        system("cls");
        cout << setfill('*') << setw(70) << "*\n"
             << setfill(' ');
        cout << setw(35) << title;
        cout << setfill('*') << setw(70) << "*\n"
             << setfill(' ');
        cout << "1- By Name\n"
             << "2- By Number\n"
             << "3- BY Type\n"
             << "4- Return\n"
             << "Please choose an item(1-4): ";
        cin.ignore(100, '\n');
        cin >> ch;
        if (ch < 1 || ch > 4)
        {
            cout << "Error: Your choice is invalid...\n";
            system("pause");
        }
    } while (ch < 1 || ch > 4);
    if (ch == 4)
        return;
    string msg = (ch == BYNAME) ? "Enter name:" : (ch == BYNUM) ? "Enter tel. num.:": "Enter your type: ";
    cout << msg;
    int ret;
    if (ch == BYTYPE)
    {
        int type;
        cin >> type;
        cin.ignore(100, '\n');
        ret = searchType(type);
        return;
    }
    else
    {
        string tmp;
        cin.ignore(100, '\n');
        getline(cin, tmp);
        ret = search(tmp, (SEARCH)ch);
    }
    if (ret < 0)
    {
        cout << "Infomation not found.\n";
    }
    else
    {
        printTelBook(ret);
    }
}
void addMenue()
{
    system("cls");
    cout << setfill('*') << setw(70) << "*\n"
         << setfill(' ');
    cout << setw(35) << "Add a Number\n";
    cout << setfill('*') << setw(70) << "*\n"
         << setfill(' ');
    string name, addr, tel;
    int type;
    if (info_size == max_num)
    {
        cout << "Tel Book is full. \nCan not add new number\n";
        return;
    }
    cout << "Enter Name: ";
    cin.ignore(100, '\n');
    getline(cin, name);
    cout << "Enter Address: ";
    getline(cin, addr);
    cout << "Enter Tel. Num.: ";
    getline(cin, tel);
    while (true)
    {
        cout << "Enter Type(Home=1, Work=2, Public=3): ";
        cin >> type;
        if (type == 1 || type == 2 || type == 3)
        {
            break;
        }

        cout << "error! Please enter 1, 2,3: \n";
        cin.clear();
        cin.ignore(100, '\n');
    }
    if (search(name, BYNAME) < 0 && search(tel, BYNUM) < 0)
    {
        TelBook[info_size].Name = name;
        TelBook[info_size].Addr = addr;
        TelBook[info_size].number = tel;
        TelBook[info_size].type = type;
        info_size++;
        cout << "Adding sucessfull....\n";
        info_change = true;
    }
    else
    {
        cout << "Error: number of name is duplicate.\n";
    }
}
void delMenue()
{
    system("cls");
    int ch;
    do
    {
        system("cls");
        cout << setfill('*') << setw(70) << "*\n"
             << setfill(' ');
        cout << setw(35) << "Delete a Number\n";
        cout << setfill('*') << setw(70) << "*\n"
             << setfill(' ');
        cout << "1- By Name\n"
             << "2- By Number\n"
             << "3- By Type\n"
             << "4- Return\n"
             << "Please choose an item(1-4): ";
        cin.ignore(100, '\n');
        cin >> ch;
        if (ch < 1 || ch > 4)
        {
            cout << "Error: Your choice is invalid...\n";
            system("pause");
        }
    } while (ch < 1 || ch > 4);
    if (ch == 4)
        return;
    string msg = (ch == BYNAME) ? "Enter name: " : (ch == BYNUM) ? "Enter tel. num.: ": "Enter your type: ";
    cout << msg;
    int index;
    if (ch == BYTYPE)
    {
        int type;
        cout << "Enter Type(Home=1, Work=2, Public=3): ";
        cin >> type;
        cin.ignore(100, '\n');
        string name;
        cout << "Enter Name: ";
        getline(cin, name);
        index = -1;
        for (int i = 0; i < info_size; i++)
        {
            if (TelBook[i].type == type &&
                TelBook[i].Name == name)
            {
                index = i;
                break;
            }
        }
    }
    else
    {
        string tmp;
        cin.ignore(100, '\n');
        getline(cin, tmp);
        index = search(tmp, (SEARCH)ch);
    }
    if (index < 0)
    {
        cout << "Infomation not found.\n";
    }
    else
    {
        for (int i = index; i < info_size - 1; i++)
            TelBook[i] = TelBook[i + 1];
        info_change = true;
        info_size--;
        cout << "Information deleted successfully.\n";
    }
}
void editmenu()
{
    system("cls");
    cout << setfill('*') << setw(70) << "*\n"
         << setfill(' ');
    cout << setw(35) << "edit a Number\n";
    cout << setfill('*') << setw(70) << "*\n"
         << setfill(' ');
    int z;
    do
    {
        cout << "1- Edit Name\n"
             << "2- Edit Address\n"
             << "3- Edit Number\n"
             << "4- Edit Type\n"
             << "5- Return\n"
             << "Please choose item (1-5): ";
        cin >> z;
        if (z < 1 || z > 5)
        {
            cout << "Invalid choice! try again.\n\n";
        }
        if (z == 5)
            return;
    } while (z < 1 || z > 5);
    string name;
    cout << "Enter Name: ";
    cin.ignore(100, '\n');
    getline(cin, name);
    int index = search(name, BYNAME);
    if (index < 0)
    {
        cout << "Infomation not found.\n";
        return;
    }
    switch (z)
    {
    case 1:
        cout << "New Name: ";
        getline(cin, TelBook[index].Name);
        break;
    case 2:
        cout << "New Address: ";
        getline(cin, TelBook[index].Addr);
        break;
    case 3:
        cout << "New Number: ";
        getline(cin, TelBook[index].number);
        break;
    case 4:
        cout << "New Type(Home=1, Work=2, Public=3): ";
        cin >> TelBook[index].type;
        break;
    }
    info_change = true;
    cout << "Edit successfully .\n";
}
#endif