#include <iostream>
#include <string>
#include<vector>
#include<fstream>
#include<iomanip>

using namespace std;

const string namefile = "client.txt";

const string adminfile = "Admins.txt";

enum enchoiceUser { showMainMenu = 1, AddNewClient = 2, DeleteAccount = 3, UpdateUser = 4, FindAccount = 5, Transcation = 6, MangeUser = 7, LogOut = 8 };

enum entrans { Deposit = 1, withDraw = 2, TotalBalances = 3, MainMenu = 4 };

enum enmanage { ListUser = 1, AddAdmin = 2, deleteAdmin = 3, UpdateAdmin = 4, FindAdmin = 5, Mainmeun = 6 };

struct stUserInfo {
    string AccountNum;
    string Code;
    string Name;
    string phone;
    double Balance=0;
    bool mark = true;
};

struct stAdminInfo {
    string Username;
    string password;
    char ShowMainMenu = 'y';
    char ShowAddClient = 'y';
    char ShowDelete = 'y';
    char ShowUpdate = 'y';
    char ShowFind = 'y';
    char ShowTranscation = 'y';
    char ShowMangeUser = 'y';
    bool Mark = true;
};

stUserInfo vinfoToStruct(string line, string dim, string accountnum = " ");

vector<stUserInfo>showclientlist(string accountnum = "");

pair < bool, stAdminInfo> mark;

string EnterUsername1();

string EnterUsername2();

void PageTeleport(string,string);

enchoiceUser Userchoice()
{
    short num;
    cout << "choice what do yoy want to do?[1 to 8]";
    cin >> num;
    while (num > 8 || num < 1)
    {
        cout << "Try again:";
        cin >> num;
    }
    return (enchoiceUser)num;
}

enchoiceUser main_menue()
{
    cout << "=============================================\n";
    cout << setw(15) << "\t\tMain Menu screen\n";
    cout << "=============================================\n";
    cout << "\t[1] Show client list\n";
    cout << "\t[2] Add new client\n";
    cout << "\t[3] delete client\n";
    cout << "\t[4] Update client info\n";
    cout << "\t[5] Find client\n";
    cout << "\t[6] Transcation\n";
    cout << "\t[7] Manage Users\n";
    cout << "\t[8] Log Out\n";
    cout << "=============================================\n";
    enchoiceUser use = Userchoice();
    system("cls");
    return use;
}

string checkaccountnum(string account)
{
    vector<stUserInfo>vinformation = showclientlist();
    for (stUserInfo& user : vinformation)
    {
        if (user.AccountNum == account)
        {
            cout << "account num already exsit,enter another account num :\n";
            cin >> account;
            checkaccountnum(account);
        }
    }
    return account;
}

stUserInfo Addnew()
{
    stUserInfo newuser;
    cout << "please Enter Account Num :";
    getline(cin >> ws, newuser.AccountNum);
    checkaccountnum(newuser.AccountNum);
    cout << "please Enter Pin User :";
    getline(cin >> ws, newuser.Code);
    cout << "please Enter your Name :";
    getline(cin >> ws, newuser.Name);
    cout << "please Enter your Phone :";
    getline(cin >> ws, newuser.phone);
    cout << "please Enter your Balance :";
    cin >> newuser.Balance;
    return newuser;

}

string clientToFile(stUserInfo newuser, string delim)
{
    string word = "";
    word += newuser.AccountNum + delim;
    word += newuser.Code + delim;
    word += newuser.Name + delim;
    word += newuser.phone + delim;
    word += to_string(newuser.Balance);
    return word;

}

void SaveToFile(string word)
{
    fstream myfile;
    myfile.open(namefile, ios::out | ios::app);
    if (myfile.is_open())
    {
        myfile << word << endl;
    }
    myfile.close();
}

void AddNewClientpage() {
    cout << "=============================================\n";
    cout << setw(15) << "\t\tAdd New Client Screen\n";
    cout << "=============================================\n";
    stUserInfo add = Addnew();
    SaveToFile(clientToFile(add, "#//#"));
    cout << "saved successfully\n";
}

vector<string> extractlineFromFile(string line, string delim)
{
    vector<string>vinfo;
    int pos = 0;
    string word = "";
    while ((pos = line.find(delim)) != std::string::npos)
    {
        word = line.substr(0, pos);
        if (word != "")
            vinfo.push_back(word);
        line.erase(0, pos + delim.length());

    }
    if (line != "")
        vinfo.push_back(line);
    return vinfo;

}

void showClientPage(string accountnum="")
{
    vector<stUserInfo>vinformation = showclientlist();
    cout << "\t\t\t\t\tClient List(" << vinformation.size() << ") Client(s).\n";
    cout << "______________________________________________________________________________________________________________\n\n";
    cout << '|' << left << setw(15) << " Account Number";
    cout << '|' << left << setw(15) << " Pin code";
    cout << '|' << left << setw(40) << " Client Name";
    cout << '|' << left << setw(20) << " Phone";
    cout << '|' << left << setw(20) << " Balance" << endl;
    cout << "______________________________________________________________________________________________________________\n\n";
    
    for (stUserInfo& user : vinformation)
    {
        cout << '|' << left << setw(15) << user.AccountNum;
        cout << '|' << left << setw(15) << user.Code;
        cout << '|' << left << setw(40) << user.Name;
        cout << '|' << left << setw(20) << user.phone;
        cout << '|' << left << setw(20) << user.Balance << endl;
    }
    cout << "______________________________________________________________________________________________________________\n\n";
}

void editedClientPage()
{
    fstream myfile;
    myfile.open(namefile, ios::out);
    if (myfile.is_open())
    {
        myfile << "";
    }
    myfile.close();
}

void DeletClientPage()
{
    cout << "=============================================\n";
    cout << setw(15) << "\t\tDelete Client List\n";
    cout << "=============================================\n";
    cout << "enter Account Number :";
    string numaccount;
    cin >> numaccount;
    cout << "the following are the client details :\n";
    cout << "=============================================\n";
    vector<stUserInfo>vinformation = showclientlist(numaccount);
    editedClientPage();
    for (stUserInfo& user : vinformation)
    {
        if (!user.mark)
        {
            cout << left << setw(20) << " Account Number :" << user.AccountNum << endl;
            cout << left << setw(20) << " Pin code :" << user.Code << endl;
            cout << left << setw(20) << " Client Name :" << user.Name << endl;
            cout << left << setw(20) << " Phone :" << user.phone << endl;
            cout << left << setw(20) << " Balance :" << user.Balance << endl;
            cout << "______________________________________________________________________________________________________________\n\n";
            break;
        }
    }
    cout << "Do you want to delete?\n";
    char y;
    cin >> y;
    if (y == 'y' || y == 'Y') {
        for (stUserInfo& user : vinformation)
        {
            if (user.mark)
                SaveToFile(clientToFile(user, "#//#"));
            user.mark = true;
        }
    }
    else
        return;

}

void findPage()
{
    cout << "=============================================\n";
    cout << setw(15) << "\t\tFind Client List\n";
    cout << "=============================================\n";
    cout << "enter Account Number :";
    string numaccount;
    cin >> numaccount;
    cout << "the following are the client details :\n";
    cout << "=============================================\n";
    vector<stUserInfo>vinformation = showclientlist(numaccount);
    for (stUserInfo& user : vinformation)
    {
        if (!user.mark)
        {
            cout << left << setw(20) << " Account Number :" << user.AccountNum << endl;
            cout << left << setw(20) << " Pin code :" << user.Code << endl;
            cout << left << setw(20) << " Client Name :" << user.Name << endl;
            cout << left << setw(20) << " Phone :" << user.phone << endl;
            cout << left << setw(20) << " Balance :" << user.Balance << endl;
            cout << "______________________________________________________________________________________________________________\n\n";
            break;
        }
        user.mark = true;
    }
}

stUserInfo UpdateUserInfo(string useraccontnum)
{
    stUserInfo info;
    info.AccountNum = useraccontnum;
    cout << "please Enter New Pin User :";
    getline(cin >> ws, info.Code);
    cout << "please Enter your New Name :";
    getline(cin >> ws, info.Name);
    cout << "please Enter your New Phone :";
    getline(cin >> ws, info.phone);
    cout << "please Enter your New Balance :";
    cin >> info.Balance;
    return info;
    
}

void UpdateClientPage()
{
    cout << "=============================================\n";
    cout << setw(15) << "\t\tUpdate Client List\n";
    cout << "=============================================\n";
    cout << "enter Account Number :";
    string numaccount;
    cin >> numaccount;
    cout << "the following are the client details :\n";
    cout << "=============================================\n";
    vector<stUserInfo>vinformation = showclientlist(numaccount);
    
    for (stUserInfo& user : vinformation)
    {
        if (!user.mark)
        {
            cout << left << setw(20) << " Account Number :" << user.AccountNum << endl;
            cout << left << setw(20) << " Pin code :" << user.Code << endl;
            cout << left << setw(20) << " Client Name :" << user.Name << endl;
            cout << left << setw(20) << " Phone :" << user.phone << endl;
            cout << left << setw(20) << " Balance :" << user.Balance << endl;
            cout << "______________________________________________________________________________________________________________\n\n";
            user = UpdateUserInfo(numaccount);
            break;
        }
    }
    cout << "Do you want to Update?\n";
    char y;
    cin >> y;
    if (y == 'y' || y == 'Y') {
        editedClientPage();
        for (stUserInfo& user : vinformation)
        {
            user.mark = true;
            SaveToFile(clientToFile(user, "#//#"));
        }
    }
}

entrans Usertrans()
{
    short num;
    cout << "choice what do yoy want to do?[1 to 4]";
    cin >> num;
    while (num > 4 || num < 1)
    {
        cout << "Try again:";
        cin >> num;
    }
    return (entrans)num;
}

entrans transMenu()
{
    cout << "=============================================\n";
    cout << setw(15) << "\t\tTransaction Menu screen\n";
    cout << "=============================================\n";
    cout << "\t[1] Deposit\n";
    cout << "\t[2] Withdraw\n";
    cout << "\t[3] Total Balance\n";
    cout << "\t[4] Main Menu\n";
    cout << "=============================================\n";
    entrans use = Usertrans();
    system("cls");
    return use;
}

void DipostScreen()
{
    cout << "=============================================\n";
    cout << setw(15) << "\t\tDeposit screen\n";
    cout << "=============================================\n";
    string accountnum;
    cout << "enter thr account number:\n";
    cin >> accountnum;
    cout << "the following are the client details :\n";
    cout << "=============================================\n";
    vector<stUserInfo>vinformation = showclientlist(accountnum);
    editedClientPage();
    for (stUserInfo& user : vinformation)
    {
        if (!user.mark)
        {
            cout << left << setw(20) << " Account Number :" << user.AccountNum << endl;
            cout << left << setw(20) << " Pin code :" << user.Code << endl;
            cout << left << setw(20) << " Client Name :" << user.Name << endl;
            cout << left << setw(20) << " Phone :" << user.phone << endl;
            cout << left << setw(20) << " Balance :" << user.Balance << endl;
            cout << "______________________________________________________________________________________________________________\n\n";
            break;
        }
    }
    cout << "Pls enter amount?\n";
    double amount;
    cin >> amount;
        for (stUserInfo& user : vinformation)
        {
            if (!user.mark)
                user.Balance += amount;
            user.mark = true;
            SaveToFile(clientToFile(user, "#//#"));
        }

}

void withdrawScreen()
{
    cout << "=============================================\n";
    cout << setw(15) << "\t\tDeposit screen\n";
    cout << "=============================================\n";
    string accountnum;
    cout << "enter thr account number:\n";
    cin >> accountnum;
    cout << "the following are the client details :\n";
    cout << "=============================================\n";
    vector<stUserInfo>vinformation = showclientlist(accountnum);
    editedClientPage();
    for (stUserInfo& user : vinformation)
    {
        if (!user.mark)
        {
            cout << left << setw(20) << " Account Number :" << user.AccountNum << endl;
            cout << left << setw(20) << " Pin code :" << user.Code << endl;
            cout << left << setw(20) << " Client Name :" << user.Name << endl;
            cout << left << setw(20) << " Phone :" << user.phone << endl;
            cout << left << setw(20) << " Balance :" << user.Balance << endl;
            cout << "______________________________________________________________________________________________________________\n\n";
            break;
        }
    }
    cout << "Pls enter amount?\n";
    double amount;
    cin >> amount;
    for (stUserInfo& user : vinformation)
    {
        if (!user.mark)
            user.Balance -= amount;
        user.mark = true;
        SaveToFile(clientToFile(user, "#//#"));
    }

}

void totalbalancescreen() 
{
    vector<stUserInfo>vinformation = showclientlist();
    cout << "\t\t\t\t\tBalance List (" << vinformation.size() << ") Client(s).\n";
    cout << "______________________________________________________________________________________________________________\n\n";
    cout << '|' << left << setw(20) << " Account Number";
    cout << '|' << left << setw(40) << " Client Name";
    cout << '|' << left << setw(20) << " Balance" << endl;
    cout << "______________________________________________________________________________________________________________\n\n";
    for (stUserInfo& user : vinformation)
    {
        cout << '|' << left << setw(20) << user.AccountNum;
        cout << '|' << left << setw(40) << user.Name;
        cout << '|' << left << setw(20) << user.Balance << endl;
    }
    cout << "______________________________________________________________________________________________________________\n\n";
}

void TransactionTeleport(string account,string pass)
{
    entrans telpage = transMenu();
    switch (telpage)
    {
    case Deposit:
        DipostScreen();
        system("pause");
        system("cls");
        TransactionTeleport(account, pass);
        break;
    case withDraw:
        withdrawScreen();
        system("pause");
        system("cls");
        TransactionTeleport(account, pass);
        break;
    case TotalBalances:
        totalbalancescreen();
        system("pause");
        system("cls");
        TransactionTeleport(account, pass);
        break;
    case MainMenu:

        system("cls");
        PageTeleport(account, pass);
        break;
    }
}

stAdminInfo Addnewadmin()
{
    stAdminInfo admin;
    cout << "please Enter username :";
    getline(cin >> ws, admin.Username);
    cout << "please Enter a pssword :";
    getline(cin >> ws, admin.password);
    cout << "Show Menu Access?y/n  ";
    cin >> admin.ShowMainMenu;
    cout << "Can AddClint?y/n  ";
    cin >> admin.ShowAddClient;
    cout << "Can delete Admin?y/n  ";
    cin >> admin.ShowDelete;
    cout << "can update admin?y/n  ";
    cin >> admin.ShowUpdate;
    cout << "can find admin?y/n  ";
    cin >> admin.ShowFind;
    cout << "Can make transcation?y/n  ";
    cin >> admin.ShowTranscation;
    cout << "can access to manage page?y/n  ";
    cin >> admin.ShowMangeUser;
    return admin;

}

string AdminToFile(stAdminInfo newuser, string delim)
{
    string word = "";
    word += newuser.Username + delim;
    word += newuser.password + delim;
    word += newuser.ShowMainMenu + delim;
    word += newuser.ShowAddClient + delim;
    word += newuser.ShowDelete + delim;
    word += newuser.ShowUpdate + delim;
    word += newuser.ShowFind + delim;
    word += newuser.ShowTranscation + delim;
    word += newuser.ShowMangeUser;
    return word;

}

void SaveToFileAdmin(string word)
{
    fstream myfile;
    myfile.open(adminfile, ios::out | ios::app);
    if (myfile.is_open())
    {
        myfile << word << endl;
    }
    myfile.close();
}

void AddNewAdminpage() {
    cout << "=============================================\n";
    cout << setw(15) << "\t\tAdd New Admin Screen\n";
    cout << "=============================================\n";
    stAdminInfo admin = Addnewadmin();
    SaveToFileAdmin(AdminToFile(admin, "#//#"));
    cout << "saved successfully\n";
}

vector<string> extractlineFromFileAdmin(string line, string delim)
{
    vector<string>vinfo;
    int pos = 0;
    string word = "";
    while ((pos = line.find(delim)) != std::string::npos)
    {
        word = line.substr(0, pos);
        if (word != "")
            vinfo.push_back(word);
        line.erase(0, pos + delim.length());

    }
    if (line != "")
        vinfo.push_back(line);
    return vinfo;

}

stAdminInfo vinfoAdminToStruct(string line, string dim)
{
    vector<string>vinfo = extractlineFromFileAdmin(line, dim);

    stAdminInfo info;
    if (vinfo.size() < 5)
        return info;
    info.Username = vinfo[0];
    info.password = vinfo[1];
    info.ShowMainMenu =vinfo[2][0];
    info.ShowAddClient = vinfo[3][0];
    info.ShowDelete = vinfo[4][0];
    info.ShowUpdate = vinfo[5][0];
    info.ShowFind = vinfo[6][0];
    info.ShowTranscation = vinfo[7][0];
    info.ShowMangeUser = vinfo[8][0];
    return info;

}

vector<stAdminInfo>showadminlist()
{
    vector<stAdminInfo> vinformation;

    fstream myfile;
    myfile.open(adminfile, ios::in);
    if (myfile.is_open())
    {
        string line;
        stAdminInfo info;
        while (getline(myfile, line))
        {
            info = vinfoAdminToStruct(line, "#//#");
            vinformation.push_back(info);

        }
        myfile.close();
    }
    return vinformation;
}

void findPageAdmin()
{
    cout << "=============================================\n";
    cout << setw(15) << "\t\tFind Admin List\n";
    cout << "=============================================\n";
    cout << "enter Account Number :";
    string numaccount;
    cin >> numaccount;
    cout << "the following are the Admin details :\n";
    cout << "=============================================\n";
    vector<stAdminInfo>vinformation = showadminlist();
    for (stAdminInfo& user : vinformation)
    {
        if (user.Username == numaccount)
        {
            cout << left << setw(20) << " Account Number :" << user.Username << endl;
            cout << left << setw(20) << " Pin code :" << user.password << endl;
            cout << "______________________________________________________________________________________________________________\n\n";
            break;
        }
       
    }
}

void editedAdminPage()
{
    fstream myfile;
    myfile.open(adminfile, ios::out);
    if (myfile.is_open())
    {
        myfile << "";
    }
    myfile.close();
}

void DeletAdminPage()
{
    cout << "=============================================\n";
    cout << setw(15) << "\t\tDelete Admin List\n";
    cout << "=============================================\n";
    cout << "enter Account Number :";
    string numaccount;
    cin >> numaccount;
    cout << "the following are the client details :\n";
    cout << "=============================================\n";
    vector<stAdminInfo>vinformation = showadminlist();
    editedAdminPage();
    for (stAdminInfo& user : vinformation)
    {
        if (user.Username==numaccount)
        {
            cout << left << setw(20) << " Account Number :" << user.Username << endl;
            cout << left << setw(20) << " Password :" << user.password << endl;
            cout << "______________________________________________________________________________________________________________\n\n";
            break;
        }
    }
    cout << "Do you want to delete?\n";
    char y;
    cin >> y;
    if (y == 'y' || y == 'Y') {
        for (stAdminInfo& user : vinformation)
        {
            if (user.Username != numaccount)
                SaveToFileAdmin(AdminToFile(user, "#//#"));

        }
    }
    else
        return;

}

pair<bool,stAdminInfo> chicklogin(string account,string pass)
{
    vector<stAdminInfo> vinfo = showadminlist();
    for (stAdminInfo& info : vinfo)
    {
        if (info.Username == account)
        {
            if (info.password == pass) 
            {

                mark.first = true;
                mark.second =info;
                return mark;
            }

        }
    }
    stAdminInfo d;
    mark.first = false;
    mark.second = d;
    return mark;
}

stAdminInfo UpdateAdminInfo(string useraccontnum)
{
    stAdminInfo admin;
    admin.Username = useraccontnum;
    cout << "please Enter New pssword :";
    getline(cin >> ws, admin.password);
    cout << "Show Menu Access?y/n";
    cin >> admin.ShowMainMenu;
    cout << "Can AddClint?y/n";
    cin >> admin.ShowAddClient;
    cout << "Can delete Admin?y/n";
    cin >> admin.ShowDelete;
    cout << "can update admin?y/n";
    cin >> admin.ShowUpdate;
    cout << "can find admin?y/n";
    cin >> admin.ShowFind;
    cout << "Can make transcation?y/n";
    cin >> admin.ShowTranscation;
    cout << "can access to manage page?y/n";
    cin >> admin.ShowMangeUser;
    return admin;

}

void accessDenied()
{
    cout << "____________________________________\n";
    cout << "Access Denied,\n";
    cout << "you Dont have permission to do this,\n";
    cout << "please contact the admin,\n";
    cout << "____________________________________\n";
}

void UpdateAdminPage()
{
    cout << "=============================================\n";
    cout << setw(15) << "\t\tUpdate Admin List\n";
    cout << "=============================================\n";
    cout << "enter Username :";
    string numaccount;
    cin >> numaccount;
    cout << "the following are the client details :\n";
    cout << "=============================================\n";
    vector<stAdminInfo>vinformation = showadminlist();
    for (stAdminInfo& user : vinformation)
    {
        if (user.Username == numaccount)
        {
            cout << left << setw(20) << " Account Number :" << user.Username << endl;
            cout << left << setw(20) << " Password :" << user.password << endl;
            cout << "______________________________________________________________________________________________________________\n\n";
            break;
        }
    }
    cout << "Do you want to Update?\n";
    char y;
    cin >> y;
    if (y == 'y' || y == 'Y') {
        editedAdminPage();
        for (stAdminInfo & user : vinformation)
        {
            if (user.Username == numaccount)
            {
                user = UpdateAdminInfo(numaccount);
            }
            SaveToFileAdmin(AdminToFile(user, "#//#"));
        }
    }
}

void startpage()
{
    cout << "=============================================\n";
    cout << "\t\tLogin Page\n";
    cout << "=============================================\n";
    string account = EnterUsername1();
    string pass = EnterUsername2();
    if (chicklogin(account,pass).first)
        PageTeleport(account,pass);
    else
    {
        cout << "try again\n";
        system("pause");
        system("cls");
        startpage();
    }
}



enmanage AdminChoice()
{
    short num;
    cout << "choice what do yoy want to do?[1 to 6]";
    cin >> num;
    while (num > 6 || num < 1)
    {
        cout << "Try again:";
        cin >> num;
    }
    return (enmanage)num;
}

enmanage transMenuManage()
{
    cout << "=============================================\n";
    cout << "\tManage Menu screen\n";
    cout << "=============================================\n";
    cout << "\t[1] List Users \n";
    cout << "\t[2] Add new admin\n";
    cout << "\t[3] Delete Users\n";
    cout << "\t[4] Upload Users\n";
    cout << "\t[5] Find Users\n";
    cout << "\t[6] Main Menu\n";
    cout << "=============================================\n";
    enmanage use = AdminChoice();
    system("cls");
    return use;
}

int premission(stAdminInfo info)
{
    int i = 0;
    if (info.ShowMainMenu == 'y')
        i = 1;
    if (info.ShowAddClient == 'y')
        i += 2;
    if (info.ShowDelete== 'y')
        i += 3;
    if (info.ShowUpdate == 'y')
        i += 4;
    if (info.ShowFind == 'y')
        i += 5;
    if (info.ShowTranscation == 'y')
        i += 6;
    if (info.ShowMangeUser == 'y')
        i += 7;
    return i;
}

void AdminListPage()
{
    vector<stAdminInfo>vinformation = showadminlist();
    cout << "\t\t\t\t\t List (" << vinformation.size() << ") Admin(s).\n";
    cout << "______________________________________________________________________________________________________________\n\n";
    cout << '|' << left << setw(20) << " user account";
    cout << '|' << left << setw(20) << " password";
    cout << '|' << left << setw(20) << " permissions" << endl;
    cout << "______________________________________________________________________________________________________________\n\n";
    for (stAdminInfo& user : vinformation)
    {
        cout << '|' << left << setw(20) << user.Username;
        cout << '|' << left << setw(20) << user.password;
        cout << '|' << left << setw(20) << premission(user) << endl;
    }
    cout << "______________________________________________________________________________________________________________\n\n";
}

void TeleportManageuserPage(string account,string pass)
{
    enmanage manage = transMenuManage();
    switch (manage)
    {
    case ListUser:
        AdminListPage();
        system("pause");
        system("cls");
        TeleportManageuserPage(account, pass);
        break;
    case AddAdmin:
        AddNewAdminpage();
        system("pause");
        system("cls");
        TeleportManageuserPage(account, pass);
        break;
    case deleteAdmin:
        DeletAdminPage();
        system("pause");
        system("cls");
        TeleportManageuserPage(account, pass);
        break;
    case UpdateAdmin:
        UpdateAdminPage();
        system("pause");
        system("cls");
        TeleportManageuserPage(account, pass);
        break;
    case FindAdmin:
        findPageAdmin();
        system("pause");
        system("cls");
        TeleportManageuserPage(account, pass);
        break;
    case Mainmeun:
        PageTeleport(account, pass);
        break;
   
    }
}

int main()
{
    startpage();
    return 0;
}

stUserInfo vinfoToStruct(string line, string dim, string accountnum)
{
    vector<string>vinfo = extractlineFromFile(line, dim);

    stUserInfo info;
    if (vinfo.size() < 5)
        return info;
    info.AccountNum = vinfo[0];
    info.Code = vinfo[1];
    info.Name = vinfo[2];
    info.phone = vinfo[3];
    info.Balance = stod(vinfo[4]);
    if (accountnum == info.AccountNum)
        info.mark = false;
    return info;

}

vector<stUserInfo>showclientlist(string accountnum)
{
    vector<stUserInfo> vinformation;

    fstream myfile;
    myfile.open(namefile, ios::in);
    if (myfile.is_open())
    {
        string line;
        stUserInfo info;
        while (getline(myfile, line))
        {
            info = vinfoToStruct(line, "#//#", accountnum);
            vinformation.push_back(info);

        }
        myfile.close();
    }
    return vinformation;
}

void PageTeleport(string account,string pass)
{
    system("cls");
    enchoiceUser telpage = main_menue();
    stAdminInfo info = chicklogin(account,pass).second;
    switch (telpage)
    {
    case enchoiceUser::showMainMenu:
        if (info.ShowMainMenu == 'y')
        {
            showClientPage();
            system("pause");
            system("cls");
            PageTeleport(account,pass);
            break;
        }
        else
        {
            accessDenied();
            system("pause");
            system("cls");
            PageTeleport(account, pass);
            break;
        }
    case AddNewClient:
        if (info.ShowAddClient == 'y')
        {
            AddNewClientpage();
            system("pause");
            system("cls");
            PageTeleport(account, pass);
            break;
        }
        else
        {
            accessDenied();
            system("pause");
            system("cls");
            PageTeleport(account, pass);
            break;
        }
    case DeleteAccount:
        if (info.ShowDelete == 'y')
        {
            DeletClientPage();
            system("pause");
            system("cls");
            PageTeleport(account, pass);
            break;
        }
        else
        {
            accessDenied();
            system("pause");
            system("cls");
            PageTeleport(account, pass);
            break;
        }
    case UpdateUser:
        if (info.ShowUpdate == 'y')
        {
            UpdateClientPage();
            system("pause");
            system("cls");
            PageTeleport(account, pass);
            break;
        }
        else
        {
            accessDenied();
            system("pause");
            system("cls");
            PageTeleport(account, pass);
            break;
            }
    case FindAccount:
        if (info.ShowFind == 'y')
        {
            findPage();
            system("pause");
            system("cls");
            PageTeleport(account, pass);
            break;
        }
        else
        {
            accessDenied();
            system("pause");
            system("cls");
            PageTeleport(account, pass);
            break;
            }
    case Transcation:
        if (info.ShowTranscation == 'y')
        {
            TransactionTeleport(account, pass);
            system("pause");
            system("cls");
            break;
        }
        else
        {
            accessDenied();
            system("pause");
            system("cls");
            PageTeleport(account, pass);
            break;
        }
    case MangeUser:
        if (info.ShowMangeUser == 'y')
        {
            TeleportManageuserPage(account, pass);
            break;
        }
        else
        {
            accessDenied();
            system("pause");
            system("cls");
            PageTeleport(account, pass);
            break;
            }
    case LogOut:
        startpage();
        system("cls");
        break;
      
    }
}
string EnterUsername1()
{
    string account;
    cout << "Enter user name : ";
    cin >> account;
    
    return account;
}
string EnterUsername2()
{
    cout << "Enter your password : ";
    string pass;
    cin >> pass;
    return pass;
}