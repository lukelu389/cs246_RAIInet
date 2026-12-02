//===================================================
// Owner: Minghao Chen
// Purpose: impl file for player, abilityfactory 
// and ability classes. Refer to header files
// ==================================================

module player;

import <iostream>; // for debugging
import <sstream>;
import <fstream>;
import <string>;
import <vector>;
import <memory>;
import link;
import game;

using namespace std;

unique_ptr<Ability> AbilityFactory::create(char letter) {
    return move(makers.at(letter));
}

void AbilityFactory::add(char letter, unique_ptr<Ability> maker) {
    makers.insert({letter, move(maker)});
}

// Assert id is either 1 or 2
Player::Player(int id, AbilityFactory &factory, string ability_names = "LFDSP") : 
    ID{id}, data_downloaded{0}, virus_downloaded{0}{
        fstream fs;
        char link_name;
        if (ID == 1) {
            fs = "link_placement_p1.txt";
            link_name = 'a';
        } else {
            fs = "link_placement_p2.txt";
            link_name = 'A';
        }
        // Links setup
        Link::LinkType t;
        int count = 0;
        while (fs >> name) {
            if (name.at(0) == 'V') {
                t = Link::LinkType::Virus;
            } else {
                t = Link::LinkType::Data;
            } 
            links.push_back(make_unique<Link>(link_name + count, ID, t, stoi(name.at(1))));
            count++;
        }
        // Abilities setup
        for (char n : ability_names) {
            abilities.emplace_back(factory.create(n));
        }
}

int Player::id() {
    return ID;
}

// Assert c is a-h for player1, A-H for player2
Link &Player::link(char c) {
    int index;
    if (id() == 1) {
        index = c - 'a';
    } else {
        index = c - 'A';
    }
    return links.at(index);
}

Ability &Player::ability(int n) {
    return abilities.at(n);
}

void Player::download(Link &l) {
    if (l.type() == Link::LinkType::Data) {
        data_downloaded++;
    } else {
        virus_downloaded++;
    }
}

int Player::dataCount() {
    return data_downloaded;
}

int Player::virusCount() {
    return virus_downloaded;
}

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

string Ability::name() {
    return Name;
}

bool Ability::isUsed() {
    return used;
}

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

void LinkBoost::apply(GameAccess &g, vector<string> args) {
    if (g.currentPlayer() == 1) { // determine which player
        // convert vector<string> to char
        g.player1.link(args.at(0)[0]).boost();
    } else {
        g.player2.link(args.at(0)[0]).boost();
    }
}

void Firewall::apply(GameAccess &g, vector<string> args) {
    g.board().placeFirewall(args.at(0)[0], args.at(1)[0], g.currentPlayer());
}

void Download::apply(GameAccess &g, vector<string> args) {
    if (g.currentPlayer() == 1) {
        g.player1.download(g.player2.link(args.at(0)[0]));
    } else {
        g.player2.download(g.player1.link(args.at(0)[0]));
    }
}

void Scan::apply(GameAccess &g, vector<string> args) {
    if (g.currentPlayer() == 1) {
        // determine the link owner
        if (args.at(0)[0] - 'A' >= 0 && args.at(0)[0] - 'A' <= 'H' - 'A') {
            g.player2.link(args.at(0)[0]).reveal();
        }
    } else {
        if (args.at(0)[0] - 'a' >= 0 && args.at(0)[0] - 'a' <= 'h' - 'a') {
            g.player1.link(args.at(0)[0]).reveal();
        }
    }
}

void Polarize::apply(GameAccess &g, vector<string> args) {
    if (args.at(0)[0] - 'A' >= 0 && args.at(0)[0] - 'A' < <= 'H' - 'A') {
        g.player2.link(args.at(0)[0]).polarize();
    } else {
        g.player1.link(args.at(0)[0]).polarize();
    }
}
