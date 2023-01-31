#include "Banking System.h"
#include <bits/stdc++.h>
using namespace std;

//static int id = 0;

BankAccount::BankAccount(int num){
    balance = num;
}


int BankAccount::get_acc_ID(){
    return acc_ID;
}

int BankAccount::get_balance(){
    return balance;
}

void BankAccount::set_balance(int n){
    balance = n;
}

bool BankAccount::withdraw(int n){

    if (n <= balance){
        balance -= n;
        return true;
    }
    else{
        cout << "Your balance is not sufficient" << endl;
        return false;
    }

}

void BankAccount::deposit(int n){
    balance += n;
}


SavingsBankAccount::SavingsBankAccount() : BankAccount(minimumBalance){}

SavingsBankAccount::SavingsBankAccount(int n) : BankAccount(n){}

bool SavingsBankAccount::withdraw(int n){
    if ((balance - n) >= minimumBalance){
        balance -= n;
        return true;
    }
    else {
        return false;
    }
}

bool SavingsBankAccount::deposit(int n){
    if (n >= 100){
        balance += n;
        return true;
    }
    else{
        return false;
    }
}

int SavingsBankAccount::get_minimumBalance() {
    return minimumBalance;
}

Clients::Clients(string name, string address, string phone , string balance, int type,int id){
    this->name = name;
    this->address = address;
    this->phone = phone;
    this->balance = stoi(balance);
    this->acc_type = type;
    this->acc_ID = id;
}

string Clients:: getName() {
    return name;
}

void Clients:: setName(string name) {
    this->name = name;
}

string Clients::getAddress() {
    return address;
}

void Clients::setAddress(string address) {
    this->address = address;
}

string Clients::getPhone() {
    return phone;
}

void Clients::setPhone(string phone) {
    this->phone = phone;
}

BankAccount Clients::getAccount() {
    return account;
}

void Clients::setAccount(BankAccount account) {
    this->account = account;
}

void Clients::view() {
    cout<<"Name : "<<name<<endl;
    cout<<"Address : "<<address<<endl;
    cout<<"Phone number : "<<phone<<endl;
    cout<<"Balance : "<<balance<<endl;
    cout<<"Account ID : FCAI-"<<acc_ID<<endl;
    if(acc_type == 1){
        cout<<"Account Type : Basic Bank Account"<<endl;
    }
    else{
        cout<<"Account Type : Savings Bank Account"<<endl;
    }
}

int Clients::get_type() {
    return acc_type;
}


vector<string> spliter(string s, char delimiter)
{
    vector<string> v;
    string d = "";
    for (auto x : s)
    {
        if (x == delimiter)
        {
            v.push_back(d);
            d = "";
        }
        else
        {
            d = d + x;
        }
    }
    v.push_back(d);
    return v;
}

int get_type(){
}

void BankingApplication::addClient()
{
    string name , address , phoneNumber;
    string balance, type;
    int id;

    cout<<"Please enter your name:\n>>";
    getline(cin , name);

    cout<<"Please enter your address:\n>>";
    getline(cin , address);

    cout<<"Please enter your phone number:\n>>";
    getline(cin , phoneNumber);

    cout<<"What Type of Account Do You Like?\n(1) Basic \n(2) Saving Account\nType 1 or 2\n>>";
    while(true){

        getline(cin, type);

        if(type == "1" or type == "2"){
            break;
        }
        else{
            cout << "Please enter either 1 or 2\n>>";

        }
    }


    cout<<"Please enter your balance:\n>>";
    while(true){

        getline(cin, balance);
        int counter = 0;

        bool con = true, con2 = true;
        for (int i = 0; i < balance.length(); i++){

            if(!isdigit(balance[i]) or counter > 1 ){
                con = false;
            }
            if (balance[i] == '.'){
                counter++;
            }
        }

        int z = stoi(balance);
        if (type == "2" and z < 1000){
            con2 = false;
            cout << "Please enter a value greater than or equal 1000\n";
        }
    if(con && con2){
        break;
    }
    else{
        cout << "Please enter real or integer amounts only\n>>";
    }

    }

    id = ClientsInfo.size();

    Clients cl1(name, address, phoneNumber, balance, stoi(type), id);
    ClientsInfo.push_back(cl1);

}

void BankingApplication::printClients(){
    if(ClientsInfo.size()==0){

        cout << "No accounts were created yet. Please create an account first "<< endl;
    }
    else{

        for(int i = 0; i < ClientsInfo.size(); i++){
            ClientsInfo[i].view();
        }
    }
}

void BankingApplication::withdraw(){

    string ID;
    bool found = 0;

    cout << "Please enter your Account ID (e.g., FCAI-015)\n>>FCAI-";
    getline(cin, ID);

    for(int i = 0; i < ClientsInfo.size(); i++){

        bool accType = false;
        int intBlnc;


        if (ClientsInfo[i].get_acc_ID() == stoi(ID)) {
            found = true;

            if (ClientsInfo[i].get_type() == 1) {
                accType = 1;
            } else {
                accType = 0;
            }
        }

        intBlnc = ClientsInfo[i].get_balance();
        //withdrawing based on the account type
        if(accType){

            BankAccount ob(intBlnc);
            while(true){
                string money;
                bool con = 1;
                cout<<"Please enter the amount you wish to withdraw:  "<<endl;
                getline(cin, money);
                if(ob.withdraw(stoi(money))){
                    ClientsInfo[i].set_balance(ob.get_balance());
                    cout<<"Process completed successfully."<<endl;
                    break;
                }
                else
                {
                    cout << "If you want to go back please enter 0";
                    cin >> con;
                    if(!con){
                        break;
                    }
                }
            }
        }


        else{
            SavingsBankAccount ob (intBlnc);

            while(true){
                int money;
                bool con;
                cout<<"Please enter the amount you wish to withdraw:  "<<endl;
                cin>>money;
                if(ob.withdraw(money)) {
                    cout << "Process completed successfully." << endl;
                    ClientsInfo[i].set_balance(ob.get_balance());
                    break;
                }
                else{
                    cout << "If you want to go back please enter 0";
                    cin >> con;
                    if(!con){
                        break;
                    }
                }
            }
        }

    }
    if(!found){
        cout << "this ID not found " << endl;
    }
}

void BankingApplication::deposit(){
    string ID;
    bool found = 0;

    cout << "Please enter your Account ID (e.g., FCAI-015)\n>>FCAI-";
    getline(cin, ID);

    for(int i = 0; i < ClientsInfo.size(); i++){

        bool accType;
        int intBlnc;


        if (ClientsInfo[i].get_acc_ID() == stoi(ID)) {
            found = true;

            if (ClientsInfo[i].get_type() == 1) {
                accType = 1;
            } else {
                accType = 0;
            }
        }



        if(accType){

            while(true){
                int money;
                cout<<"Please enter the amount you wish to deposit:  "<<endl;
                cin>>money;
                if( money > 0 ){
                    ClientsInfo[i].deposit(money);
                    cout<<"Process completed successfully."<<endl;
                    break;
                }else{
                    cout<<"Please enter an amount greater than zero."<<endl;
                }
            }

        }

        else{


            while(true){
                int money;
                cout<<"Please enter the amount you wish to deposit:  "<<endl;
                cin>>money;
                if( money > 100 ){
                    ClientsInfo[i].deposit(money);
                    cout<<"Process completed successfully."<<endl;
                    break;
                }else{
                    cout<<"Please enter an amount greater than 100."<<endl;
                }
            }
        }

    }
    if(!found){
        cout << "this ID not found " << endl;
    }
}

void BankingApplication::run() {

    string choice;
    while (true) {
        cout << "Welcome to FCAI Banking Application" << endl;
        cout << "1. Create a New Account" << endl;
        cout << "2. List Clients and Accounts" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. Deposit Money" << endl;
        cout << "0. exit" << endl;
        cout << endl;
        cout << "Please Enter Choice =========> ";
        getline(cin, choice);
        if (choice == "1") {
            addClient();
        } else if (choice == "2") {
            printClients();
            cout << "-------------------------------------------------------------------" << endl;
        } else if (choice == "3") {
            withdraw();
            cout << "-------------------------------------------------------------------" << endl;
        } else if (choice == "4") {
            deposit();
            cout << "-------------------------------------------------------------------" << endl;
        } else if (choice == "0") {
            _Exit(0);
        } else {
            cout << "Wrong input, plz choose from list" << endl;
            cout << "-------------------------------------------------------------------" << endl;
        }

    }

}