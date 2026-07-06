#include <iostream>
#include "utiliti-concat.hpp"
using namespace std;
int main()
{
    MENUE ch;
    if (!loadInfo("telbook.txt"))
    {
        saveInfo("telbook.txt");
        loadInfo("telbook.txt");
    }
    do
    {
        ch = menue();
        switch (ch)
        {
        case VIEW:
            printTelBook();
            break;
        case ADD:
            addMenue();
            break;
        case EDIT:
            editmenu();
            break;
        case DEL:
            delMenue();
            break;
        case SAVE:
            if (saveInfo("telbook.txt"))
                cout << "Ok, file created.\n";
            else
                cout << "Error, file can not created.\n";
            break;
        case SRCH:
            searchMenue();
            break;
        default:
            break;
        }
        if (ch != EXIT)
            system("pause");
    } while (ch != EXIT);
    if (info_change)
    {
        cout << "Information changed, do you want save it (y/n)?";
        char ch;
        cin.ignore(100, '\n');
        cin.get(ch);
        if (ch == 'y' || ch == 'Y')
        {
            if (saveInfo("telbook.txt"))
                cout << "Ok, Information Saved.\n";
            else
                cout << "Error, file can not created.\n";
        }
        system("pause");
    }
}
