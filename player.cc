export module player;

import <iostream>; // for debugging
import <sstream>;
import <fstream>;
import <string>;
import <map>;
import <vector>;
import <memory>;
import link;

using namespace std;

export class CommandInterpreter {
    // the mapping of strings to commands
    map<string, void(*)(string)> commands; // argument of the functions tbd
    bool execute(string line);
    void addCommand(string name, void(*)(string) h);
    ~CommandInterpreter();
};

export class Player {
    int id;
    int data_downloaded;
    int virus_downloaded;
    // unique pointers for links and abilities
    vector<unique_ptr<Link>> links;
    vector<unique_ptr<Ability>> abilities; // tbd
    public:
    Player(int id, string ability_names = "");
    int id();
    Link &link(char c);
    Ability &ability(int n);
    void download(Link &l);
    int dataCount();
    int virusCount();
    int unusedAbilities();
    ~Player();
};
