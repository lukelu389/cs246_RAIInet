//==================================================================================
// Owner: Minghao Chen
// Purpose: header file for CommandInterpreter class.
// It splits one input line into a command name and its arguments. Game registers
// the command names and decides what each one does, so adding a command means one
// addCommand call plus one branch in Game.
// =================================================================================

export module commandinterpreter;

import <string>;
import <vector>;

using namespace std;

export class CommandInterpreter {
    std::vector<std::string> names;
    public:
        void addCommand(const std::string &name);
        bool parse(const std::string &line, std::string &cmd, std::vector<std::string> &args) const;
};
