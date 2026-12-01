//===================================================
// Owner: Minghao Chen
// Purpose: header file for player, abilityfactory 
// and ability classes. Factory & template design pattern
// ==================================================

export module player;

import <iostream>; // for debugging
import <fstream>;
import <string>;
import <vector>;
import <map>;
import <memory>;
import link;

using namespace std;

export class AbilityFactory {
    map<char, unique_ptr<Ability>> makers;
    public:
    // this call will moves the ability out.
    unique_ptr<Ability> create(char letter);
    // there is no CTOR for this class, initialization needed somewhere else
    void add(char letter, unique_ptr<Ability> maker);
    ~AbilityFactory(){}
};

export class Player {
    int ID;
    int data_downloaded;
    int virus_downloaded;
    // unique pointers for links and abilities
    vector<unique_ptr<Link>> links;
    vector<unique_ptr<Ability>> abilities;
    public:
    // ability_names are the order for the ability selections
    // LFDSP as default, AbilityFactory should be in gameplay
    Player(int id, AbilityFactory &factory, string ability_names = "LFDSP");
    int id();
    Link &link(char c);
    Ability &ability(int n);
    void download(Link &l);
    int dataCount();
    int virusCount();
    int unusedAbilities();
    ~Player(){}
};

export class Ability {
    string Name;
    bool used = false; // initialized
    // virtual function apply after use()
    virtual void apply(GameAccess &g, vector<string> args) = 0;
    public:
    Ability(string name);
    string name();
    bool isUsed();
    bool use(GameAccess &g, vector<string> args);
    ~Ability();
};

// ability classes
export class LinkBoost : public Ability {
    void apply(GameAccess &g, vector<string> args) override;
};

export class Firewall : public Ability {
    void apply(GameAccess &g, vector<string> args) override;
};

export class Download : public Ability {
    void apply(GameAccess &g, vector<string> args) override;
};

export class Scan : public Ability {
    void apply(GameAccess &g, vector<string> args) override;
};

export class Polarize : public Ability {
    void apply(GameAccess &g, vector<string> args) override;
};

// new abilities classes
