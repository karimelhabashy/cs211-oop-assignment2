#ifndef GROUP_TASK_1_BIGREALFUNCTIONS_H
#define GROUP_TASK_1_BIGREALFUNCTIONS_H
#include "BigDecimalIntClass.h"
#include <bits/stdc++.h>
using namespace std;

class BigReal{
protected:
    string realNumber;
    BigDecimalInt fracNum;
    BigDecimalInt intNum;
    int signN;
public:

    BigReal (double rNumber = 0.0); // Default constructor
    BigReal (string& realNumber);
    BigReal (BigDecimalInt bigInteger);
    BigReal (const BigReal& other); // Copy constructor
    BigReal (BigReal&& other); // Move constructor
    BigReal& operator= (BigReal& other); // Assignment operator
    BigReal& operator= (BigReal&& other); // Move assignment

    BigReal operator+ (BigReal& other);
    BigReal operator- (BigReal& other);


    bool operator< (BigReal anotherReal);
    bool operator> (BigReal anotherReal);
    bool operator== (BigReal anotherReal);
    int size();
    int sign();
    friend ostream& operator << (ostream& out, BigReal num);
    friend istream& operator >> (istream& out, BigReal num);
};



#endif //GROUP_TASK_1_BIGREALFUNCTIONS_H
