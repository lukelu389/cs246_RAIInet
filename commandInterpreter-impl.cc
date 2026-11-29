module commandinterpreter;

import <iostream>;
import <sstream>;
import <map>;

using namespace std;

bool CommandInterpreter::execute(string line) {
    sstream ss{line};
    string command_word;
    string param;
    line >> command_word >> param;
    try {
        commands.at(command_word)(param);
    } catch (out_of_range &oore) {
        cout << "Invalid command. " << oore.what() << endl;
        return false;
    }
    return true;
}
void CommandInterpreter::addCommand(string name, void(*)(string) h) {
    commands.insert({name, h});
}

CommandInterpreter::~CommandInterpreter() {
    delete commands;
}
