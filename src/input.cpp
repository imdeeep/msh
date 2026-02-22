#include "input.h"
#include <iostream>

using namespace std;

namespace msh {

string readInput() {
    string input;
    getline(cin, input);
    return input;
}

}