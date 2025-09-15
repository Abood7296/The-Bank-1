#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

const string ClientsFileName = "Clients.txt";

struct stMainMenue
{
    short ChooseNum1 = 0;
};

struct sClient {
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

enum enMainMenue { ClientList = 1, AddClient = 2, DeleteClient = 3, UpdateClient = 4, FindClient = 5,Transactions = 6, Exit = 7 };

enum enTransMenue { Deposit1 = 1, Withdraw = 2, TotalBalances = 3, MainMenue = 4 };

void StartProcces(enMainMenue ChooseNum);

void StartProcces1(enTransMenue ChooseNum);

string ConvertRecordToLine(sClient Client, string Seperator);

vector<sClient> LoadCleintsDataFromFile(string FileName);

vector<sClient> SaveCleintsDataToFile(string FileName, vector<sClient> vClients);

void PrintClientCard(sClient Client);

bool FindClientByAccountNumber1(string AccountNumber, sClient& Client)
{
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    for (sClient C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return false;
        }
    }

    return true;
}

bool FindClientByAccountNumber(string AccountNumber, sClient& Client)
{
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    for (sClient C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }

    return false;
}

bool FindClientByAccountNumber(string AccountNumber, vector<sClient> vClients, sClient& Client);

sClient ChangeClientRecord(string AccountNumber) {
    sClient Client;

    Client.AccountNumber = AccountNumber;

    cout << "\n\nEnter PinCode? ";
    getline(cin >> ws, Client.PinCode);

    cout << "Enter Name? ";
    getline(cin, Client.Name);

    cout << "Enter Phone? ";
    getline(cin, Client.Phone);

    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;

    return Client;
}

string ReadClientAccountNumber()
{
    string AccountNumber = "";
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;
    return AccountNumber;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>& vClients) 
{
    sClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, Client)) 
    {
        PrintClientCard(Client);

        cout << "\n\nAre you sure you want update this client? y/n ? ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y') 
        {
            for (sClient& C : vClients) 
            {
                if (C.AccountNumber == AccountNumber) 
                {
                    C = ChangeClientRecord(AccountNumber);
                    break;
                }
            }

            SaveCleintsDataToFile(ClientsFileName, vClients);
            cout << "\n\nClient Updated Successfully.";
            return true;
        }
    }
    else 
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;
    }

    return false;
}

void PrintClientCard(sClient Client)
{
    cout << "\nThe following are the client details:\n";
    cout << "\nAccount Number : " << Client.AccountNumber;
    cout << "\nPin Code       : " << Client.PinCode;
    cout << "\nName           : " << Client.Name;
    cout << "\nPhone          : " << Client.Phone;
    cout << "\nAccount Balance: " << Client.AccountBalance;
}

bool FindClientByAccountNumber(string AccountNumber, vector<sClient> vClients, sClient& Client)
{
    for (sClient C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }
    return false;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
    for (sClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);

    return stClientRecord;
}

vector<sClient> SaveCleintsDataToFile(string FileName, vector<sClient> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out); // overwrite

    if (MyFile.is_open())
    {
        string DataLine;

        for (sClient C : vClients)
        {
            if (C.MarkForDelete == false)
            {
                // we only write records that are not marked for delete
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;
            }
        }

        MyFile.close();
    }

    return vClients;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
    sClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientCard(Client);

        cout << "\n\nAre you sure you want to delete this client? y/n ? ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveCleintsDataToFile(ClientsFileName, vClients);

            // Refresh Clients
            vClients = LoadCleintsDataFromFile(ClientsFileName);

            cout << "\n\nClient Deleted Successfully.";
            return true;
        }
    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;
    }
    return false;
}

sClient ReadNewClient(string AccountNumber)
{
    sClient Client;

   
    AccountNumber = Client.AccountNumber;

    cout << "Enter PinCode? ";
    getline(cin >> ws, Client.PinCode);

    cout << "Enter Name? ";
    getline(cin, Client.Name);

    cout << "Enter Phone? ";
    getline(cin, Client.Phone);

    cout << "Enter Account Balance? ";
    cin >> Client.AccountBalance;

    return Client;
}

void AddLineToFile(string FileName, string Line)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << Line << endl;

        MyFile.close();
    }
    else
        cout << "Error: Could not open file!\n";

}

vector<string> SplitString(string S1, string Delim) {
    vector<string> vString;
    short pos = 0;
    string sWord;

    while ((pos = S1.find(Delim)) != std::string::npos) {
        sWord = S1.substr(0, pos);
        if (sWord != "") {
            vString.push_back(sWord);
        }
        S1.erase(0, pos + Delim.length());
    }

    if (S1 != "") {
        vString.push_back(S1); // ¬Œ— ﬂ·„…
    }

    return vString;
}

sClient ConvertLinetoRecord(string Line, string Seperator = "#//#") {
    sClient Client;
    vector<string> vClientData;

    vClientData = SplitString(Line, Seperator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]); // cast string to double

    return Client;
}

vector<sClient> LoadCleintsDataFromFile(string FileName)
{
    vector<sClient> vClients;
    fstream MyFile;

    MyFile.open(FileName, ios::in); // read Mode

    if (MyFile.is_open())
    {
        string Line;
        sClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLinetoRecord(Line);
            vClients.push_back(Client);
        }
        MyFile.close();
    }

    return vClients;
}

void PrintClientRecord(sClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintAllClientsData(vector<sClient> vClients) {
    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n________________________________________________________________________";
    cout << "________________________________________________\n" << endl;

    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n________________________________________________________________________";
    cout << "________________________________________________\n" << endl;

    for (sClient Client : vClients) {
        PrintClientRecord(Client);
        cout << endl;
    }

    cout << "\n______________________________________________________________________";
    cout << "__________________________________________________\n" << endl;
}

void Deposit(string AccountNumber, vector <sClient> vData1, sClient& Client2)
{
    int amount;
    cout << "\n\nPlease enter deposit amount? ";
    cin >> amount;

    for (sClient C : vData1)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.AccountBalance += amount;
            Client2 = C;
            break;
        }
    }
}

short Choices(stMainMenue ChooseNum)
{
    return ChooseNum.ChooseNum1;
}

short ChoiceTrans()
{
    short Choice;
    cout << "Choose what do you want to do? [1 to 4]? ";
    cin >> Choice;
    return Choice;
}

void ShowTransactoinsMenu()
{
    cout << "==================================================================\n";
    cout << "\t\t\tTransactions Menue Screen\n";
    cout << "==================================================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] Wihtdraw.\n";
    cout << "\t[3] Total Balances.\n";
    cout << "\t[4] Main Menu.\n";
    cout << "==================================================================\n";
    StartProcces1((enTransMenue)ChoiceTrans());
}

void ShowMainMenue()
{
    stMainMenue Choose;

    cout << "==================================================================\n";
    cout << "\t\t\t\tMain Menue Screen\n";
    cout << "==================================================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client\n";
    cout << "\t[4] Update Client.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Tarnsactions.\n";
    cout << "\t[7] Exit.\n";
    cout << "==================================================================\n";

    cout << "Choose what do you want to do? [1 to 6]? ";
    cin >> Choose.ChooseNum1;

    system("cls");
    StartProcces((enMainMenue)Choices(Choose));
}

void ShowDepositScreen()
{
    cout << "-----------------------------------\n";
    cout << "\tDeposit Screen\n";
    cout << "-----------------------------------\n";
   
    sClient Client;
    vector <sClient> vData1 = LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    bool Sure = true;

    if (FindClientByAccountNumber(AccountNumber, Client))
    {
        PrintClientCard(Client);

        if (MarkClientForDeleteByAccountNumber(AccountNumber, vData1))
        {
            Deposit(AccountNumber, vData1, Client);

            PrintClientCard(Client);

            cout << "Are you sure you want to perform this transaction? y/n? ";
            cin >> Sure;

            if (Sure)
            {
                SaveCleintsDataToFile(ClientsFileName, vData1);

                AddLineToFile(ClientsFileName, ConvertRecordToLine(Client));
            }
        }
    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not exist!";
    }

}

void ShowClientListScreen()
{
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    PrintAllClientsData(vClients);

    cout << "\n\nPress any key to go back to Main Menue..."; system("pause > 0");
    system("cls");

    ShowMainMenue();
}

void AddNewClientScreen()
{
    char ismore = 'Y';
    string AccountNumber = "";
    sClient Client1;
    do
    {
        system("cls");

        cout << "___________________________________\n";
        cout << "\tAdd New Clients Screen\n";
        cout << "___________________________________\n";
        cout << "Adding New Clients:\n\n";

        AccountNumber = ReadClientAccountNumber();

        if (FindClientByAccountNumber1(AccountNumber, Client1))
        {

            // Read client data from user 
            sClient Client = ReadNewClient(AccountNumber);

            string FilePath = "Clients.txt";
            string Line = ConvertRecordToLine(Client);

            AddLineToFile(FilePath, Line);

            cout << "\nLine added successfully, do you want to add more clients?\n";
            cin >> ismore;
        }
        else
        {
            cout << "\nThe Account Number already exist.";
            break;
        }


    } while (toupper(ismore) == 'Y');

    cout << "\n\nPress any key to go back to Main Menue..."; system("pause > 0");
    system("cls");

    ShowMainMenue();

}

void DeleteClientScreen()
{
    cout << "___________________________________\n";
    cout << "\tDelete Client Screen\n";
    cout << "___________________________________\n";

    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);

    cout << "\n\nPress any key to go back to Main Menue..."; system("pause > 0");
    system("cls");

    ShowMainMenue();
}

void UpdateClientInfoScreen()
{
    cout << "___________________________________\n";
    cout << "\tUpdate Client Screen\n";
    cout << "___________________________________\n";

    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    string AccountNumber = ReadClientAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);

    cout << "\n\nPress any key to go back to Main Menue..."; system("pause > 0");
    system("cls");

    ShowMainMenue();
}

void FindClientScreen()
{
    cout << "-----------------------------------\n";
    cout << "\tUpdate Client Screen\n";
    cout << "-----------------------------------\n";

    sClient Client;
    string AccountNumber = ReadClientAccountNumber();

    if (FindClientByAccountNumber(AccountNumber, Client))
    {
        PrintClientCard(Client);
    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
    }

    cout << "\n\nPress any key to go back to Main Menue..."; system("pause > 0");
    system("cls");

    ShowMainMenue();
}

void ExitScreen()
{
    cout << "___________________________________\n";
    cout << "\tProgram Ends :-)\n";
    cout << "___________________________________\n";

  
}

void StartProcces1(enTransMenue ChooseNum)
{
    switch (ChooseNum)
    {
    case Deposit1:
        system("cls");
        ShowDepositScreen();

        break;
    case Withdraw:
        
        break;
    case TotalBalances:
        
        break;
    case MainMenue:
        
        break;
    }
}

void StartProcces(enMainMenue ChooseNum)
{
    switch (ChooseNum)
    {
    case ClientList :
        ShowClientListScreen();
        break;
    case AddClient:
        AddNewClientScreen();
        break;
    case DeleteClient:
        DeleteClientScreen();
        break;
    case UpdateClient:
        UpdateClientInfoScreen();
        break;
    case FindClient:
        FindClientScreen();
        break;
    case Transactions:
        ShowTransactoinsMenu();
        break;
    case Exit:
        ExitScreen();
        break;
    }
}

int main()
{
    stMainMenue Choose;

    cout << "==================================================================\n";
    cout << "\t\t\t\tMain Menue Screen\n";
    cout << "==================================================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client\n";
    cout << "\t[4] Update Client.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Tarnsactions.\n";
    cout << "\t[7] Exit.\n";
    cout << "==================================================================\n";

    cout << "Choose what do you want to do? [1 to 7]? ";
    cin >> Choose.ChooseNum1;

    system("cls");
    StartProcces((enMainMenue)Choices(Choose));

    system("pause>0");

    return 0;
}