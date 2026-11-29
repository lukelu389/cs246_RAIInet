export module commandinterpreter;

import <iostream>;
import <sstream>;
import <map>;

using namespace std;

export class CommandInterpreter {
    // the mapping of strings to commands
    map<string, void(*)(string)> commands; // argument of the functions tbd
    bool execute(string line);
    void addCommand(string name, void(*)(string) h);
    ~CommandInterpreter();
};
