module player;

import <iostream>; // for debugging
import <fstream>;
import <string>;
import <vector>;
import <memory>;
import link;

using namespace std;

// Assert id is either 1 or 2, ability_names tbd
Player::Player(int id, string ability_names = "") : 
    ID{id}, data_downloaded{0}, virus_downloaded{0}{
        if (ID == 1) {
            fstream fs = "link_placement_p1.txt";
        } else {
            fstream fs = "link_placement_p2.txt";
        }
        // Links setup
        Link::LinkType t;
        string name;
        char c;
        int strength;
        while (fs >> name) {
            name >> c >> strength;
            if (c == 'V') {
                t = Link::LinkType Virus;
            } else {
                t = Link::LinkType Data;
            }
            // depends on Link CTOR, assume its arguments: type, strength, owner 
            links.push_back(make_unique<Link>(t, strength, ID));
        }
        // Abilities setup tbd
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

// tbd
// Ability &Player::ability(int n) {}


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

// tbd
// int Player::unusedAbilities() {}

~Player() {
    delete links;
}
