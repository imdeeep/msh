#include "parser.h"
#include <sstream>

using namespace std;

namespace msh {

vector<string> Parser::parse(const string& input) const {
    vector<string> tokens;
    stringstream ss(input);
    string word;

    while (ss >> word) {
        tokens.push_back(word);
    }

    return tokens;
}

}