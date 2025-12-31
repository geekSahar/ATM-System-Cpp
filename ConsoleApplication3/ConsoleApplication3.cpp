
#include <iostream>
#include <fstream>    
#include <string>     
#include <limits>    
#include <vector>
#include <iomanip>
using namespace std;
struct stClient {
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool markk = false;
};
void showTransactionMenu();
void login();
void showQuickWithDrawMenu();
stClient loggedIn;
enum entransactionMenu { enQuickwithDraw = 1, enNormalWithDraw = 2 ,enDeposit=3, enCheckBalance = 4, enLog = 5 };
enum enQuickwithDrawMenu{entwenty=1,enfifty=2,enonehundred=3,entwohundred=4,enfourhundred=5,ensixhundred=6,eneighthundred=7,enonethousand=8, enExit=9};
vector<string> splitString(string s, string delim = "##") {
    int pos = 0;
    string word;
    vector<string> v;
    while ((pos = s.find(delim)) != string::npos) {
        word = s.substr(0, pos);
        if (!word.empty()) {
            v.push_back(word);
        }
        s.erase(0, pos + delim.length());

    }
    if (!s.empty()) {
        v.push_back(s);
    }
    return v;
}
stClient convertlinetorecord(string line) {
    stClient Client;
    vector<string>  v = splitString(line);
    Client.AccountNumber = v[0];
    Client.PinCode = v[1];
    Client.Name = v[2];
    Client.Phone = v[3];
    Client.AccountBalance = stod(v[4]);
    return Client;

}
vector<stClient> getLinesfromFile(string filename) {
    fstream MyFi;
    string line;
    stClient client;
    vector<stClient> v;
    MyFi.open(filename, ios::in);
    if (MyFi.is_open()) {

        while (getline(MyFi, line)) {
            if (line.empty()) continue;
            client = convertlinetorecord(line);

            v.push_back(client);
        }
        MyFi.close();

    }
    return v;

}
string convertrecordtoline(stClient client, string delim = "##") {
    string cl = "";
    cl += client.AccountNumber + delim;
    cl += client.PinCode + delim;
    cl += client.Name + delim;
    cl += client.Phone + delim;
    cl += to_string(client.AccountBalance);
    return cl;
}

void saveintofile(string filename, vector<stClient> v) {
    fstream MyFi;


    MyFi.open(filename, ios::out);
    if (MyFi.is_open()) {
        for (stClient& c : v) {
            if (!c.markk) {
                string line = convertrecordtoline(c);
                MyFi << line << endl;
            }


        }
        MyFi.close();

    }
}

void gotoBacktransactionMainMenu() {

    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    showTransactionMenu();
}
int QuickWithDrawMenue(int QuickWithDrawoption) {
    switch (QuickWithDrawoption) {
    case 1:
        return 20;
    case 2:
        return 50;
    case 3:
        return 100;
    case 4:
        return 200;
    case 5:
        return 400;
    case 6:
        return 600;
    case 7:
        return 800;
    case 8:
        return 1000;
    default:
        return 0; 
    }
}

short readchoiceanytransaction() {
    short m=0;
    cout << "Your balance is: " << loggedIn.AccountBalance;
    while (m < 1 || m>9) {
        cout << "\nchoose what do you want to do?[1 to 9]";
        cin >> m;
    }
    
    return m;
}
void performancewithdrawMenu(enQuickwithDrawMenu option) {
    if (option == 9)
        return;
    int l = QuickWithDrawMenue((int)option);
    vector<stClient> v = getLinesfromFile("MyFi.txt");
    if (l > loggedIn.AccountBalance) {
        cout << "\nthe amount exceeds your balance,make another choice.";
        gotoBacktransactionMainMenu();
        return;
    }
    char c;
    cout << "\nare you sure you want to perform this transaction(y/n): ";
    cin >> c;

    if (toupper(c) == 'Y') {
        loggedIn.AccountBalance -= l;
        for (stClient& c : v) {

            if (c.AccountNumber == loggedIn.AccountNumber) {
                c.AccountBalance -= l;
                saveintofile("MyFi.txt", v);
                cout << "Done successfully,you balance is:" << c.AccountBalance;
                break;
            }
        }

    }
    system("pause>0");
  
}
void showQuickWithDrawMenu() {

    system("cls");
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t\t Quick WithDraw Screen\n";
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t [1] 20 \t\t[2] 50.\n";
    cout << "\t\t [3] 100\t\t[4] 200.\n";
    cout << "\t\t [5] 400\t\t[6] 600.\n";
    cout << "\t\t [7] 800\t\t[8] 1000.\n";
    cout << "\t\t [9] Exit.\n";

    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    performancewithdrawMenu((enQuickwithDrawMenu)readchoiceanytransaction());
}
void deposittransaction() {
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t\t deposit Client\n";
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    vector<stClient> v = getLinesfromFile("MyFi.txt");
    double amount=0;
    while (amount <= 0) {
        cout << "Enter a positive Deposit Amount? ";
        cin >> amount;
    }
    char again;
    cout << "\nare you sure you want to perform this transaction(y/n): ";
    cin >> again;
    if (toupper(again) == 'Y') {
        loggedIn.AccountBalance += amount;
        for (stClient& c : v) {
            if (c.AccountNumber == loggedIn.AccountNumber) {
               
                c.AccountBalance += amount;
                saveintofile("MyFi.txt", v);
                cout << "Done successfully,you balance is:" << c.AccountBalance;
                break;
            }
        }
        
    }
}
void checkbalance() {
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t\t Check Balance\n";
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
   
                cout << "\nyou balance is:" << loggedIn.AccountBalance;
        
    
}

void  normalwithdraw() {
   
    double m;
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t\t Normal WithDraw Screen\n";
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    vector<stClient> v = getLinesfromFile("MyFi.txt");
    do {
        
        cout << "Enter an amount multiple of 5's: ";
        cin >> m;
        if (m> loggedIn.AccountBalance) {
            cout << "\nthe amount exceeds your balance,make another choice.";
            gotoBacktransactionMainMenu();
            return;
        }
    } while ((int)m % 5 != 0);

    char c;
    cout << "\nare you sure you want to perform this transaction(y/n): ";
    cin >> c;

    if (toupper(c) == 'Y') {
        loggedIn.AccountBalance -= m;
        for (stClient& c : v) {

            if (c.AccountNumber == loggedIn.AccountNumber) {
                c.AccountBalance -= m;
                saveintofile("MyFi.txt", v);
                cout << "Done successfully,you balance is:" << c.AccountBalance;
                break;
            }
        }

    }
    system("pause>0");
   
}
void performanceTransactionMenu(entransactionMenu option) {

    switch (option) {
    case entransactionMenu::enQuickwithDraw:
    {
        system("cls");
        showQuickWithDrawMenu();
        gotoBacktransactionMainMenu();
        break;
    }
    case entransactionMenu::enNormalWithDraw:
    {
        system("cls");
        normalwithdraw();
        gotoBacktransactionMainMenu();
        break;
    }
    case entransactionMenu::enDeposit:
    {
        system("cls");
        deposittransaction();
        gotoBacktransactionMainMenu();
        break;
    }
    case entransactionMenu::enCheckBalance:
    {
        system("cls");
        checkbalance();
        gotoBacktransactionMainMenu();
        break;
    }
    case entransactionMenu::enLog:
    {
        system("cls");
        login();
        break;
    }


    }
}

bool findbyclientinfo(string accounnumber, string  pin, string filename, stClient& loggedIn) {
    fstream MyFi;
    string line;
    stClient Client;
    vector<stClient> v;
    MyFi.open(filename, ios::in);
    if (MyFi.is_open()) {
        while (getline(MyFi, line)) {
             Client= convertlinetorecord(line);
            if (Client.AccountNumber == accounnumber && Client.PinCode == pin) {
                loggedIn =Client;
                MyFi.close();
                return true;

            }

        }

    }
    return false;
}
bool existence(string username, string password) {

    if (findbyclientinfo(username, password, "MyFi.txt", loggedIn)) {
        return true;
    }
    else {
        return false;
    }
}
short readchoicetransaction() {
    short m=0;
    
    while (m < 1 || m>5) {
        cout << "choose what do you want to do?[1 to 5]";
        cin >> m;
    }
    return m;
}

void showTransactionMenu() {
  
    system("cls");
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t\t ATM Main Menu Screen\n";
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t [1] Quick withrdraw.\n";
    cout << "\t\t [2] Normal withrdraw.\n";
    cout << "\t\t [3] Deposit.\n";
    cout << "\t\t [4] Check Balances.\n";
    cout << "\t\t [5] Logout.\n";

    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    performanceTransactionMenu((entransactionMenu)readchoicetransaction());
}
void log() {
    cout << "\n--------------------------------------------------";
    cout << "\n--------------------------------------------------\n";
    cout << left << setw(12) << "\nLogin\n";
    cout << "\n--------------------------------------------------";
    cout << "\n--------------------------------------------------\n";
}
void login() {
    bool  loginpass = true;
    while (true) {
        system("cls");
        log();
        if (!loginpass) {
            cout << "Invalid AccountNumber/Pin\n";
        }
        cout << "\nplease enter accountnumber: ";
        string AccountNumber;
        getline(cin >> ws, AccountNumber);

        cout << "\nplease enter pin: ";
        string Pin;
        getline(cin, Pin);

        if (existence(AccountNumber, Pin)) {
            system("cls");
            showTransactionMenu();
            return;
        }
        loginpass = false;








    }
}

int main()
{
    login();
    system("pause>0");
}

