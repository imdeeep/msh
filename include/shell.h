#ifndef MSH_SHELL_H
#define MSH_SHELL_H

#include <string>

namespace msh
{
    class Shell {
      public:
        void run();

      private:
        void printPrompt() const;
        bool shouldExit(const std::string& input) const;
    };
}

#endif
