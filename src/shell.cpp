#include "shell.h"
#include "input.h"
#include "parser.h"
#include "executor.h"
#include "builtins.h"
#include <csignal>
#include <unistd.h>
#include <limits.h>
#include <iostream>

using namespace std;

namespace msh {

void Shell::printPrompt() const {

    char buffer[PATH_MAX];

    if (getcwd(buffer, sizeof(buffer)) != nullptr) {

        string fullPath(buffer);

        // Extract last directory name
        size_t pos = fullPath.find_last_of('/');

        string dirName;

        if (pos != string::npos && pos + 1 < fullPath.length()) {
            dirName = fullPath.substr(pos + 1);
        } else {
            dirName = "/";
        }

        cout << "msh/" << dirName << "> ";
    }
    else {
        cout << "msh > ";
    }
}

bool Shell::shouldExit(const string& input) const {
    return input == "exit";
}

void Shell::run() {
    signal(SIGINT, SIG_IGN);

    Parser parser;
    Executor executor;
    Builtins builtins;  
    while (true) {
        printPrompt();

        string input = readInput();

        if (shouldExit(input)) {
            cout << "Exiting msh..." << endl;
            break;
        }

        vector<string> tokens = parser.parse(input);
        if (builtins.handle(tokens)) {
            continue;
        }
        executor.execute(tokens);

    }
}

}