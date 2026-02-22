#ifndef MSH_BUILTINS_H
#define MSH_BUILTINS_H

#include <vector>
#include <string>

namespace msh {

class Builtins {
public:
    bool handle(const std::vector<std::string>& tokens) const;

private:
    void changeDirectory(const std::vector<std::string>& tokens) const;
    void printWorkingDirectory() const;
    void printHelp() const;
};

}

#endif