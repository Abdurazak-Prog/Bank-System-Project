#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<iomanip>
using namespace std;

const string CleintsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";

short PermissionToShowClientList = 1;
short PermissionToAddNewClient = 2;
short PermissionToDeleteClient = 4;
short PermissionToUpdateClient = 8;
short PermissionToFindClient = 16;
short PermissionToTransactions = 32;
short PermissionToManageUser = 64;

short UserPermission = 0;

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool IsMarkForDelete = false;
};

void ShowMainMenue();
void ShowTransactionMenue();
void ShowLoginscreen();
void ShowMangeUsersMenueScreen();

vector<string> SplitString(string Str, string Delim)
{
	vector<string>vString;
	short Pos = 0;
	string sWord = "";

	while ((Pos = Str.find(Delim)) != std::string::npos)
	{
		sWord = Str.substr(0, Pos);
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		Str.erase(0, Pos + Delim.length());
	}
	if (Str != "")
	{
		vString.push_back(Str);
	}
	return vString;
}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
	string DataLine = "";

	DataLine += Client.AccountNumber + Seperator;
	DataLine += Client.PinCode + Seperator;
	DataLine += Client.Name + Seperator;
	DataLine += Client.Phone + Seperator;
	DataLine += to_string(Client.AccountBalance);

	return DataLine;
}

sClient ConvertLineToRecord(string DataLine, string Seperator = "#//#")
{
	vector<string>vClientRecord = SplitString(DataLine, Seperator);

	sClient Client;
	Client.AccountNumber = vClientRecord[0];
	Client.PinCode = vClientRecord[1];
	Client.Name = vClientRecord[2];
	Client.Phone = vClientRecord[3];
	Client.AccountBalance = stod(vClientRecord[4]);

	return Client;
}

vector<sClient>LoadClientToVector(string FileName)
{
	vector<sClient>vClients;
	fstream File;
	File.open(FileName, ios::in);

	if (File.is_open())
	{
		string Line;
		sClient Client;
		while (getline(File, Line))
		{
			if (Line != "")
			{
				Client = ConvertLineToRecord(Line);
				vClients.push_back(Client);
			}
		}
		File.close();
	}
	return vClients;
}

enum enMainMenueOptions
{
	eShowClientList = 1, eAddNewClient = 2,
	eDeleteClient = 3, eUpdateClient = 4,
	eFindClient = 5, eShowTransactionsMenue = 6, eShowMangeUsersScreen = 7, eLogout = 8
};

enum enTransactionsMenueOptions { eDeposit = 1, eWithdraw = 2, eShowToTalBalances = 3, eShowMainMenueScreen = 4 };

bool MarkToDeleteByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.IsMarkForDelete = true;
			return true;
		}
	}
	return false;
}

bool FindClientByAccountNumber(string AccountNumber, vector<sClient>vClients, sClient& Client)
{
	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

void SaveCleintToFile(string FileName, vector<sClient>vClients)
{
	fstream File;
	File.open(FileName, ios::out);

	if (File.is_open())
	{
		for (sClient& Client : vClients)
		{
			if (Client.IsMarkForDelete == false)
				File << ConvertRecordToLine(Client) << endl;
		}
		File.close();
	}
}

void PrintClientCard(sClient Client)
{
	cout << "\nThe following are the client details:\n";
	cout << "_____________________________________";
	cout << "\nAccount Number: " << Client.AccountNumber;
	cout << "\nPin Code      : " << Client.PinCode;
	cout << "\nName          : " << Client.Name;
	cout << "\nPhone         : " << Client.Phone;
	cout << "\nAccount Balance: " << Client.AccountBalance << endl;
	cout << "_____________________________________\n";
}

string ReadAccountNumber()
{
	string AccountNumber;
	cout << "\nPlease enter Account Number? ";
	cin >> AccountNumber;
	return AccountNumber;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want delete this client? y/n? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			MarkToDeleteByAccountNumber(AccountNumber, vClients);
			SaveCleintToFile(CleintsFileName, vClients);
			cout << "\nClient Deleted Successfully.";

			vClients = LoadClientToVector(CleintsFileName);

			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is NOT Found!\n";
		return false;
	}
}

void ShowDeleteScreen()
{
	cout << "-------------------------------------------------\n";
	cout << "\t\tDelete Client Screen\n";
	cout << "-------------------------------------------------\n";
	vector<sClient>vClients = LoadClientToVector(CleintsFileName);
	string AccountNumber = ReadAccountNumber();

	DeleteClientByAccountNumber(AccountNumber, vClients);
}

sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;
	Client.AccountNumber = AccountNumber;

	cout << "\nEnter PinCode? ";
	getline(cin >> ws, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;

	return Client;

}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);
		cout << "\n\nAre you sure you want delete this client? y/n? ";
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
			SaveCleintToFile(CleintsFileName, vClients);
			cout << "\nClient Updeted Successfully.";

			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is NOT Found!\n";
		return false;
	}
}

void ShowUpdateClientScreen()
{
	cout << "-------------------------------------------------\n";
	cout << "\t\tUpdate Client Screen\n";
	cout << "-------------------------------------------------\n";

	vector<sClient>vClients = LoadClientToVector(CleintsFileName);
	string AccountNumber = ReadAccountNumber();
	UpdateClientByAccountNumber(AccountNumber, vClients);
}

bool IsAccountNumberAlreadyExist(string AccountNumber)
{
	fstream File;
	File.open(CleintsFileName, ios::in);

	if (File.is_open())
	{
		string Line;
		sClient Client;
		while (getline(File, Line))
		{
			Client = ConvertLineToRecord(Line);
			if (AccountNumber == Client.AccountNumber)
			{
				File.close();
				return true;
			}
		}
		File.close();
	}
	return false;
}

sClient ReadClientRecord()
{
	sClient Client;
	cout << "\nEnter Account Number? ";
	getline(cin >> ws, Client.AccountNumber);

	while (IsAccountNumberAlreadyExist(Client.AccountNumber))
	{
		cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number? ";
		getline(cin, Client.AccountNumber);
	}
	cout << "Enter PinCode? ";
	getline(cin, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;

	return Client;

}

void AddDataLineToFile(string DataLine, string FileName)
{
	fstream File;
	File.open(FileName, ios::out | ios::app);

	if (File.is_open())
	{
		File << DataLine << endl;

		File.close();
	}
}

void AddNewClient()
{
	sClient Client = ReadClientRecord();
	AddDataLineToFile(ConvertRecordToLine(Client), CleintsFileName);
}

void AddNewClients()
{
	cout << "-------------------------------------------------\n";
	cout << "\t\tAdd New Client Screen\n";
	cout << "-------------------------------------------------\n";
	cout << "Adding New Client:\n";

	char Answer = 'n';

	do
	{
		AddNewClient();

		cout << "\nClient Added Successfully, do you want to add more clients? ";
		cin >> Answer;
	} while (Answer == 'y' || Answer == 'Y');
}

void PrintClientRecordLine(sClient Client)
{
	cout << "| " << left << setw(18) << Client.AccountNumber;
	cout << "| " << left << setw(13) << Client.PinCode;
	cout << "| " << left << setw(43) << Client.Name;
	cout << "| " << left << setw(15) << Client.Phone;
	cout << "| " << left << setw(15) << Client.AccountBalance;
}

void ShowClientList()
{
	vector<sClient>vClients = LoadClientToVector(CleintsFileName);

	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).\n";
	cout << "_____________________________________________________";
	cout << "_____________________________________________________________\n\n";

	cout << "| " << left << setw(18) << "Account Number";
	cout << "| " << left << setw(13) << "Pin Code";
	cout << "| " << left << setw(43) << "Client Name";
	cout << "| " << left << setw(15) << "Phone";
	cout << "| " << left << setw(15) << "Balance";
	cout << "\n_____________________________________________________";
	cout << "_____________________________________________________________\n\n";
	if (vClients.size() == 0)
	{
		cout << "\t\t\t\tNo Client Found In The System!\n";
	}
	else
		for (sClient& Client : vClients)
		{
			PrintClientRecordLine(Client);
			cout << endl;
		}
	cout << "_____________________________________________________";
	cout << "_____________________________________________________________\n";
}

void ShowFindClientScreen()
{
	cout << "-------------------------------------------------\n";
	cout << "\t\tFind Client Screen\n";
	cout << "-------------------------------------------------\n";

	sClient Client;
	vector<sClient>vClients = LoadClientToVector(CleintsFileName);
	string AccountNumber = ReadAccountNumber();
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is NOT Found!\n";
	}
}

bool DepositBalanceByAccountNumber(string AccountNumber, double Amount, vector<sClient>& vClients)
{
	char Answer = 'n';
	cout << "\nAre you sure you want perform this transaction? ";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y')
	{
		for (sClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveCleintToFile(CleintsFileName, vClients);
				cout << "\nDone Successfully. New Balance is: " << C.AccountBalance << endl;
				return true;
			}
		}
	}
	return false;
}

void ShoowDepositScreen()
{
	cout << "-------------------------------------------------\n";
	cout << "\t\tDeposit Screen\n";
	cout << "-------------------------------------------------\n";

	sClient Client;
	vector<sClient>vClients = LoadClientToVector(CleintsFileName);
	string AccountNumber = ReadAccountNumber();
	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.";
		AccountNumber = ReadAccountNumber();
	}
	PrintClientCard(Client);

	double Amount = 0;
	cout << "Please enter deposit amount? ";
	cin >> Amount;
	DepositBalanceByAccountNumber(AccountNumber, Amount, vClients);
}

void ShoowWithdrawScreen()
{
	cout << "-------------------------------------------------\n";
	cout << "\t\tWithdraw Screen\n";
	cout << "-------------------------------------------------\n";

	sClient Client;
	vector<sClient>vClients = LoadClientToVector(CleintsFileName);
	string AccountNumber = ReadAccountNumber();
	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.";
		AccountNumber = ReadAccountNumber();
	}
	PrintClientCard(Client);

	double Amount = 0;
	cout << "Please enter withdraw amount? ";
	cin >> Amount;
	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds the balance, you can withdarw up to: " << Client.AccountBalance << endl;
		cout << "Please enter another amount? ";
		cin >> Amount;
	}
	DepositBalanceByAccountNumber(AccountNumber, Amount * -1, vClients);
}

void PrintClientBalanceLine(sClient Client)
{
	cout << "| " << left << setw(18) << Client.AccountNumber;
	cout << "| " << left << setw(43) << Client.Name;
	cout << "| " << left << setw(15) << Client.AccountBalance;
}

void ShowClientListOfBalance()
{
	vector<sClient>vClients = LoadClientToVector(CleintsFileName);

	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).\n";
	cout << "______________________________________";
	cout << "____________________________________________\n\n";

	cout << "| " << left << setw(18) << "Account Number";
	cout << "| " << left << setw(43) << "Client Name";
	cout << "| " << left << setw(15) << "Balance";
	cout << "\n______________________________________";
	cout << "____________________________________________\n\n";
	double TotalBalance = 0;
	if (vClients.size() == 0)
	{
		cout << "\t\t\t\tNo Client Found In The System!\n";
	}
	else
		for (sClient& Client : vClients)
		{
			PrintClientBalanceLine(Client);
			cout << endl;
			TotalBalance += Client.AccountBalance;
		}
	cout << "______________________________________";
	cout << "____________________________________________\n";
	cout << "\t\t\t\tTotal Balance = " << TotalBalance << endl;
}

short ReadTransactionsMenueOptions()
{
	short Choice = 0;
	cout << "Choose what do you want to do? [1 to 4]? ";
	cin >> Choice;
	return Choice;
}

void GoBackToTransactionsMenue()
{
	cout << "\n\nPres any key to go back to Transactions menue...";
	system("pause>0");
	ShowTransactionMenue();
}

void PerformTransactionsMenue(enTransactionsMenueOptions TransactionsMenue)
{
	switch (TransactionsMenue)
	{
	case enTransactionsMenueOptions::eDeposit:
		system("cls");
		ShoowDepositScreen();
		GoBackToTransactionsMenue();
		break;
	case enTransactionsMenueOptions::eWithdraw:
		system("cls");
		ShoowWithdrawScreen();
		GoBackToTransactionsMenue();
		break;
	case enTransactionsMenueOptions::eShowToTalBalances:
		system("cls");
		ShowClientListOfBalance();
		GoBackToTransactionsMenue();
		break;
	case enTransactionsMenueOptions::eShowMainMenueScreen:
		ShowMainMenue();
	}
}

void ShowTransactionMenue()
{
	system("cls");
	cout << "==============================================\n";
	cout << "\t\tTransactions Menue Screen\n";
	cout << "==============================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdarw.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "==============================================\n";
	PerformTransactionsMenue((enTransactionsMenueOptions)ReadTransactionsMenueOptions());
}

short ReadMainMenueOptions()
{
	short Choice = 0;
	cout << "Choose what do you want to do? [1 to 8]? ";
	cin >> Choice;
	return Choice;
}

void GoBackToMainMenue()
{
	cout << "\n\nPres any key to go back to main menue...";
	system("pause>0");
	ShowMainMenue();
}

struct sUser
{
	string Name;
	string Password;
	short Permission = 0;
	bool IsMarkForDelete = false;
};

string ConvertRecordToLine(sUser User, string Seperator = "#//#")
{
	string DataLine = "";

	DataLine += User.Name + Seperator;
	DataLine += User.Password + Seperator;
	DataLine += to_string(User.Permission);

	return DataLine;
}

sUser ConvertLineTo_Record(string DataLine, string Seperator = "#//#")
{
	vector<string>vUserRecord = SplitString(DataLine, Seperator);

	sUser User;
	User.Name = vUserRecord[0];
	User.Password = vUserRecord[1];
	User.Permission = stoi(vUserRecord[2]);
	return User;
}

vector<sUser>LoadUserToVector(string FileName)
{
	vector<sUser>vUsers;
	fstream File;
	File.open(FileName, ios::in);

	if (File.is_open())
	{
		string Line;
		sUser User;
		while (getline(File, Line))
		{
			if (Line != "")
			{
				User = ConvertLineTo_Record(Line);
				vUsers.push_back(User);
			}
		}
		File.close();
	}
	return vUsers;
}

void PrintUserRecordLine(sUser User)
{
	cout << "| " << left << setw(18) << User.Name;
	cout << "| " << left << setw(13) << User.Password;
	cout << "| " << left << setw(15) << User.Permission;
}

enum enManageUsersMenueOptions { eShowListOfUsers = 1, eAddNweUser = 2, eDeleteUser = 3, eUpdateUser = 4, eFindUser = 5, eShowMainMenue = 6 };

void ShowUsersList()
{
	vector<sUser>vUsers = LoadUserToVector(UsersFileName);

	cout << "\n\t\t\t\t\tUsers List (" << vUsers.size() << ") User(s).\n";
	cout << "_____________________________________________________";
	cout << "_____________________________________________________________\n\n";

	cout << "| " << left << setw(18) << "User Name";
	cout << "| " << left << setw(13) << "Password";
	cout << "| " << left << setw(15) << "Permission";
	cout << "\n_____________________________________________________";
	cout << "_____________________________________________________________\n\n";
	if (vUsers.size() == 0)
	{
		cout << "\t\t\t\tNo User Found In The System!\n";
	}
	else
		for (sUser& User : vUsers)
		{
			PrintUserRecordLine(User);
			cout << endl;
		}
	cout << "_____________________________________________________";
	cout << "_____________________________________________________________\n";
}

bool IsUserAlreadyExist(string UserName)
{
	fstream File;
	File.open(UsersFileName, ios::in);

	if (File.is_open())
	{
		string Line;
		sUser User;
		while (getline(File, Line))
		{
			User = ConvertLineTo_Record(Line);
			if (UserName == User.Name)
			{
				File.close();
				return true;
			}
		}
		File.close();
	}
	return false;
}

sUser ReadUserInfoToAddUser()
{
	sUser User;
	cout << "\nEnter User name: ";
	getline(cin >> ws, User.Name);

	while (IsUserAlreadyExist(User.Name))
	{
		cout << "\nUser with name [" << User.Name << "] already exists, Enter another username? ";
		getline(cin, User.Name);
	}

	cout << "Enter User Password: ";
	getline(cin, User.Password);

	return User;
}

short ReadPermissions()
{
	short Permission = 0;
	char Answer = 'n';
	cout << "\nDo you want to give full access? y/n? ";
	cin >> Answer;
	if (Answer == 'y')
		return -1;
	cout << "\nDo you want to give access to: \n";

	cout << "\nShow Client List? y/n? ";
	cin >> Answer;
	if (Answer == 'y')
		Permission = Permission | PermissionToShowClientList;

	cout << "\nAdd New Client? y/n? ";
	cin >> Answer;
	if (Answer == 'y')
		Permission = Permission | PermissionToAddNewClient;

	cout << "\nDelete Client? y/n? ";
	cin >> Answer;
	if (Answer == 'y')
		Permission = Permission | PermissionToDeleteClient;

	cout << "\nUpdate Client? y/n? ";
	cin >> Answer;
	if (Answer == 'y')
		Permission = Permission | PermissionToUpdateClient;

	cout << "\nFind Client? y/n? ";
	cin >> Answer;
	if (Answer == 'y')
		Permission = Permission | PermissionToFindClient;

	cout << "\nTransactions? y/n? ";
	cin >> Answer;
	if (Answer == 'y')
		Permission = Permission | PermissionToTransactions;

	cout << "\nMange Users? y/n? ";
	cin >> Answer;
	if (Answer == 'y')
		Permission = Permission | PermissionToManageUser;

	return Permission;
}

sUser ReadUserInfo()
{
	sUser User;
	cout << "Enter User name: ";
	getline(cin >> ws, User.Name);
	cout << "Enter User Password: ";
	getline(cin, User.Password);

	return User;
}

void AddNewUser()
{
	sUser User = ReadUserInfoToAddUser();
	User.Permission = ReadPermissions();

	AddDataLineToFile(ConvertRecordToLine(User), UsersFileName);
}

void ShowAddNewUsersScreen()
{
	cout << "-------------------------------------------------\n";
	cout << "\t\tAdd New User Screen\n";
	cout << "-------------------------------------------------\n";
	cout << "Adding New User:\n";

	char Answer = 'n';

	do
	{
		AddNewUser();

		cout << "\nUser Added Successfully, do you want to add more User? ";
		cin >> Answer;
	} while (Answer == 'y' || Answer == 'Y');
}

string ReadUsername()
{
	string Username;
	cout << "\nPlease enter Username? ";
	getline(cin >> ws, Username);
	return Username;
}

void PrintUserCard(sUser User)
{
	cout << "\nThe following are the User details:\n";
	cout << "_____________________________________";
	cout << "\nUsername    : " << User.Name;
	cout << "\nPassword    : " << User.Password;
	cout << "\nPermissions : " << User.Permission << endl;
	cout << "_____________________________________\n";
}

bool MarkToDeleteByUsername(string Username, vector<sUser>& vUsers)
{
	for (sUser& U : vUsers)
	{
		if (U.Name == Username)
		{
			U.IsMarkForDelete = true;
			return true;
		}
	}
	return false;
}

void SaveUserToFile(string FileName, vector<sUser>vUsers)
{
	fstream File;
	File.open(FileName, ios::out);

	if (File.is_open())
	{
		for (sUser& User : vUsers)
		{
			if (User.IsMarkForDelete == false)
				File << ConvertRecordToLine(User) << endl;
		}
		File.close();
	}
}

bool FindUserByName(string Username, vector<sUser>vUsers, sUser& User)
{
	for (sUser& U : vUsers)
	{
		if (U.Name == Username)
		{
			User = U;
			return true;
		}
	}
	return false;
}

bool DeleteUsersByName(string Username, vector<sUser>& vUsers)
{
	sUser User;
	char Answer = 'n';
	if (FindUserByName(Username, vUsers, User))
	{
		PrintUserCard(User);
		cout << "\n\nAre you sure you want delete this User? y/n? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			MarkToDeleteByUsername(Username, vUsers);
			SaveUserToFile(CleintsFileName, vUsers);
			cout << "\nUser Deleted Successfully.";

			vUsers = LoadUserToVector(UsersFileName);

			return true;
		}
	}
	else
	{
		cout << "\nUser with Username (" << Username << ") is NOT Found!\n";
		return false;
	}
}

void ShowDeleteUsersScreen()
{
	cout << "-------------------------------------------------\n";
	cout << "\t\tDelete Users Screen\n";
	cout << "-------------------------------------------------\n";
	vector<sUser>vUsers = LoadUserToVector(UsersFileName);
	string Username = ReadUsername();
	if (Username != "Admin")
		DeleteUsersByName(Username, vUsers);
	else
		cout << "\nYou Cannot Delete This User.\n";
}

sUser ChangeUserRecord(string Username)
{
	sUser User;
	User.Name = Username;

	cout << "\nEnter Password? ";
	getline(cin >> ws, User.Password);

	User.Permission = ReadPermissions();

	return User;

}

bool UpdateClientByAccountNumber(string Username, vector<sUser>& vUsers)
{
	sUser User;
	char Answer = 'n';
	if (FindUserByName(Username, vUsers, User))
	{
		PrintUserCard(User);
		cout << "\n\nAre you sure you want Update this User? y/n? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			for (sUser& U : vUsers)
			{
				if (U.Name == Username)
				{
					U = ChangeUserRecord(Username);
					break;
				}
			}
			SaveUserToFile(UsersFileName, vUsers);
			cout << "\n\nUser Updeted Successfully.";

			return true;
		}
	}
	else
	{
		cout << "\nUser with Username (" << Username << ") is NOT Found!\n";
		return false;
	}
}

void ShowUpdateUsersScreen()
{
	cout << "-------------------------------------------------\n";
	cout << "\t\tUpdate Users Screen\n";
	cout << "-------------------------------------------------\n";

	vector<sUser>vUsers = LoadUserToVector(UsersFileName);
	string Username = ReadUsername();
	UpdateClientByAccountNumber(Username, vUsers);
}

void ShowFindUsersScreen()
{
	cout << "-------------------------------------------------\n";
	cout << "\t\tFind Users Screen\n";
	cout << "-------------------------------------------------\n";

	sUser User;
	vector<sUser>vUsers = LoadUserToVector(UsersFileName);
	string Username = ReadUsername();
	if (FindUserByName(Username, vUsers, User))
	{
		PrintUserCard(User);
	}
	else
	{
		cout << "\nUser with Username (" << Username << ") is NOT Found!\n";
	}
}

void GoBackToMangeUserMenue()
{
	cout << "\n\nPres any key to go back to Manage User menue...";
	system("pause>0");
	ShowMangeUsersMenueScreen();
}

short ReadMangeUsersMenueOptions()
{
	short Choice = 0;
	cout << "Choose what do you want to do? [1 to 6]? ";
	cin >> Choice;
	return Choice;
}

void PerformMangeUsersMenueOptions(enManageUsersMenueOptions ManageUsersMenueOptions)
{
	switch (ManageUsersMenueOptions)
	{
	case enManageUsersMenueOptions::eShowListOfUsers:
		system("cls");
		ShowUsersList();
		GoBackToMangeUserMenue();
		break;
	case enManageUsersMenueOptions::eAddNweUser:
		system("cls");
		ShowAddNewUsersScreen();
		GoBackToMangeUserMenue();
		break;
	case enManageUsersMenueOptions::eDeleteUser:
		system("cls");
		ShowDeleteUsersScreen();
		GoBackToMangeUserMenue();
		break;
	case enManageUsersMenueOptions::eUpdateUser:
		system("cls");
		ShowUpdateUsersScreen();
		GoBackToMangeUserMenue();
		break;
	case enManageUsersMenueOptions::eFindUser:
		system("cls");
		ShowFindUsersScreen();
		GoBackToMangeUserMenue();
		break;
	case enManageUsersMenueOptions::eShowMainMenue:
		ShowMainMenue();
		break;
	}
}

void ShowMangeUsersMenueScreen()
{
	system("cls");
	cout << "==============================================\n";
	cout << "\t\tManage Users Menue Screen\n";
	cout << "==============================================\n";
	cout << "\t[1] List Users.\n";
	cout << "\t[2] Add New User.\n";
	cout << "\t[3] Delete User.\n";
	cout << "\t[4] Update User.\n";
	cout << "\t[5] Find User.\n";
	cout << "\t[6] Main Menue.\n";
	cout << "==============================================\n";

	PerformMangeUsersMenueOptions((enManageUsersMenueOptions)ReadMangeUsersMenueOptions());
}

void AccessDenied()
{
	cout << "-------------------------------------------------\n";
	cout << "Access Denied,\n";
	cout << "You dont Have Permission To Do this,\n";
	cout << "Please Contact Your Admin\n";
	cout << "-------------------------------------------------\n";
}

void PerformMainMenueOptions(enMainMenueOptions MainMenuOptions)
{

	switch (MainMenuOptions)
	{
	case enMainMenueOptions::eShowClientList:
		system("cls");

		if (UserPermission == -1 || ((UserPermission & PermissionToShowClientList) == PermissionToShowClientList))
			ShowClientList();
		else
			AccessDenied();

		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eAddNewClient:
		system("cls");
		if (UserPermission == -1 || ((UserPermission & PermissionToAddNewClient) == PermissionToAddNewClient))
			AddNewClients();
		else
			AccessDenied();

		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eDeleteClient:
		system("cls");
		if (UserPermission == -1 || ((UserPermission & PermissionToDeleteClient) == PermissionToDeleteClient))
			ShowDeleteScreen();
		else
			AccessDenied();

		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eUpdateClient:
		system("cls");
		if (UserPermission == -1 || ((UserPermission & PermissionToUpdateClient)== PermissionToUpdateClient))
			ShowUpdateClientScreen();
		else
			AccessDenied();

		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eFindClient:
		system("cls");
		if (UserPermission == -1 || ((UserPermission & PermissionToFindClient)== PermissionToFindClient))
			ShowFindClientScreen();
		else
			AccessDenied();

		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eShowTransactionsMenue:
		system("cls");
		if (UserPermission == -1 || ((UserPermission & PermissionToTransactions)== PermissionToTransactions))
			ShowTransactionMenue();
		else
			AccessDenied();

		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eShowMangeUsersScreen:
		system("cls");
		if (UserPermission == -1 || ((UserPermission & PermissionToManageUser)== PermissionToManageUser))
			ShowMangeUsersMenueScreen();
		else
			AccessDenied();

		GoBackToMainMenue();
		break;
	case enMainMenueOptions::eLogout:
		system("cls");
		ShowLoginscreen();
		break;
	}
}

void ShowMainMenue()
{
	system("cls");
	cout << "==============================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "==============================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transactions.\n";
	cout << "\t[7] Manage Users.\n";
	cout << "\t[8] Logout.\n";
	cout << "==============================================\n";
	PerformMainMenueOptions((enMainMenueOptions)ReadMainMenueOptions());
}

bool IsValdUserName(sUser User, vector<sUser>vUsers,short &PermissionValue)
{
	for (sUser &U : vUsers)
	{
		if (U.Name == User.Name && U.Password == User.Password)
		{
			PermissionValue = U.Permission;
			return true;
		}
	}
	return false;
}

void ShowLoginscreen()
{
	cout << "-------------------------------------------------\n";
	cout << "\t\tLogin Screen\n";
	cout << "-------------------------------------------------\n";

	vector<sUser>vUsers = LoadUserToVector(UsersFileName);
	sUser User = ReadUserInfo();

	while (!IsValdUserName(User, vUsers, UserPermission))
	{
		system("cls");
		cout << "-------------------------------------------------\n";
		cout << "\t\tLogin Screen\n";
		cout << "-------------------------------------------------\n";
		cout << "Invalid Username/Password!\n";
		User = ReadUserInfo();
	}
	ShowMainMenue();
}

int main()
{
	ShowLoginscreen();
}