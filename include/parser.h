#ifndef MSH_PARSER_H
#define MSH_PARSER_H

#include <string>
#include <vector>

namespace msh {

class Parser {
public:
    std::vector<std::string> parse(const std::string& input) const;
};

}

#endif