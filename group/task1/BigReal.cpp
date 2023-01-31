#include <iostream>
#include "BigRealFunctions.h"
using namespace std;
int main() {
    string y = "97549.7", z = "985645.556";
    BigReal x (y), t(z);
    BigReal k = x+t;
    cout << k;
    return 0;
}
