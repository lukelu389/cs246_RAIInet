//==================================================================================
// Owner: Minghao Chen
// Purpose: header file for CommandInterpreter class,
// maps command names to handlers, so renaming or adding commands touches one place.
// =================================================================================

export module commandinterpreter;

import <iostream>;
import <sstream>;
import <map>;
import <vector>;

using namespace std;

export class CommandInterpreter {
    // the mapping of strings to commands, args changed to void(*)(vector<string>)
    map<string, void(*)(vector<string>)> commands;
    bool execute(string line);
    void addCommand(string name, void(*h)(vector<string>));
    ~CommandInterpreter();
};
