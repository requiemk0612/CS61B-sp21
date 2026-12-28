#include <iostream>
#include <vector>
#include <map>
#include <utility>
#include <string>
#include <initializer_list>
#include "disjoint_set.h"
using namespace std;

int main() {
    disjoint_set<string> myDS {"apple", "banana", "orange", "grape", 
        "lemon", "peach", "cherry", "mango", "melon", 
        "berry", "olive", "pear"};

    cout << myDS.isConnected("apple", "banana") << endl;
    
    myDS.connect("apple", "banana");

    cout << myDS.isConnected("apple", "banana") << endl << myDS.isConnected("orange", "banana") << endl;

    myDS.connect("apple", "orange");

    cout << myDS.isConnected("orange", "banana") << endl;
}

