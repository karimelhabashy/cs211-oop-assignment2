#include <bits/stdc++.h>
#include "StringSet.h"
using namespace std;

int main()
{
    fstream file;
    string FileName;
    string s,s2;

    cout << "Please enter the file name:\n>>";
    getline(cin, FileName);
    StringSet Set1(FileName , file);
    Set1.print();
    cout << endl;

    StringSet Set2("Hello There,");
    Set2.print();
    cout << endl;

    Set2.add("OOP Assignment 2");
    Set2.print();
    cout << endl;

    Set2.Remove("Student");
    Set2.add("20210503");
    Set2.print();
    cout << endl ;

    StringSet Set3 = Set1 + Set2;
    Set3.print();
    cout << endl;

    StringSet Set4("Task 3 done");
    Set4.print();
    cout << endl;

    StringSet Set5 = Set4 * Set2;
    Set5.print();

    StringSet Set6("Task 3 done ");
    Set4.ComputeSimilarity(Set6);
    cout << endl;

    Set4.ComputeSimilarity(Set3);
    cout << endl;


}