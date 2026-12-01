//==================================================================================
// Owner: Minghao Chen
// Purpose: impl file for CommandInterpreter class, refer to the header file
// =================================================================================

module commandinterpreter;

import <iostream>;
import <sstream>;
import <map>;
import <vector>;

using namespace std;

// argument should be a whole line of user input
bool CommandInterpreter::execute(string line) {
    sstream ss{line};
    string command_word;
    string arg;
    vector<string> args;
    ss >> command_word;
    while (ss >> arg) {
        args.push_back(arg);
    }
    try {
        commands.at(command_word)(args);
    } catch (out_of_range &oore) {
        // default error message
        cout << "Invalid command. " << oore.what() << endl;
        return false;
    }
    return true;
}

void CommandInterpreter::addCommand(string name, void(*h)(vector<string>)) {
    commands.insert({name, h});
}

CommandInterpreter::~CommandInterpreter() {}
