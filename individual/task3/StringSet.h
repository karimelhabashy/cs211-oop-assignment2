#ifndef STRINGSET_H
#define STRINGSET_H


#include <bits/stdc++.h>
using namespace std;

class StringSet
{
private:
    vector<string> Set;
public:
    StringSet(){}
    StringSet(string name , fstream &file);
    StringSet(string s);
    void add(string s);
    void Remove(string s);
    void Clear();
    int Size();
    void print();
    vector<string> getSet(){
        return Set;
    }
    void setSet(vector<string> s){
        for(int i = 0; i < s.size(); i++){
            Set.push_back(s[i]);
        }

    }

    StringSet& operator= (StringSet set2);
    StringSet operator+ (StringSet set2);
    StringSet operator* (StringSet set2);
    void ComputeSimilarity(StringSet set2);
};

#endif //STRINGSET_H









