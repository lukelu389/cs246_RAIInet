export module player;

import <iostream>; // for debugging
import <fstream>;
import <string>;
import <vector>;
import <memory>;
import link;

using namespace std;

export class Player {
    int ID;
    int data_downloaded;
    int virus_downloaded;
    // unique pointers for links and abilities
    vector<unique_ptr<Link>> links;
    // vector<unique_ptr<Ability>> abilities; // tbd
    public:
    Player(int id, string ability_names = "");
    int id();
    Link &link(char c);
    // Ability &ability(int n);
    void download(Link &l);
    int dataCount();
    int virusCount();
    // int unusedAbilities();
    ~Player();
};

// Ability class tbd
