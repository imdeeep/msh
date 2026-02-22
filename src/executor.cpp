#include "executor.h"
#include <iostream>
#include <csignal>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

using namespace std;

namespace msh {

void Executor::execute(const vector<string>& tokens) const {
    if (tokens.empty()) return;

    // Split commands by pipe
    vector<vector<string>> commands;
    vector<string> current;

    for (const auto& token : tokens) {
        if (token == "|") {
            commands.push_back(current);
            current.clear();
        } else {
            current.push_back(token);
        }
    }
    commands.push_back(current);

    // If only one command, fallback to simple execution
    if (commands.size() == 1) {
        vector<char*> args;
        for (const auto& token : commands[0]) {
            args.push_back(const_cast<char*>(token.c_str()));
        }
        args.push_back(nullptr);

        pid_t pid = fork();
        if (pid == 0) {
            signal(SIGINT, SIG_DFL);
            execvp(args[0], args.data());
            perror("Execution failed");
            exit(1);
        } else {
            waitpid(pid, nullptr, 0);
        }
        return;
    }

    int numCommands = commands.size();
    int prevPipe[2];

    for (int i = 0; i < numCommands; ++i) {

        int pipefd[2];

        if (i < numCommands - 1) {
            pipe(pipefd);
        }

        pid_t pid = fork();

        if (pid == 0) {
            // Child
            signal(SIGINT, SIG_DFL);

            if (i > 0) {
                dup2(prevPipe[0], STDIN_FILENO);
                close(prevPipe[0]);
                close(prevPipe[1]);
            }

            if (i < numCommands - 1) {
                close(pipefd[0]);
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[1]);
            }

            vector<char*> args;
            for (const auto& token : commands[i]) {
                args.push_back(const_cast<char*>(token.c_str()));
            }
            args.push_back(nullptr);

            execvp(args[0], args.data());
            perror("Execution failed");
            exit(1);
        }
        else {
            // Parent
            if (i > 0) {
                close(prevPipe[0]);
                close(prevPipe[1]);
            }

            if (i < numCommands - 1) {
                prevPipe[0] = pipefd[0];
                prevPipe[1] = pipefd[1];
            }
        }
    }

    // Wait for all children
    for (int i = 0; i < numCommands; ++i) {
        wait(nullptr);
    }
}

}
