#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<iomanip>

using namespace std;

const string ClientFileName = "Client.txt";

void ShowMainList();
void ShowTransactionsMenue();

enum enTransactionsMenueOptions { eDeposit = 1, eWithdraw = 2, eTotalBalances = 3, eMainMenue = 4 };

enum enMainListOptions { eListClients = 1, eAddNewClient = 2, eDeleteClient = 3, eUpdateClient = 4, eFindClient = 5, eTransactions = 6, eExit = 7 };

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkedForDelete = false;
};

//*********************************************************************
//					Print All Client Functions
//*********************************************************************


vector <string> SplitString(string S1, string delim)
{
	vector <string> vString;

	short pos = 0;
	string sWord;

	while ((pos = S1.find(delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos);
		if (sWord != " ")
		{
			vString.push_back(sWord);
		}

		S1.erase(0, pos + delim.length());

	}

	if (S1 != "")
	{
		vString.push_back(S1);
	}

	return vString;

}


sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
	sClient Client;
	vector <string> vClientData;

	vClientData = SplitString(Line, Seperator);

	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);

	return Client;

}


vector <sClient> LoadCleintsDataFromFile(string FileName)
{
	vector <sClient> vClients;

	fstream MyFile;
	MyFile.open(FileName, ios::in);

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

void PrintClientDetailes(sClient Client)
{

	cout << "--------------------------------------\n";
	cout << "\tThe following are the Client Detailes\n";
	cout << "\nAccout Number: " << Client.AccountNumber;
	cout << "\nPin Code     : " << Client.PinCode;
	cout << "\nName         : " << Client.Name;
	cout << "\nPhone        : " << Client.Phone;
	cout << "\nAccount Balance: " << Client.AccountBalance;
	cout << "\n--------------------------------------";


}

void PrintAllClientsData()
{
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientFileName);

	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	for (sClient Client : vClients)
	{
		PrintClientRecord(Client);
		cout << endl;
	}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

}





//*********************************************************************
//					Add New Client Functions
//*********************************************************************



sClient ReadNewClient()
{
	sClient Client;
	cout << "\n--------------------------------------\n";
	cout << "\tDelete Client Screen\n";
	cout << "--------------------------------------\n\n";

	cout << "Enter Account Numver : ";
	getline(cin >> ws, Client.AccountNumber);
	cout << "Enter PinCode : ";
	getline(cin, Client.PinCode);
	cout << "Enter Name : ";
	getline(cin, Client.Name);
	cout << "Enter Phone : ";
	getline(cin, Client.Phone);
	cout << "Enter AccountBlance : ";
	cin >> Client.AccountBalance;

	return Client;

}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{

	string stClintRecode = "";

	stClintRecode += Client.AccountNumber + Seperator;
	stClintRecode += Client.PinCode + Seperator;
	stClintRecode += Client.Name + Seperator;
	stClintRecode += Client.Phone + Seperator;
	stClintRecode += to_string(Client.AccountBalance);

	return stClintRecode;

}

void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;

		MyFile.close();
	}

}

bool IsClientExistByAccountNumber(string AccountNumber)
{
	vector <sClient> vClients;
	vClients = LoadCleintsDataFromFile(ClientFileName);
	for (sClient c : vClients)
	{
		if (c.AccountNumber == AccountNumber)
		{
			return true;
		}
	}
	return false;
}

void AddNewClient()
{
	sClient Client;
	Client = ReadNewClient();
	if (IsClientExistByAccountNumber(Client.AccountNumber))
	{
		cout << "\nClient with Account Number (" << Client.AccountNumber << ") is already exist.\n";

	}
	else
	{
		ConvertRecordToLine(Client);
		AddDataLineToFile(ClientFileName, ConvertRecordToLine(Client));

	}
}


void AddClients()
{
	char AddMore = 'Y';

	do
	{
		system("cls");
		cout << "Adding New Client:\n\n";
		AddNewClient();
		cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";
		cin >> AddMore;



	} while (toupper(AddMore) == 'Y');


}

//*********************************************************************
//						Delete Client Functions
//*********************************************************************




bool FindClientByAccountNumber(string& AccountNumber, sClient& Client)
{
	vector <sClient> vClients;
	vClients = LoadCleintsDataFromFile(ClientFileName);

	for (sClient c : vClients)
	{
		if (c.AccountNumber == AccountNumber)
		{
			Client = c;
			return true;
		}
	}
	return false;
}

string ReadAccountNumber()
{
	system("cls");

	string AccountNumber = "rr";
	cout << "Please enter the AccountNumber : ";
	cin >> AccountNumber;

	return AccountNumber;
}

bool MarkClientForDeleteByAccountNumber(string& AccountNumber, vector<sClient>& vClients)
{
	for (sClient& c : vClients)
	{
		if (c.AccountNumber == AccountNumber)
		{
			c.MarkedForDelete = true;
			return true;
		}
	}
	return false;
}


vector<sClient> SaveClientsDataToFile(string FileName, vector<sClient>& vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);

	string DataLine;

	if (MyFile.is_open())
	{
		for (sClient& c : vClients)
		{
			if (!c.MarkedForDelete)
			{
				DataLine = ConvertRecordToLine(c);
				MyFile << DataLine << endl;
			}
		}

		MyFile.close();
	}

	return vClients;
}


bool DeleteClientByAccountNumber()
{
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientFileName);

	cout << "\n--------------------------------------\n";
	cout << "\tDelete Client Screen\n";
	cout << "--------------------------------------\n\n";
	string AccountNumber = ReadAccountNumber();

	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(AccountNumber, Client))
	{
		PrintClientRecord(Client);

		cout << "\n\nAre you sure you want delete this client? y/n ? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
			SaveClientsDataToFile(ClientFileName, vClients);

			vClients = LoadCleintsDataFromFile(ClientFileName);

			cout << "\n\nClient Deleted Successfully.";

			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";

		return false;
	}
}


//*********************************************************************
//						Update Client Functions
//*********************************************************************


sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;

	Client.AccountNumber = AccountNumber;

	cout << "\n\nEnter new PinCode : ";
	getline(cin >> ws, Client.PinCode);
	cout << "Enter new Name : ";
	getline(cin, Client.Name);
	cout << "Enter new Phone : ";
	getline(cin, Client.Phone);
	cout << "Enter new AccountBlance : ";
	cin >> Client.AccountBalance;

	return Client;
}

bool UpdateClientByAccountNumber()
{
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientFileName);

	cout << "\n--------------------------------------\n";
	cout << "\tUpdate Client Screen\n";
	cout << "--------------------------------------\n\n";
	string AccountNumber = ReadAccountNumber();

	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(AccountNumber, Client))
	{
		PrintClientRecord(Client);

		cout << "\n\nAre you sure you want update this client? y/n ? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			for (sClient& c : vClients)
			{
				if (c.AccountNumber == AccountNumber)
				{
					c = ChangeClientRecord(AccountNumber);
					break;
				}
			}


			SaveClientsDataToFile(ClientFileName, vClients);


			cout << "\n\nClient Updated Successfully.";


			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";

		return false;
	}
}

//*********************************************************************
//						Find Client Functions
//*********************************************************************

bool FindClientByAccountNumberAndShowRecord()
{
	vector <sClient> vClients;

	cout << "\n--------------------------------------\n";
	cout << "\tFind Client Screen\n";
	cout << "--------------------------------------\n\n";

	string AccountNumber = ReadAccountNumber();

	sClient Client;
	if (FindClientByAccountNumber(AccountNumber, Client))
	{
		PrintClientDetailes(Client);

		return true;
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";


		return false;
	}
}


//*****************************************************************************
//*****************************************************************************
//***					Transactions Menue Functions						***
//*****************************************************************************
//*****************************************************************************


//*********************************************************************
//						Deposit Client Functions
//*********************************************************************

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <sClient>& vClients)
{

	char Answer = 'n';


	cout << "\n\nAre you sure you want perfrom this transaction? y/n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{

		for (sClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveClientsDataToFile(ClientFileName, vClients);
				cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;

				return true;
			}

		}


		return false;
	}
}

void Deposit(string AccountNumber, vector <sClient>& vClients)
{
	sClient Client;

	while (!FindClientByAccountNumber(AccountNumber, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
		AccountNumber = ReadAccountNumber();
	}


	PrintClientDetailes(Client);

	double Amount = 0;
	cout << "\nPlease enter deposit amount? ";
	cin >> Amount;

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount, vClients);

}


void ShowDeposit()
{

	cout << "\n-----------------------------------\n";
	cout << "\tDeposit Screen";
	cout << "\n-----------------------------------\n";
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientFileName);
	string AccountNumber = ReadAccountNumber();

	Deposit(AccountNumber, vClients);

}

//*********************************************************************
//						Withraw Client Functions
//*********************************************************************

bool Withdraw(string AccountNumber, vector <sClient>& vClients)
{
	sClient Client;

	while (!FindClientByAccountNumber(AccountNumber, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
		AccountNumber = ReadAccountNumber();
	}

	PrintClientDetailes(Client);

	double Amount = 0;
	cout << "\nPlease enter withdraw amount? ";
	cin >> Amount;

	//Validate that the amount does not exceeds the balance
	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance << endl;
		cout << "Please enter another amount? ";
		cin >> Amount;
	}

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClients);
	
	return true; 
}


void ShowWithdaw()
{
	cout << "\n-----------------------------------\n";
	cout << "\tWithdraw Screen";
	cout << "\n-----------------------------------\n";
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientFileName);
	string AccountNumber = ReadAccountNumber();

	Withdraw(AccountNumber, vClients);
}

//*********************************************************************
//					Total Balances Client Functions
//*********************************************************************

void PrintClientRecordBalanceLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void ShowTotalBalances()
{

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientFileName);

	cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	double TotalBalances = 0;

	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Clients Available In the System!";
	else

		for (sClient Client : vClients)
		{

			PrintClientRecordBalanceLine(Client);
			TotalBalances += Client.AccountBalance;

			cout << endl;
		}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "\t\t\t\t\t   Total Balances = " << TotalBalances;

}


//*****************************************************************************

void GoBackToMainMenue()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainList();

}

void GoBackToTransactionsMenue()
{
	cout << "\n\nPress any key to go back to Transactions Menue...";
	system("pause>0");
	ShowTransactionsMenue();
}

short ReadMainListOption()
{
	cout << "Choose what do you want to do? [1 to 7]? ";
	short Choice = 0;
	cin >> Choice;

	return Choice;
}

short ReadTransactionsMenueOption()
{
	cout << "Choose what do you want to do? [1 to 4]? ";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}

void PerfromTranactionsMenueOption(enTransactionsMenueOptions TransactionsMenueOptions)
{
	switch (TransactionsMenueOptions)
	{
	case enTransactionsMenueOptions::eDeposit:
	{
		system("cls");
		ShowDeposit();
		GoBackToTransactionsMenue();
		break;
	}
	case enTransactionsMenueOptions::eWithdraw:
	{
		system("cls");
		ShowWithdaw();
		GoBackToTransactionsMenue();
		break;
	}
	case enTransactionsMenueOptions::eTotalBalances:
	{
		system("cls");
		ShowTotalBalances();
		GoBackToTransactionsMenue();
		break;
	}
	case enTransactionsMenueOptions::eMainMenue:
	{
		system("cls");
		ShowMainList();
		break;
	}
	default:
	{
		cout << "\nInvalid Choice, Please choose between (1 to 4).\n";
		break;
	}
	}
}

void ShowTransactionsMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tTransactions Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "===========================================\n";
	PerfromTranactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());
}


void ShowMainList()
{
	system("cls");

	string row = "====================================================\n";
	cout << row << "\t\t  Main Menu Screen\n" << row;
	cout << "\t[1] Show Client List. " << endl;
	cout << "\t[2] Add New Client." << endl;
	cout << "\t[3] Delete Client." << endl;
	cout << "\t[4] Update Client Info." << endl;
	cout << "\t[5] Find Client." << endl;
	cout << "\t[6] Transactions Menue." << endl;
	cout << "\t[7] Exit." << endl;
	cout << row;



}

void StartProgram()
{

	enMainListOptions MainListOptions = enMainListOptions::eExit;


	do
	{
		ShowMainList();
		MainListOptions = (enMainListOptions)ReadMainListOption();

		switch (MainListOptions)
		{
		case enMainListOptions::eListClients:
		{
			system("cls");
			PrintAllClientsData();
			GoBackToMainMenue();
			break;

		}
		case enMainListOptions::eAddNewClient:
		{
			system("cls");
			AddClients();
			GoBackToMainMenue();
			break;
		}
		case enMainListOptions::eDeleteClient:
		{
			system("cls");
			DeleteClientByAccountNumber();
			GoBackToMainMenue();
			break;

		}
		case enMainListOptions::eUpdateClient:
		{
			system("cls");
			UpdateClientByAccountNumber();
			GoBackToMainMenue();
			break;
		}
		case enMainListOptions::eFindClient:
		{
			system("cls");
			FindClientByAccountNumberAndShowRecord();
			GoBackToMainMenue();
			break;
		}
		case enMainListOptions::eTransactions:
		{
			system("cls");
			ShowTransactionsMenue();
			GoBackToMainMenue();
			break;
		}
		case enMainListOptions::eExit:
		{
			system("cls");
			cout << "\nExiting...\n";
			break;
		}
		default:
		{
			cout << "\nInvalid Choice, Please choose between (1 to 6).\n";
			break;
		}
		}


	} while (MainListOptions != enMainListOptions::eExit);


}

int main()
{

	StartProgram();

	system("pause>0");
	return 0;
}