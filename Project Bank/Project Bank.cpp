#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<iomanip>
#include<bitset>

using namespace std;
const string ClientFileName = "Clientr.txt";
const string UserFileName = "User.txt";

//Decleration
void ٍٍShowMainMnue();
void ShowTransactionScreen( );
void Login();
void ShowManageUserMnueScreen();

enum EnMainMnueOption{
	EnListClients=1,EnAddnewClient=2,EnDeleteClent=3,EnUpDateClientInfo=4,EnFindClient=5,EnShowTransactionScreen=6,EnManageUsers=7,EnLogout=8};

enum EnTransactionOption {
	EDeposit = 1,EWithDraw=2,ETotalBalance=3,EMainMnue=4
};

enum EnManageOption
{EnLsitUser=1,EnAddNewUser=2,EnDeleteUser=3,EnUpdateUser=4,EnFindUser=5,EnMainMnue=6};

enum EnMainMnuePerMission 
{EAll = -1, PprintList = 1, PAddNewClient = 2, PDeleteClient =4, PUpDateClient =8, PFindClient =16, PShowTransactionScreen =32, PManageUsers =64};

struct StClients
{
	string ACountNumber;
	string PINCode;
	string Name;
	string PhoneNumber;
	double ACountBalance;
	bool MarkToDelete = false;
};

struct StUser
{
	string UserNmae;
	string Password;
	short Permiision;
	bool MarkToDelete = false;
};

StUser CurentUser;

vector<string>SplietString(string Line,string Dilemt="#//#")
{
	vector<string>VstringClinetDate;
	short Pos = 0;
	string SWord;
	while((Pos=Line.find(Dilemt))!=std::string::npos)
	{
		SWord = Line.substr(0, Pos);
		if (SWord != "")
		{
			VstringClinetDate.push_back(SWord);
			Line.erase(0, Pos + Dilemt.length());
		}
	}
	if (Line != "")
	{
		VstringClinetDate.push_back(Line);
	}
	return VstringClinetDate;
}

StClients ConvertDateLineToClient(string Line)
{
	StClients Client;
	vector<string> VSClientRecord;
	VSClientRecord = SplietString(Line);
	

		Client.ACountNumber = VSClientRecord[0];
		Client.PINCode = VSClientRecord[1];
		Client.Name = VSClientRecord[2];
		Client.PhoneNumber = VSClientRecord[3];
		Client.ACountBalance = stod(VSClientRecord[4]);
		return Client;

		
	
	
}

string  ConvertClientDateToLien(StClients Client,string Sparator="#//#")
{
	string Line;
	Line += Client.ACountNumber + Sparator;
	Line += Client.PINCode + Sparator;
	Line += Client.Name + Sparator;
	Line += Client.PhoneNumber + Sparator;
	Line +=to_string(Client.ACountBalance);
	return Line;
}

vector<StClients>LoadClientsDateFromFile(string ClientFileName)
{
	fstream MyFile;
	vector<StClients>VClients;
	MyFile.open(ClientFileName, ios::in);
	if (MyFile.is_open())
	{
		StClients C;
		string Line;

		while(getline(MyFile,Line))
		{
			 
			VClients.push_back(ConvertDateLineToClient(Line));
	    }
		MyFile.close();
	}
	return VClients;
}

void PrintClientRecordLine(StClients Client)
{
	
	cout << "|" << left << setw(22)<< Client.ACountNumber;
	cout << "|" << left << setw(20) << Client.PINCode;
	cout << "|" << left << setw(30) <<Client.Name;
	cout << "|" << left << setw(15) <<Client.PhoneNumber;
	cout << "|" << left << setw(22) <<Client.ACountBalance<<"|\n";
}

void GoBackToMainMnue()
{
	cout << "Press any key to go to main mnue\n";
	system("pause>0");
	ٍٍShowMainMnue();
}

void ShowAccessdelinedMassage()
{
	system("cls");
	cout << "Access Denied \n";
	cout << "You do not have permission to do this\n";
	cout << "Conact to your Admin\n";
	cout << "----------------------------------------\n";
}

bool CheckAccessPerMissions(EnMainMnuePerMission Option)
{
	if (CurentUser.Permiision == -1)
	{
		return true;
	}

	if ((CurentUser.Permiision & Option) == Option)
	{
		return true;
	}

	else
		false;

}

void showAllClientScreen()
{
	vector<StClients>VClients = LoadClientsDateFromFile(ClientFileName);

	if (!CheckAccessPerMissions(EnMainMnuePerMission::PprintList))
	{
		ShowAccessdelinedMassage();
		GoBackToMainMnue();
        
		return;

	}

	    cout << "\n\t\t\t\t client list(" << VClients.size() << ") Client(s)\t\t\t\t\n";
	    cout << "_____________________________________________________________________________________________________________\n";
	    cout << "_____________________________________________________________________________________________________________\n";
		cout << "|" << left << setw(22) << "ACount Number";
		cout << "|" << left << setw(20) << "PIN Code";
		cout << "|" << left << setw(30) << "Name";
		cout << "|" << left << setw(15) << "Phone Number";
		cout << "|" << left << setw(22) << "ACount Balance"<<"|\n";
		cout << "_____________________________________________________________________________________________________________\n";
		cout << "_____________________________________________________________________________________________________________\n";
		if (VClients.size() == 0)
		{
			cout << "No Client Availble in system\n";
		}
		else
		{

			for (StClients& C : VClients)
			{
				PrintClientRecordLine(C);
			}
		}
		cout << "_____________________________________________________________________________________________________________\n";
		cout << "_____________________________________________________________________________________________________________\n";

		
}

bool ClientExsitByACountNumber(string ClientFileName, string ACountNumber)
{
	fstream MyFile;
	MyFile.open(ClientFileName, ios::in);
	if (MyFile.is_open())
	{
		StClients Client;
		string Line;
		while (getline(MyFile,Line))
		{
			Client = ConvertDateLineToClient(Line);
			if (Client.ACountNumber == ACountNumber)
			{
				return true;
			}
		}
		MyFile.close();
	}
	return false;
}

StClients ReadNewClient()
{
	StClients Client;
	
	cout << "Enter ACount Number\n";
	cin.ignore(1, '\n');
	getline(cin >> ws, Client.ACountNumber);

	while (ClientExsitByACountNumber(ClientFileName,Client.ACountNumber))
	{
		cout << "Client Number whith ACountNumber(" << Client.ACountNumber << ")already exsist,Enter anothr ACountNumber\n";
		getline(cin >> ws, Client.ACountNumber);
	}
	cout << "Enter PIN Code\n";
	getline(cin, Client.PINCode);
	cout << "Enter Name\n";
	getline(cin, Client.Name);
	cout << "Enter PhoneNumber\n";
	getline(cin, Client.PhoneNumber);
	cout << "Enter ACountBalane\n";
	cin >> Client.ACountBalance;
	return Client;
}

bool FindClientByACountNumber(vector<StClients>VClients,string ACountNumber,StClients &Client)
{
	for (StClients& C : VClients)
	{
		if (ACountNumber == C.ACountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

void AddClientDateToFile(string ClientFileName,string SClient)
{
	fstream MyFile;
	MyFile.open(ClientFileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << SClient << endl;

		MyFile.close();
	}
}

StClients AddNewClient()
{
	StClients Client;
	Client=ReadNewClient();
	return Client;
}

void AddNewClients()
{
	StClients Client;
	char Answer = 'Y';
	
	do
	{
		Client = AddNewClient();
		AddClientDateToFile(ClientFileName, ConvertClientDateToLien(Client));
		cout << "Client added successfully,Do you want to add another Client Y|N\n";
		cin >> Answer;
		system("cls");
	} while (toupper(Answer) == 'Y');
}

void ShowAddClientsScreen()  
{
	if (!CheckAccessPerMissions(EnMainMnuePerMission::PAddNewClient))
	{
		ShowAccessdelinedMassage();
		GoBackToMainMnue();
		return;
	}

	cout << "____________________________________________________________\n";
	cout << "\tAdd New Clinet\t";
	cout << "\n____________________________________________________________\n";
	AddNewClients();
	
}

void SaveClientDateToFile(vector <StClients>& VClients, string ClinetFileName)
{
	fstream MyFile;
	MyFile.open(ClinetFileName, ios::out);
	if (MyFile.is_open())
	{

		for (StClients& C : VClients)
		{
			if (C.MarkToDelete != true)
			{
				MyFile << ConvertClientDateToLien(C) << endl;
			}
		}
		MyFile.close();
	}

}

bool MarkClientToDeleteItByACountNumber(vector<StClients>& VClients, string ACountNumber)
{
	for (StClients& C : VClients)
	{
		if (C.ACountNumber == ACountNumber)
		{
			C.MarkToDelete = true;
			return true;
		}

	}
	false;
}

void PrintClientCard(StClients Client)
{
	cout << "The Client Date after following is\n\n";
	cout << "ACountNumber: " << Client.ACountNumber << endl;
	cout << "PIN Code: " << Client.PINCode << endl;
	cout << "Name: " << Client.Name << endl;
	cout << "PhoneNumber: " << Client.PhoneNumber << endl;
	cout << "Acount balance: " << Client.ACountBalance << endl;
}

void DeleteClineltByACountNumberFromFile(vector<StClients>& VClients,string ACountNumber)
{
	
	StClients Client;
	if (FindClientByACountNumber(VClients, ACountNumber, Client))
	{
		char Answer = 'Y';
		PrintClientCard(Client);
		cout << "Are you sure to delete it Y|N\n";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			MarkClientToDeleteItByACountNumber(VClients, ACountNumber);
			SaveClientDateToFile(VClients, ClientFileName);
			VClients = LoadClientsDateFromFile(ClientFileName);
			cout << "Delete was successuflly\n";
		}
	}
	else
	{
		cout << "Client with acountnumber(" << ACountNumber << ") not found\n";
	}
}

string ReadACountNumber()
{
	string ACN;
	cout << "Please enter ACountNumber\n";
	cin >> ACN;
	return ACN;
}

void ShowDeleteClinetScreen()
{

	if (!CheckAccessPerMissions(EnMainMnuePerMission::PDeleteClient))
	{
		ShowAccessdelinedMassage();
		GoBackToMainMnue();

		return;

	}

	cout << "____________________________________________________________\n";
	cout << "\tDelete Clinet\t";
	cout << "\n____________________________________________________________\n";
	
	vector<StClients> VClients = LoadClientsDateFromFile(ClientFileName);
	string ACountNumber = ReadACountNumber();
	DeleteClineltByACountNumberFromFile(VClients,ACountNumber);
}

StClients ChangeClientRecord(string ACountNumber)
{
	StClients ClientUpDate;

	ClientUpDate.ACountNumber = ACountNumber;
	cout << "Enter PIN Code\n";
	getline(cin >> ws, ClientUpDate.PINCode);
	cout << "Enter Name\n";
	getline(cin, ClientUpDate.Name);
	cout << "Enter Phone Number\n";
	getline(cin, ClientUpDate.PhoneNumber);
	cout << "Enter ACountBalance\n";
	cin >> ClientUpDate.ACountBalance;
	return ClientUpDate;
}

bool UpDateClientInfoByACountNumber(vector<StClients>& VClients,string ACountNumber)
{
	StClients Client;
	if (FindClientByACountNumber(VClients, ACountNumber, Client))
	{
		char Answer = 'Y';
		PrintClientCard(Client);
		cout << "Are sure to update this client Y|N\n";
		cin >> Answer;

		if (toupper(Answer) == 'Y')
		{
			for (StClients& C : VClients)
			{
				if (C.ACountNumber == ACountNumber)
				{
					C = ChangeClientRecord(ACountNumber);
					break;
				}
			}
			SaveClientDateToFile(VClients, ClientFileName);
			cout << "UpDate Client Date was successuflly\n";
			return true;
		}

	}
	else
	{
		cout << "Client with acountnumber(" << ACountNumber << ") not found\n";
		
	}

}

void ShowClinetUpDateScreen()
{

	if (!CheckAccessPerMissions(EnMainMnuePerMission::PUpDateClient))
	{
		ShowAccessdelinedMassage();
		GoBackToMainMnue();

		return;

	}

	cout << "____________________________________________________________\n";
	cout << "\tUpDate Clinet record\t";
	cout << "\n____________________________________________________________\n";

	vector<StClients> VClients = LoadClientsDateFromFile(ClientFileName);
	string ACountNumber = ReadACountNumber();
	UpDateClientInfoByACountNumber(VClients, ACountNumber);
}

void ShowFindClientScreen()
{

	if (!CheckAccessPerMissions(EnMainMnuePerMission::PFindClient))
	{
		ShowAccessdelinedMassage();
		GoBackToMainMnue();

		return;

	}

	cout << "____________________________________________________________\n";
	cout << "\tFind Client\t";
	cout << "\n____________________________________________________________\n";
	vector<StClients>  VClients = LoadClientsDateFromFile(ClientFileName);
	string ACountNumber = ReadACountNumber();
	StClients Client;
	if (FindClientByACountNumber(VClients, ACountNumber, Client))
	{
		PrintClientCard(Client);
	}
	else
	{
		cout << "Client with acountnumber(" << ACountNumber << ") not found\n";
	}
}

void ShowEndScreen()
{
	cout << "____________________________________________________________\n";
	cout << "\t\Program End -:)\t";
	cout << "\n____________________________________________________________\n";
}

short ReadTransactionOption()
{
	short Option = 0;
	cout << "What do you want to do [1-4]\n";
	cin >> Option;
	return Option;
}

void GoBackToTransactionScreen()
{
	cout << "Press any key to go to Transaction Screen\n";
	system("pause>0");
	ShowTransactionScreen();
}

bool DepositBalanceToClientByAcountNumber(vector<StClients> &VClients,int Amount,string AcountNumber)
{
	

		char Answer = 'Y';
		
		cout << "Are You sure to perform this transaction\n";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			for (StClients& C : VClients)
			{
				if (C.ACountNumber == AcountNumber)
				{

					C.ACountBalance += Amount;
					SaveClientDateToFile(VClients, ClientFileName);
					cout << "Done successfully, New ACountBalance is: " << C.ACountBalance << endl;

					return true;
				}
			}
			
		}
		return false;
}

void ShowDepositScreen()
{
	cout << "____________________________________________________________\n";
	cout << "\t Deposit Screen -:)\t";
	cout << "\n____________________________________________________________\n";
	
	string AcountNumber = ReadACountNumber();
	vector<StClients>VClient = LoadClientsDateFromFile(ClientFileName);
	StClients Client;
	int Amount = 0;


	while (!FindClientByACountNumber(VClient, AcountNumber, Client))
	{
		cout << "Client with AcountNumber (" << AcountNumber << ") does not exists\n";
			AcountNumber = ReadACountNumber();
	}

	PrintClientCard(Client);

	cout << "Please enter deposit amount\n";
	cin >> Amount;

	DepositBalanceToClientByAcountNumber(VClient,Amount,AcountNumber);

}

void ShowWithDrawScreen()
{
	cout << "____________________________________________________________\n";
	cout << "\t Deposit Screen -:)\t";
	cout << "\n____________________________________________________________\n";
    
	string AcountNumber = ReadACountNumber();
	vector<StClients> VClients = LoadClientsDateFromFile(ClientFileName);
	StClients Client;
	int Amount = 0;

	while (!FindClientByACountNumber(VClients, AcountNumber, Client))
	{
		cout << "Client with AcountNumber(" << AcountNumber << ") not exists\n";
		AcountNumber = ReadACountNumber();

	}

	PrintClientCard(Client);


	cout << "\nPlease enter withDraw amount\n";
	cin >> Amount;
	while (Amount > Client.ACountBalance)
	{
		cout << "A mount exceeds balance,You can withDraw up to : " << Client.ACountBalance << endl;
		cout << "\nPlease enter withDraw amount\n";
		cin >> Amount;
	}



	DepositBalanceToClientByAcountNumber(VClients, Amount * -1, AcountNumber);
}

void PrintClientRecordACountBalanceLine(StClients Client)
{
	cout << "|" << left << setw(20) <<Client.ACountNumber;
	cout << "|" << left << setw(25) <<Client.Name;
	cout << "|" << left << setw(20) << Client.ACountBalance << "|\n";
}

void ShowTotalBalance()
{
	int TotalBalance = 0;
	vector<StClients>VClients = LoadClientsDateFromFile(ClientFileName);
	cout << "\t\t\t\tBalance List(" << VClients.size() << ") Client(s)\t\t\t\t\n\n";
	cout << "_____________________________________________________________________\n";
	cout << "_____________________________________________________________________\n";


	cout << "|" << left << setw(20) << "ACountNumber";
	cout << "|" << left << setw(25) << "Name";
	cout << "|" << left << setw(20) << "ACountBalance" << "|\n";
	cout << "_____________________________________________________________________\n";
	cout << "_____________________________________________________________________\n";

	if (VClients.size() == 0)
	{
		cout << "No Client Available In System :-(\n";
	}
	else
	{

	
	for (StClients& C : VClients)
	{
		PrintClientRecordACountBalanceLine(C);
		TotalBalance += C.ACountBalance;
	}
	cout << "\n_____________________________________________________________________\n\n";

	cout << "\t\t\t\t\t\t\t\t\tTotalBalance= " << TotalBalance << endl;
	}
}

void ShowTotalBalanceScreen()
{
	ShowTotalBalance();
}

void PerformTransactionOption(EnTransactionOption TransactionOption)
{
	switch (TransactionOption)
	{
	case EnTransactionOption::EDeposit:

		system("cls");

		ShowDepositScreen();
		GoBackToTransactionScreen();
		break;
	case EnTransactionOption::EWithDraw:

		system("cls");

		ShowWithDrawScreen();
		GoBackToTransactionScreen();
			break;
	case EnTransactionOption::ETotalBalance:
		system("cls");

		ShowTotalBalanceScreen();
		GoBackToTransactionScreen();
		
		break;
	case EnTransactionOption::EMainMnue:
		system("cls");

		ٍٍShowMainMnue();

		break;
	}

}

void ShowTransactionScreen()
{

	if (!CheckAccessPerMissions(EnMainMnuePerMission::PShowTransactionScreen))
	{
		ShowAccessdelinedMassage();
		GoBackToMainMnue();

		return;
	}

	system("cls");
	cout << "____________________________________________________________\n";
	cout << "____________________________________________________________\n";
	cout << "\t\Transaction Screen -:)\t\n";
	cout << "____________________________________________________________\n";
	cout << "____________________________________________________________\n";
	cout << "\t [1] Deposit.\n";
	cout << "\t [2] withDraw.\n";
	cout << "\t [3] ToralBalance.\n";
	cout << "\t [4] MainMnue.\n";
	cout << "____________________________________________________________\n";
	cout << "____________________________________________________________\n";

	PerformTransactionOption((EnTransactionOption)ReadTransactionOption());
}

StUser ReverseUserDataLineToUserRecord(string Line)
{
	StUser User;
	vector<string> VUser = SplietString(Line);

	User.UserNmae = VUser[0];
	User.Password = VUser[1];
	User.Permiision = stoi(VUser[2]);

	return User;
}

bool FindUserByUserNameAndPassword(string UserName,string Password,StUser &User)
{
	fstream MyFile;

	MyFile.open(UserFileName, ios::in);

	string Line;
	StUser SUser;
	if (MyFile.is_open())
	{
		while (getline(MyFile, Line))
		{
			SUser = ReverseUserDataLineToUserRecord(Line);

			if (SUser.Password == Password && SUser.UserNmae == UserName)
			{
				User = SUser;
				return true;
			}

		}

		MyFile.close();
	}
	return false;
}

bool FindUserByUserName(vector<StUser>VUsers, string UserName, StUser& User)
{

	for (StUser& U : VUsers)
	{
		if (U.UserNmae == UserName)
		{
			User = U;

			return true;
		}
	}
	return false;
}

StUser  ReadUserRecord()
{
	StUser User;
	cout << "Please enter UserName\n";
	cin >> User.UserNmae;
	cout << "Plese enter password\n";
	cin >> User.Password;
	return User;
}

void ShowLoginScreen()
{
	cout << "____________________________________________________________\n";
	cout << "\t Login Screen\t";
	cout << "\n____________________________________________________________\n";

}

short ReadManageOption()
{
	short Option = 0;
	cout << "Choose What do you want to do[1-6]\n";
	cin >> Option;
	return Option;
}

void GoBackToManageUserMnueScreen()
{
	cout << "Press Any Key To Go Back To Transaction Screen\n";
	system("pause>0");
	ShowManageUserMnueScreen();
}

void PrintUserLine(StUser User)
{

	cout << " | " << left << setw(15) << User.UserNmae;
	cout << " | " << left << setw(15) << User.Password;
	cout << " | " << left << setw(15) << User.Permiision ;

	cout << "\n----------------------------------------------------------------------\n";

}

vector<StUser>LoadUsersFromFile(string UserFileName)
{
	vector<StUser> VUser;
	fstream MyFile;
	string Line;

	MyFile.open(UserFileName, ios::in);
	if (MyFile.is_open())
	{
		while (getline(MyFile, Line))
		{

			VUser.push_back(ReverseUserDataLineToUserRecord(Line));

		}
		MyFile.close();
	}

	return VUser;
}

void ShowUsersLsit()
{
	vector<StUser> VUser = LoadUsersFromFile(UserFileName);

	cout << "\t\tUser lsit (" << VUser.size() << ") User(s)\n\t\t";

	cout << "\n----------------------------------------------------------------------\n";
	cout << " | " << left << setw(15) << "User Name";
	cout << " | " << left << setw(15) << "Password";
	cout << " | " << left << setw(15) << "permiision"  << endl;
	cout << "----------------------------------------------------------------------\n";

	if (VUser.size() == 0)
	{
		cout << "No,User in system\n";
	}

	else
	{

		for (StUser& C : VUser)
		{
			PrintUserLine(C);
		}

		
	}

}

void ShowAddNweUserScreen()
{
	cout << "____________________________________________________________\n";
	cout << "\t Add New User Screen\t";
	cout << "\n____________________________________________________________\n";

}

bool UserExsitByUserName(string UserName,string UserFileName)
{
	fstream MyFile;
	StUser User;

	MyFile.open(UserFileName,ios::in);

	if (MyFile.is_open())
	{
		string Line;
		while (getline(MyFile, Line))
		{
			User = ReverseUserDataLineToUserRecord(Line);

			if (User.UserNmae == UserName)
				return true;
		}

		MyFile.close();
	}

	return false;

}

string ReverseUserDataToLine(StUser User, string Sparator = "#//#")
{
	return User.UserNmae + "#//#" + User.Password + "#//#" + to_string(User.Permiision);
}

short ReadPermsiision()
{
	char AccessTo = 'Y';
	short Permsiision = 0;

	cout << "Do You want to give full Access\n";
	cin >> AccessTo;
	if (toupper(AccessTo) == 'Y')
	{
		return -1;
	}

	else
	{
		cout << "Do You want to give access to :-\n";

		cout << "Show Client List\n";
		cin >> AccessTo;
		if (toupper(AccessTo) == 'Y')
		{
			Permsiision += 1;
		}

		cout << "Add New Client\n";
		cin >> AccessTo;
		if (toupper(AccessTo) == 'Y')
		{
			Permsiision += 2;
		}

		cout << "Delete Client\n";
		cin >> AccessTo;
		if (toupper(AccessTo) == 'Y')
		{
			Permsiision += 4;
		}

		cout << "UpDate Client\n";
		cin >> AccessTo;
		if (toupper(AccessTo) == 'Y')
		{
			Permsiision+= 8;
		}

		cout << "Find Client\n";
		cin >> AccessTo;
		if (toupper(AccessTo) == 'Y')
		{
			Permsiision+= 16;
		}

		cout << "Transaction\n";
		cin >> AccessTo;
		if (toupper(AccessTo) == 'Y')
		{
		   Permsiision+=32;
		}

		cout << "Manage Users\n";
		cin >> AccessTo;
		if (toupper(AccessTo) == 'Y')
		{
			Permsiision+= 64;
		}


	}

	return Permsiision;
}

StUser ReadNewUser()
{
	StUser User;
	cout << "Please enter Username\n";
	getline(cin >> ws, User.UserNmae);

	while (UserExsitByUserName(User.UserNmae,UserFileName))
	{
		cout << "User whit[" <<User.UserNmae << "] Exsit already,Enter Another UserName";
		getline(cin>>ws,User.UserNmae);
	}

	cout << "\nPlease enter Password\n";
	getline(cin>>ws,User.Password);

	User.Permiision = ReadPermsiision();
	
	return User;
}

bool LoadUserInfo(string UserName, string Password)
{
	if(FindUserByUserNameAndPassword(UserName,Password,CurentUser))
	{
		return true;
	}
	else
	{
		return false;
	}

}

void SaveUsersDataToFile(vector<StUser> VUser, string UserFileName)
{
	fstream MyFile;
	
	MyFile.open(UserFileName, ios::out);

	if (MyFile.is_open())
	{
		for (StUser& U : VUser)
		{
			MyFile <<ReverseUserDataToLine(U)<< endl;
		}
		
	}
	MyFile.close();

}

void AddUserDataToFile(string UserFileName, string SUser)
{
	fstream MyFile;

	MyFile.open(UserFileName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		
			MyFile <<SUser<< endl;
		

	}
	MyFile.close();

}

void AddNewUser()
{
	string Line;
	StUser NewUser= ReadNewUser();

	Line=ReverseUserDataToLine(NewUser);

	AddUserDataToFile(UserFileName, Line);
}

void AddNewUsers()
{
	char AddMoreUsers = 'y';
	ShowAddNweUserScreen();

	cout << "Adding New User\n";

	do
	{

		AddNewUser();

		cout << "User Added succseesfuly,Do you want to add more users y/n\n";
		cin >> AddMoreUsers;
	} while (toupper(AddMoreUsers) == 'Y');
	

}

void printUserDateCard(StUser User)
{
	cout << "The following are the user details\n";

	cout << "User Name: " << User.UserNmae << endl;
	cout << "Pasword: " << User.Password << endl;
	cout << "Permissions: " << User.Permiision << endl;
	

}

void MarkUserToDeleteFromFile(vector<StUser>&VUser,string UserName)
{
	for (StUser& U : VUser)
	{
		if (UserName == U.UserNmae)
		{
			U.MarkToDelete = true;
			break;
		}
	}


}

void SaveUsersDataToFileAfterDelete(vector<StUser>VUser)
{
	fstream MyFile;

	MyFile.open(UserFileName,ios::out);

	if (MyFile.is_open())
	{
		for (StUser& U : VUser)
		{
			if (U.MarkToDelete != true)
			{
				MyFile <<ReverseUserDataToLine(U)<< endl;

			}
		}
	}
	MyFile.close();

}

string  ReadUserName()
{
	string UserName;
	cout << "Please eneter User Name\n";
	cin >> UserName;
	return UserName;
}

bool DeleteUserFromFile()
{
	string UserName;
	vector<StUser>VUser;
	StUser User;
	char Answer;

	UserName = ReadUserName();

	VUser = LoadUsersFromFile(UserFileName);

	if (FindUserByUserName(VUser,UserName,User))
	{
		if (User.UserNmae == "Admin")
		{
			cout << "You can not delete Admin\n";
			return false;
		}
		else
		{

			printUserDateCard(User);

			cout << "Are You sure to delete this user\n";
			cin >> Answer;

			if (toupper(Answer) == 'Y')
			{
				MarkUserToDeleteFromFile(VUser, User.UserNmae);
				SaveUsersDataToFileAfterDelete(VUser);
				VUser = LoadUsersFromFile(UserFileName);
				return true;
			}
			

		}



	}
     
	else
	{
		cout << "User with Username(" <<User.UserNmae<< ")not found\n";
		return false;
	}

}

void ShowDeleteUserScreen()
{
	cout << "____________________________________________________________\n";
	cout << "\t Delete User Screen\t";
	cout << "\n____________________________________________________________\n";


	if(DeleteUserFromFile()==true)
	cout << "User Deleted succseesfuly\n\n";


}

StUser ChangeUserData(string UserName)
{
	StUser UserUpDate;

	UserUpDate.UserNmae=UserName;

	cout << "\nPlease enter Password\n";
	getline(cin>>ws, UserUpDate.Password);


	UserUpDate.Permiision = ReadPermsiision();

	return UserUpDate;
}

bool UpDateUserDateByUserName(vector<StUser> &VUers,string UserName)
{
	char Answer;
	StUser User;

	if (FindUserByUserName(VUers,UserName,User))
	{
	   printUserDateCard(User);

	   cout << "Are Your sure To UpDate this user Y/N\n";
	   cin >> Answer;

	if (toupper(Answer) == 'Y')
	{
		for (StUser& U : VUers)
		{
			if (U.UserNmae == UserName)
			{
				U = ChangeUserData(U.UserNmae);
				break;
			}

		}

		SaveUsersDataToFile(VUers,UserFileName);

		return true;
	}

	}

	else
	{
		cout << "User with user Name{" << UserName << "} do not Found\n";
		return false;
	}

}

void ShowUpDateUserScreen()
{
	cout << "____________________________________________________________\n";
	cout << "\t UpDate User Screen\t";
	cout << "\n____________________________________________________________\n";

	vector<StUser> VUsers = LoadUsersFromFile(UserFileName);
	string UserName = ReadUserName();

	if(UpDateUserDateByUserName(VUsers, UserName))
	{
		cout << "User UpDate Was succseesufly\n";
	}

}

void ShowFindUserScreen()
{
	cout << "____________________________________________________________\n";
	cout << "\t Find User Screen\t";
	cout << "\n____________________________________________________________\n";

	string UserName = ReadUserName();
	StUser User;
	vector<StUser> VUsers;
	VUsers = LoadUsersFromFile(UserFileName);

	if (FindUserByUserName(VUsers,UserName,User))
	{
		printUserDateCard(User);
	}

	else
	{
		cout << "User Whit UserName (" << UserName << ") Do not Found\n";
	}


}

void PerformainManageMnueOption(EnManageOption Option)
{
	switch (Option)
	{
	case::EnLsitUser:

		system("cls");

		ShowUsersLsit();
		GoBackToManageUserMnueScreen();

		break;

	case ::EnAddNewUser:
		system("cls");

		AddNewUsers();
		GoBackToManageUserMnueScreen();

		break;

	case::EnDeleteUser:
		system("cls");

		ShowDeleteUserScreen();
		GoBackToManageUserMnueScreen();

		break;
	case ::EnUpdateUser:
		system("cls");

		ShowUpDateUserScreen();
		GoBackToManageUserMnueScreen();

		break;
	case::EnFindUser:
		system("cls");

		ShowFindUserScreen();
		GoBackToManageUserMnueScreen();


		break;
	case ::EnMainMnue:
		system("cls");

		ٍٍShowMainMnue();

		break;
	}



}

void ShowManageUserMnueScreen()
{

	if (!CheckAccessPerMissions(EnMainMnuePerMission::PManageUsers))
	{
		ShowAccessdelinedMassage();
		GoBackToMainMnue();

		return;

	}

	system("cls");
	cout << "____________________________________________________________\n";
	cout << "____________________________________________________________\n";

	cout << "\t Manage User Mnue Screen\t";
	cout << "\n____________________________________________________________\n";
	cout << "____________________________________________________________\n";

	cout << "\t\t[1] Lsit Users\n";
	cout << "\t\t[2] Add Nwe User\n";
	cout << "\t\t[3] Delete User\n";
	cout << "\t\t[4] Update User\n";
	cout << "\t\t[5] Find User\n";
	cout << "\t\t[6] Main Mnue\n";

	cout << "\n____________________________________________________________\n";
	cout << "____________________________________________________________\n";

	PerformainManageMnueOption(EnManageOption(ReadManageOption()));
}

void PerFormMainMnueOption(EnMainMnueOption MainMnueOption)
{
	switch (MainMnueOption)
	{
	case EnMainMnueOption::EnListClients:
		
			system("cls");
			
			showAllClientScreen();
		    GoBackToMainMnue();

			break;
			

	case EnMainMnueOption::EnAddnewClient:
		
		system("cls");

		
		ShowAddClientsScreen();
		GoBackToMainMnue();
			break;
		
		
	case EnMainMnueOption::EnDeleteClent:

		system("cls");


	  ShowDeleteClinetScreen();
      GoBackToMainMnue();

			break;

	case EnMainMnueOption::EnUpDateClientInfo:

		
			system("cls");
			
				ShowClinetUpDateScreen();
			    GoBackToMainMnue();

			break;
		

	case EnMainMnueOption::EnFindClient:
{
			system("cls");

				ShowFindClientScreen();
			    GoBackToMainMnue();
			break;

		}


	case EnMainMnueOption::EnShowTransactionScreen:

		
			system("cls");
			
	    	ShowTransactionScreen();
		

			break;
		
	case EnMainMnueOption::EnManageUsers:

		
			system("cls");

		  ShowManageUserMnueScreen();

		
	case EnMainMnueOption::EnLogout:
		system("cls");

		Login();
	}
}

short ReadMainMnueOption()
{
	short Choise = 0;
	cout << "Choose what do you want to do [1 to 8]?\n";
	cin >> Choise;
	return Choise;
}

void ٍٍShowMainMnue()
{
	system("cls");
	cout << "-------------------------------------------------------------\n";
	cout << "-------------------------------------------------------------\n";
	cout << "\n\t\t\t\t Main Mnue Sctean\t\t\t\t\n";
	cout << "-------------------------------------------------------------\n";
	cout << "-------------------------------------------------------------\n";
	cout << "\t\t[1] Show Client List\n";
	cout << "\t\t[2] Add Client\n";
	cout << "\t\t[3] Delete Client\n";
	cout << "\t\t[4]UpDate Client\n";
	cout << "\t\t[5]Find Client\n";
	cout << "\t\t[6]Transaction\n";
	cout << "\t\t[7] Manage Users \n";
	cout << "\t\t[8] Logout \n";
	cout << "-------------------------------------------------------------\n";
	cout << "-------------------------------------------------------------\n";
	PerFormMainMnueOption((EnMainMnueOption)ReadMainMnueOption());
}

void Login()
{
	string UserName;
	string Password;
	bool UserFailed = false;

	do
	{
		system("cls");
		ShowLoginScreen();

		if (UserFailed)
		{
			cout << "Invlaid UserName/Password\n";
		}

		cout << "Please enter UserName\n";
		cin >> UserName;
		cout << "Please enter Password\n";
		cin >> Password;

		
		UserFailed = !(LoadUserInfo(UserName,Password));


	} while (UserFailed == true);

	ٍٍShowMainMnue();

}

int main()
{
	Login();
	system("pause>0");
	return 0;
}