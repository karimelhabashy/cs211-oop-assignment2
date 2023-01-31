#include "StringSet.h"

#include <bits/stdc++.h>
using namespace std;

StringSet:: StringSet(string name , fstream &file)
{

    string word;

    file.open(name);
    while (file.fail()){
        cout << "The file with the name " << name << " does not exist.\nPlease re-enter file name:\n>>";
        getline(cin, name);
        file.open(name);
    }

    while(!file.eof()){
        file >> word;
        if(!count(Set.begin(),Set.end(),word)){
            for(int i = 0; i < word.length(); i++){
                word[i] = tolower(word[i]);
            }
            Set.push_back(word);
        }

    }
}

StringSet::StringSet(string s){
    add(s);
}

void StringSet:: print() {

    for(int i = 0; i < Set.size(); i++){
        cout << Set[i] << endl;
    }
}

void StringSet:: add(string s) {

    string token;
    stringstream ss(s);

    while (getline(ss, token, ' ')){

        if(!count(Set.begin(),Set.end(),token)){

            for(int i = 0; i < token.length(); i++){
                token[i] = tolower(token[i]);
            }

            Set.push_back(token);
        }
    }
}

void StringSet:: Remove(string s) {

    string token;
    stringstream ss(s);

    while (getline(ss, token, ' ')){

        for(int i = 0; i < token.length(); i++){
            token[i] = tolower(token[i]);
        }

        Set.erase(remove(Set.begin(), Set.end(), token), Set.end());
    }

}


void StringSet:: Clear() {

    Set.clear();
}

int StringSet:: Size() {

    return Set.size();
}

StringSet& StringSet:: operator = (StringSet set2) {
    Set = set2.Set;
    return *this;
}


StringSet StringSet:: operator + (StringSet set2) {

    StringSet s;
    s.setSet(Set);
    s.setSet(set2.getSet());
    return s;
}

StringSet StringSet:: operator * (StringSet set2) {

    StringSet s;
    vector<string> intersection;

    for(int i = 0; i < Set.size(); i++ ){

        for(int j = 0; j < set2.Size(); j++){

            if(Set[i] == set2.getSet()[j]){
                intersection.push_back(Set[i]);
            }
        }
    }

    s.setSet(intersection);
    return s;
}

void StringSet:: ComputeSimilarity(StringSet set2) {

    double scale;
    scale = ((*this * set2).Size())/(sqrt(Set.size())*sqrt(set2.Size()))  ;
    cout << scale;
}