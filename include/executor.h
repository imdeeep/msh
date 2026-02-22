#ifndef MSH_EXECUTOR_H
#define MSH_EXECUTOR_H

#include <vector>
#include <string>

namespace msh {

class Executor {
public:
    void execute(const std::vector<std::string>& tokens) const;
};

}

#endif