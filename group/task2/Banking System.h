#ifndef GROUP_TASK_2_BANKING_SYSTEM_H
#define GROUP_TASK_2_BANKING_SYSTEM_H
#include <bits/stdc++.h>
using namespace std;

class BankAccount {
protected:
    int acc_ID;
    int balance;
public:
    BankAccount(){}
    BankAccount(int num);
    int get_acc_ID();
    int get_balance();
    void set_acc_ID(int n);
    void set_balance(int n);
    bool withdraw(int n);
    void deposit(int n);
};

class SavingsBankAccount : public BankAccount{
protected:
    int minimumBalance = 1000;
public:
    SavingsBankAccount();
    SavingsBankAccount(int n);
    bool withdraw(int n);
    bool deposit(int n);
    int get_minimumBalance();
};

class Clients: public BankAccount{
protected:
    string name;
    string address;
    string phone;
    BankAccount account;
    int acc_type;
public:
    Clients();
    Clients(string name, string address, string phone , string balance, int type,int id);
    string getName();
    void setName(string name);
    string getAddress();
    void setAddress(string address);
    string getPhone();
    int get_type();
    void setPhone(string phone);
    BankAccount getAccount();
    void setAccount(BankAccount account);
    void view();
};

class BankingApplication{
protected:
    vector<Clients> ClientsInfo;
public:
    void run();
    void addClient();
    void printClients();
    void withdraw();
    void deposit();
    friend vector<string> spliter(string s, char delimiter);

};
#endif //GROUP_TASK_2_BANKING_SYSTEM_H
