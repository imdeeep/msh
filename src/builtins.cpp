#include "builtins.h"
#include <iostream>
#include <unistd.h>
#include <limits.h>

using namespace std;

namespace msh {

bool Builtins::handle(const vector<string>& tokens) const {
    if (tokens.empty()) {
        return false;
    }

    const string& command = tokens[0];

    if (command == "cd") {
        changeDirectory(tokens);
        return true;
    }

    if (command == "pwd") {
        printWorkingDirectory();
        return true;
    }

    if (command == "help") {
        printHelp();
        return true;
    }

    

    return false;
}

void Builtins::changeDirectory(const vector<string>& tokens) const {
    const char* path = nullptr;

    if (tokens.size() < 2) {
        path = getenv("HOME");
    } else {
        path = tokens[1].c_str();
    }

    if (chdir(path) != 0) {
        perror("cd failed");
    }
}

void Builtins::printWorkingDirectory() const {
    char buffer[PATH_MAX];

    if (getcwd(buffer, sizeof(buffer)) != nullptr) {
        cout << buffer << endl;
    } else {
        perror("pwd failed");
    }
}

void Builtins::printHelp() const {
    cout << "msh built-in commands:\n";
    cout << "cd [dir]   Change directory\n";
    cout << "pwd        Print current directory\n";
    cout << "help       Show this help\n";
    cout << "exit       Exit shell\n";
}

}