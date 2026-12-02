//===================================================
// Owner: Minghao Chen
// Purpose: impl file for player, abilityfactory 
// and ability classes. Refer to header files
// ==================================================

module core;


import <string>;
import <vector>;
import <memory>;
import <utility>
import link;


using namespace std;


// Assert id is either 1 or 2
Player::Player(int id, const vector<pair<char, int>> &placement, const string &abilityLetters, const AbilityFactory &factory): id_{id}{
    char name = firstLetter();
    for(auto &p: placement){
        links.emplace_back(make_unique<Link>(name, id, p.first, p.second));
        ++name;
    }
    for(char c: abilityLetters){abilities.emplace_back(factory.create(c));}
}

int Player::id() {return id_;}

char Player::firstLetter() const{
    if(id_ ==1) return "a";
    return "A"
}

int Player::linkCount() const{return link.size();}

bool Player::owns(char c) const{return c >= firstLetter() && c < firstLetter() + linkCount;}

Link &Player::link(char c) {return *links.at(c - firstLetter());}

Ability &Player::ability(int n) const{return *abilities.at(n-1);}

void Player::download(Link &l) {
    if (l.type() == "D") {
        data_downloaded++;
    } else {
        virus_downloaded++;
    }
}

int Player::dataCount() const{return data_downloaded;}
int Player::virusCount() const{return virus_downloaded;}

int Player::unusedAbilities() {
    int num = 0;
    for (auto &ab : abilities) { // references
        if (!ab->isUsed()) {
            num++;
        }
    }
    return num;
}

Ability::Ability(string name) : Name{name}{}

string Ability::name() {return Name;}

bool Ability::isUsed() const{return used;}

// args here should not have ability name
bool Ability::use(GameAccess::GameAccess &g, vector<string> args) {
    if (used) {
        return false;
    }
    try {
        apply(g, args);
    } catch(out_of_range &oore) {
        return false;
    }
    used = true;
    return true;
}
