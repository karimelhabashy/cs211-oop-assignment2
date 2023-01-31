#include "BigRealFunctions.h"
#include "BigDecimalIntClass.h"
#include <bits/stdc++.h>

using namespace std;

ostream& operator << (ostream& out, BigReal num){

    out << num.intNum << "." << num.fracNum;
    return out;

}

istream& operator >> (istream& input, BigReal num){
    string number;
    input >> number;
    num = BigReal(number);
    return input;
}


BigReal::BigReal(double rNumber) {
    realNumber = to_string(rNumber);
}

BigReal::BigReal(string& realNumber) {


    signN = sign();

    this -> realNumber = realNumber;
    int decimalIndex = realNumber.find('.');

    if (decimalIndex == -1){
        this -> intNum.setNumber(realNumber);
        this -> fracNum.setNumber(0);
    }
    else{

        this -> intNum.setNumber(realNumber.substr(0, decimalIndex));
        this -> fracNum.setNumber(realNumber.substr(decimalIndex+1, realNumber.length()-1));
    }
}

BigReal::BigReal(BigDecimalInt bigInteger) : intNum(bigInteger), fracNum("0"), realNumber(bigInteger.getNumber() + ".0"){}

BigReal::BigReal (const BigReal& other) : intNum(other.intNum), fracNum(other.fracNum), realNumber(other.realNumber){}

BigReal::BigReal(BigReal &&other){
    this-> intNum = other.intNum;
    this-> fracNum = other.fracNum;
    this-> realNumber = other.realNumber;
    other.realNumber = "";
    other.intNum.setNumber("0");
    other.fracNum.setNumber("0");
}

BigReal &BigReal::operator = (BigReal &other) {
    this-> intNum = other.intNum;
    this-> fracNum = other.fracNum;
    this-> realNumber = other.realNumber;
    return *this;
}

BigReal &BigReal::operator = (BigReal &&other) {
    this-> intNum.setNumber("0");
    this-> fracNum.setNumber("0");
    this-> realNumber = "";
    this-> intNum = other.intNum;
    this-> fracNum = other.fracNum;
    this-> realNumber = other.realNumber;
    return *this;
}



BigReal BigReal::operator+(BigReal& other) {

    char signNumber1, signNumber2;

    if (signN == -1){
        signNumber1 = '-';
    }
    if (other.signN == -1){
        signNumber2 = '-';
    }



    string num1 = intNum.getNumber(), num2 = other.intNum.getNumber(), frac1 = fracNum.getNumber(), frac2 = other.fracNum.getNumber();

    while(num1.length() > num2.length()){
        num2 = "0" + num2;
    }
    while(num1.length() < num2.length()) {
        num1 = "0" + num1;
    }
    while(frac1.length() > frac2.length() ) {
        frac2 = frac2 + "0";
    }
    while( frac1.length() < frac2.length() ) {
        frac1 = frac1 + "0";
    }

    intNum.setNumber(signNumber1 + num1);
    other.intNum.setNumber(signNumber2 + num2);
    fracNum.setNumber(signNumber1 + frac1);
    other.fracNum.setNumber(signNumber2 + frac2);

   BigDecimalInt resultInt(intNum + other.intNum);
   BigDecimalInt resultFrac(fracNum + other.fracNum);

   if (resultFrac.getNumber().length() > num1.length() && isdigit(resultFrac.getNumber()[0]))
   {
       BigDecimalInt one("1");
       resultFrac = resultInt + one;
       resultFrac.setNumber(resultFrac.getNumber().substr(1, resultFrac.getNumber().length() - 1));
   }

   string rslt = resultInt.getNumber() + "." + resultFrac.getNumber();
   BigReal result(rslt);
    return  result;

}

BigReal BigReal::operator-(BigReal& other){
    char signNumber1, signNumber2;

    if (signN == -1){
        signNumber1 = '-';
    }
    if (other.signN == -1){
        signNumber2 = '-';
    }



    string num1 = intNum.getNumber(), num2 = other.intNum.getNumber(), frac1 = fracNum.getNumber(), frac2 = other.fracNum.getNumber();

    while(num1.length() > num2.length()){
        num2 = "0" + num2;
    }
    while(num1.length() < num2.length()) {
        num1 = "0" + num1;
    }
    while(frac1.length() > frac2.length() ) {
        frac2 = frac2 + "0";
    }
    while( frac1.length() < frac2.length() ) {
        frac1 = frac1 + "0";
    }

    intNum.setNumber(signNumber1 + num1);
    other.intNum.setNumber(signNumber2 + num2);
    fracNum.setNumber(signNumber1 + frac1);
    other.fracNum.setNumber(signNumber2 + frac2);

    BigDecimalInt resultInt(intNum - other.intNum);
    BigDecimalInt resultFrac(fracNum - other.fracNum);

    if (resultFrac.getNumber().length() > num1.length() && isdigit(resultFrac.getNumber()[0]))
    {
        BigDecimalInt one("1");
        resultFrac = resultInt + one;
        resultFrac.setNumber(resultFrac.getNumber().substr(1, resultFrac.getNumber().length() - 1));
    }

    string rslt = resultInt.getNumber() + "." + resultFrac.getNumber();
    BigReal result(rslt);
    return  result;
}


bool BigReal::operator < (BigReal anotherReal) {

    if (this -> intNum < anotherReal.intNum){
        return true;
    }
    else if (this -> intNum == anotherReal.intNum && this -> fracNum < anotherReal.fracNum){
        return true;
    }
    else {
        return false;
    }
}

bool BigReal::operator > (BigReal anotherReal) {

    if (this -> intNum > anotherReal.intNum){
        return true;
    }
    else if (this -> intNum == anotherReal.intNum && this -> fracNum > anotherReal.fracNum){
        return true;
    }
    else {
        return false;
    }
}

bool BigReal::operator == (BigReal anotherReal) {

    if (this -> intNum == anotherReal.intNum && this -> fracNum == anotherReal.fracNum){
        return true;
    }
    else{
        return false;
    }
}

int BigReal::size() {
    return realNumber.size();
}

int BigReal::sign() {
    if (realNumber[0] == '-'){

        realNumber.erase(0, 1);
        return -1;
    }
    else{
        if (realNumber[0] == '+'){
            realNumber.erase(0, 1);
        }
        return 1;
    }
}

