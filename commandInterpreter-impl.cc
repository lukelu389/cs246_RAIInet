//==================================================================================
// Owner: Minghao Chen
// Purpose: impl file for CommandInterpreter class, refer to the header file
// =================================================================================

module commandinterpreter;

import <iostream>;
import <sstream>;
import <vector>;

using namespace std;

// argument should be a whole line of user input
void CommandInterpreter::addCommand(const string &name) {
    names.emplace_back(name);
}

// line is a whole line of user input
bool CommandInterpreter::parse(const string &line, string &cmd, vector<string> &args) const {
    istringstream iss{line};
    string word;
    if (!(iss >> word)) return false;  // blank line
    bool known = false;
    for (auto &n : names) {
        if (n == word) known = true;
    }
    if (!known) return false;  // Game prints "Unknown command: ..."
    cmd = word;
    args.clear();
    while (iss >> word) {
        args.emplace_back(word);
    }
    return true;
}

