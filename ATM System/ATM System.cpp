// ATM System.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <limits>
using namespace std;

struct StClient
{
	string AccountNumber, Name, Phone, PinCode;
	double AccountBalance = 0;
};
struct StTransaction
{
	int TransactionID;
	string AccountNumber;
	string TransactionType;
	double Amount;
	string Date;
};

enum enOptionType { enQuickWithdraw = 1, enNormalWithdraw = 2, enDeposit = 3, enCheckBalance = 4, enTransactionHistory = 5, enLogout = 6 };

string TransactionsFileName =
"C:\\Users\\jkkkj\\source\\repos\\Bank Program\\TransactionsFile.txt";

StClient ReadClientDataToLogin()
{
	StClient Client;

	

	cout << "Enter Account Number? ";
	getline(cin >> ws, Client.AccountNumber);
	

	cout << "Enter Pin? ";
	getline(cin >> ws, Client.PinCode);

	return Client;
}
short ReadValidOptionNum(const short& OptionNumber)
{
	short Number;

	while (true)
	{
		cout << "Choose What Do You Want To Do [1 - " << OptionNumber << "]";
		cin >> Number;

		if (!cin.fail() && Number >= 1 && Number <= OptionNumber)
		{

			return Number;
		}
		else
		{

			cout << "\nIncorrect Answer, Please Choose (1 To " << OptionNumber << ") !!\n";

			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}

	}
}
short ReadValidQuickWithdrawOptionNum(const short& OptionNumber)
{
	short Number;

	while (true)
	{
		cout << "Choose the Withdrawal Transaction. [1 - " << OptionNumber + 1 << "] ";
		cin >> Number;

		if (!cin.fail() && Number >= 1 && Number <= OptionNumber + 1)
		{
			return Number;
		}
		else
		{
			cout << "\nIncorrect Answer, Please Choose (1 To " << OptionNumber + 1 << ") !!\n";

			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	}
}
short ReadValidNormalWithdrawAmount()
{
	short WithdrawAmount = 0;
	do {
		cout << "\nEnter An Amount Multiple Of 5's ?";
		cin >> WithdrawAmount;
	} while (WithdrawAmount % 5 != 0 || WithdrawAmount <= 0);

	return WithdrawAmount;
	
}
short ReadValidDepositAmount()
{
	short DepositAmount = 0;
	do {
		cout << "\nEnter A Positive Deposit Amount ?";
		cin >> DepositAmount;
	} while (DepositAmount <= 0);

	return DepositAmount;

}

short ReadMainMenueOption()
{
	return ReadValidOptionNum(6);
}

vector<string> SplitWords(string Text, string Delim)
{
	vector<string> words;
	size_t pos = 0;
	string word;

	while ((pos = Text.find(Delim)) != string::npos)
	{
		word = Text.substr(0, pos);

		if (!word.empty())
			words.push_back(word);

		Text.erase(0, pos + Delim.length());
	}

	if (!Text.empty())
		words.push_back(Text);

	return words;
}
StClient ConvertLineDataToRecord(string Text)
{
	StClient Client;
	const string Delim = "#//#";
	vector <string> Data = SplitWords(Text, Delim);

	int I = 0;
	if (Data.size() < 5)
		return Client;

	Client.AccountNumber = Data[I++];

	Client.PinCode = Data[I++];

	Client.Name = Data[I++];

	Client.Phone = Data[I++];

	try {
		Client.AccountBalance = stod(Data[I++]);
	}
	catch (...) {
		Client.AccountBalance = 0;
	}


	return Client;
}
string ConvertRecordToLine(const StClient& Client)
{
	ostringstream out;

	const string Delim = "#//#";
	out << Client.AccountNumber + Delim
		<< Client.PinCode + Delim
		<< Client.Name + Delim
		<< Client.Phone + Delim
		<< fixed << setprecision(2) << (Client.AccountBalance);


	return out.str();
}
vector <StClient> LoadClientsDataFromFile(const string& FileName)
{
	vector <StClient> ClientsData;
	fstream ClientsFile;

	ClientsFile.open(FileName, ios::in);

	if (ClientsFile.is_open())
	{
		string Line;
		StClient Client;

		while (getline(ClientsFile, Line))
		{
			Client = ConvertLineDataToRecord(Line);
			if (!Client.AccountNumber.empty())
				ClientsData.push_back(Client);

		}
		ClientsFile.close();
	}
	return ClientsData;

}

bool IsClientDataValid(const StClient& ClientToCheck, const vector <StClient>& Clients )
{
	for (const StClient& Client : Clients)
	{
		if (ClientToCheck.AccountNumber == Client.AccountNumber)
		{
			if (ClientToCheck.PinCode == Client.PinCode)
				return true;
			else
				return false;
		}
	}
	return false;
}

StClient FindClient(const vector <StClient>& Clients, string& AccountNumber)
{
	StClient ClientFound;
	for (const StClient& Client : Clients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			ClientFound = Client;
			return ClientFound;
		}

	}
	return StClient{};
}
StClient LoginClient(const vector <StClient>& Clients)
{
	StClient Client = ReadClientDataToLogin();
	while (!IsClientDataValid(Client, Clients))
	{
		cout << "Invalid Account Number/Pin Code!\n";
		Client = ReadClientDataToLogin();
	}
	Client = FindClient(Clients, Client.AccountNumber);

	return Client;
}

bool IsWithdrawValid(double& ClientBalance,double &WithdrawBalance)
{
	if (ClientBalance >= WithdrawBalance)
		return true;
	else
		return false;
}
bool ConfirmTransaction()
{
	char Answer;


	while (true)
	{
		cout << "\n\nAre You sure You Want To Perform This Transaction (Y/N) :";
		cin >> Answer;

		Answer = toupper(Answer);
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		if (Answer == 'Y' || Answer == 'y')
			return true;
		else if (Answer == 'N' || Answer == 'n')
			return false;
		else
		{
			cout << "Invalid Answer Please Answer with (Y/N)\n";

		}
	}
}
short GetQuickWithDrawAmount(const short& OptionNumber)
{
	switch (OptionNumber)
	{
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
int GetLastTransactionID(const string& FileName)
{
	fstream File;
	File.open(FileName, ios::in);

	int LastID = 10000;

	if (File.is_open())
	{
		string Line;

		while (getline(File, Line))
		{
			vector<string> Data = SplitWords(Line, "#//#");

			if (!Data.empty())
			{
				LastID = stoi(Data[0]);
			}
		}

		File.close();
	}

	return LastID;
}
string GetCurrentDate()
{
	time_t t = time(0);
	tm now;

	localtime_s(&now, &t);

	stringstream Date;

	Date << now.tm_year + 1900 << "-"
		<< setw(2) << setfill('0') << now.tm_mon + 1 << "-"
		<< setw(2) << setfill('0') << now.tm_mday;

	return Date.str();
}
void SaveTransaction( const string& AccountNumber,const string& TransactionType, double Amount)
	
{
	fstream File;
	File.open(TransactionsFileName, ios::out | ios::app);

	if (File.is_open())
	{
		int NewID = GetLastTransactionID(TransactionsFileName) + 1;

		File << NewID << "#//#"
			<< AccountNumber << "#//#"
			<< TransactionType << "#//#"
			<< Amount << "#//#"
			<< GetCurrentDate()
			<< endl;

		File.close();
	}
}


void QuickWithdraw(StClient& Client)
{

	cout << "\nYour Balance Is: " << Client.AccountBalance << endl;
	short OptionNumber = ReadValidQuickWithdrawOptionNum(8);
	if (OptionNumber == 9)
		return;
	double WithdrawAmount = GetQuickWithDrawAmount(OptionNumber);
	while (!IsWithdrawValid(Client.AccountBalance,WithdrawAmount))
	{
		cout << "The Amount Exceeds Your Balance, Make Another Choice.\n";
		cout << "Press Any Key To Continue...";
		system("pause>0");
		QuickWithdraw(Client);
	}
	if (WithdrawAmount != 0)
	{
		if (ConfirmTransaction())
		{
			Client.AccountBalance -= WithdrawAmount;
			SaveTransaction( Client.AccountNumber, "Withdraw", WithdrawAmount);
				
				
			cout << "Done Successfully. New Balance Is: ";
			cout << Client.AccountBalance;
		}

	}

}
void NormalWithdraw(StClient& Client)
{
	double WithdrawAmount = ReadValidNormalWithdrawAmount();
	while (!IsWithdrawValid(Client.AccountBalance, WithdrawAmount))
	{
		cout << "The Amount Exceeds Your Balance, Enter Valid Amount.\n";
		cout << "Press Any Key To Continue...";
		system("pause>0");
		WithdrawAmount = ReadValidNormalWithdrawAmount();
	}
	if (ConfirmTransaction() )
	{
		Client.AccountBalance -= WithdrawAmount;
		SaveTransaction(Client.AccountNumber, "Withdraw", WithdrawAmount);

		cout << "Done Successfully. New Balance Is : " << Client.AccountBalance << endl;
	}
	}
void Deposit(StClient& Client)
{
	short DepositAmount = ReadValidDepositAmount();
	if (ConfirmTransaction())
	{
		Client.AccountBalance += DepositAmount;
		SaveTransaction( Client.AccountNumber, "Deposit", DepositAmount);
			
		
		cout << "Done Successfully. New Balance Is : " << Client.AccountBalance << endl;
	}
}

void LoginScreen(const vector <StClient>& Clients, StClient& CurrentClient)
{
	system("cls");
	cout << "\n-------------------------------------\n";
	cout << "\t     Login Screen";
	cout << "\n-------------------------------------\n";

	CurrentClient = LoginClient(Clients);
}
void MainMenuScreen()
{
	system("cls");
	cout << "===========================================\n";
	cout << "          ATM Main Menu Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Quick Withdraw.\n";
	cout << "\t[2] Normal Withdraw.\n";
	cout << "\t[3] Deposit.\n";
	cout << "\t[4] Check Balance.\n";
	cout << "\t[5] Transaction History.\n";
	cout << "\t[6] Logout.\n";
	cout << "===========================================\n";

}
void QuickWithdrawScreen(StClient &Client)
{


	system("cls");

	cout << "===========================================\n";
	cout << "              Quick Withdraw\n";
	cout << "===========================================\n";

	cout << left << setw(15) << "\t[1] 20" << "[2] 50\n";
	cout << left << setw(15) << "\t[3] 100" << "[4] 200\n";
	cout << left << setw(15) << "\t[5] 400" << "[6] 600\n";
	cout << left << setw(15) << "\t[7] 800" << "[8] 1000\n";
	cout << left << setw(15) << "\t[9] Exit" << endl;

	cout << "===========================================\n";

	QuickWithdraw(Client);

}
void NormalWithdrawScreen(StClient& Client)
{
	system("cls");
	cout << "===========================================\n";
	cout << "              Normal Withdraw\n";
	cout << "===========================================\n";
	NormalWithdraw(Client);

}
void DepositScreen(StClient& Client)
{
	system("cls");
	cout << "===========================================\n";
	cout << "                 Deposit\n";
	cout << "===========================================\n";
	Deposit(Client);

}
void CheckBalanceScreen(StClient& Client)
{

	system("cls");
	cout << "===========================================\n";
	cout << "              Check Balance\n";
	cout << "===========================================\n";

	cout << "Your Balance Is : " << Client.AccountBalance << endl;
}
void TransactionHistoryScreen(StClient& Client)
{
	system("cls");

	cout << "=====================================================\n";
	cout << "           Transaction History\n";
	cout << "=====================================================\n";


	fstream File;
	File.open(TransactionsFileName, ios::in);

	if (File.is_open())
	{
		string Line;
		bool Found = false;

		cout << left
			<< setw(10) << "ID"
			<< setw(15) << "Type"
			<< setw(15) << "Amount"
			<< setw(15) << "Date"
			<< endl;

		cout << "-----------------------------------------------------\n";


		while (getline(File, Line))
		{
			vector<string> Data = SplitWords(Line, "#//#");


			if (Data.size() >= 5)
			{
				if (Data[1] == Client.AccountNumber)
				{
					Found = true;

					cout << left
						<< setw(10) << Data[0]
						<< setw(15) << Data[2]
						<< setw(15) << Data[3]
						<< setw(15) << Data[4]
						<< endl;
				}
			}
		}

		File.close();


		if (!Found)
		{
			cout << "No Transactions Found.\n";
		}
	}
	else
	{
		cout << "Transaction File Not Found.\n";
	}

	cout << "=====================================================\n";
}
void ReturnMainMenuScreen()
{
	cout << "\nPress Any Key To Go Back To Main Menu...";
	system("pause>0");


}
void SaveClientsToFile(const string& FileName, const vector<StClient>& Clients)
{
	if (Clients.empty())
	{
		cout << "Error: No Clients Data To Save!\n";
		return;
	}

	fstream File;
	File.open(FileName, ios::out);

	if (File.is_open())
	{
		for (const StClient& Client : Clients)
		{
			File << ConvertRecordToLine(Client) << endl;
		}

		File.close();
	}
}

void PerfromMainMenueOption(const vector <StClient>& Clients, StClient& CurrentClient,const short& OptionNumber)
{

	

	switch (OptionNumber)
	{
	case enOptionType::enQuickWithdraw:
	{
		QuickWithdrawScreen(CurrentClient);
		ReturnMainMenuScreen();
		break;
	}
	case enOptionType::enNormalWithdraw:
	{
		NormalWithdrawScreen(CurrentClient);
		ReturnMainMenuScreen();

		break;
	}
	case enOptionType::enDeposit:
	{

		DepositScreen(CurrentClient);
		ReturnMainMenuScreen();

		break;
	}
	case enOptionType::enCheckBalance:
	{
		CheckBalanceScreen(CurrentClient);
		ReturnMainMenuScreen();

		break;
	}
	case enOptionType::enTransactionHistory:
	{
		TransactionHistoryScreen(CurrentClient);
		ReturnMainMenuScreen();
		break;
	}
	case enOptionType::enLogout:
	{


		return;
	}
	}

}
void Start()
{
	string ClientsFileName = 
		"C:\\Users\\jkkkj\\source\\repos\\Bank Program\\ClientFile.txt";;

	StClient CurrentClient;
	vector <StClient> Clients = LoadClientsDataFromFile(ClientsFileName);
	
	LoginScreen(Clients, CurrentClient);
	while (true)
	{

         Clients = LoadClientsDataFromFile(ClientsFileName);
		 
		MainMenuScreen();

		short MainMuneOption = ReadMainMenueOption();
		if (MainMuneOption == 6)
		{
			for (StClient& Client : Clients)
			{
				if (Client.AccountNumber == CurrentClient.AccountNumber)
				{
					Client = CurrentClient;
					SaveClientsToFile(ClientsFileName, Clients);
					break;
				}
			}

			LoginScreen(Clients, CurrentClient);
			continue;
		}
		PerfromMainMenueOption(Clients,CurrentClient, MainMuneOption);

		for (StClient& Client : Clients)
		{
			if (Client.AccountNumber == CurrentClient.AccountNumber)
			{
				Client = CurrentClient;
				SaveClientsToFile(ClientsFileName, Clients);
				break;
			}
		}
	}
}
int main()
{
	
	Start();
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
