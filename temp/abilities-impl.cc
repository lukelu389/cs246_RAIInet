//===================================================
// Owner: Minghao Chen
// Purpose: impl file for the ability classes and the factory. Refer to player.cc
// Each apply() returns false (and the card stays unused) if the arguments are
// wrong; Ability::use() in player-impl.cc does the "used once" check.
// ==================================================

=================================================

module player;

import <memory>;
import <sstream>;
import <stdexcept>;
import <string>;
import <vector>;
import core;
import link;
import cell;
import board;
import quarantine;
import exchange;

using namespace std;

Link *linkOnBoard(Player &p, const string &s) {
    if(s.length() != 1 || !p.owns(s[0])) return nullptr;
    Link &l = p.link(s[0]);
    if(l.isDownloaded()) return nullptr;
    return &l;
}

bool readInt(const string &s, int &n){
    istringstream iss{s};
    char extra;
    return (iss>>n) && !(iss>>extra);
}

bool LinkBoost::apply(GameAccess &g, const vector<string> &args) {
    if(args.size() != 1) return false;
    Link *l ;
    if(g.currentPlayer()==1) l=linkOnBoard(g.player1(), args[0]);
    else l =linkOnBoard(g.player2(), args[0]);
    if(!l ||l->stepSize() ==2) return false; //if already boosted
    l->boost();
    return true;
}

string LinkBoost::name() const {return "Link Boost";}

bool Firewall::apply(GameAccess &g, const vector<string> &args) {
    int r, c;
    if (args.size() != 2 || !readInt(args[0], r) || !readInt(args[1], c)) return false;
    return g.board().placeFirewall(r, c, g.currentPlayer()) ;
}

string Firewall::name() const {return "Firewall";}

bool Download::apply(GameAccess &g, const vector<string> &args) {
    if(args.size()!=1) return false;
    Link *l;
    if(g.currentPlayer()==1) l=linkOnBoard(g.player2(), args[0]);
    else l = linkOnBoard(g.player1(), args[0]);
    if(!l) return false;
    g.board().removeLink(*l);
    if(g.currentPlayer()==1) g.player1().download(*l);
    else g.player2().download(*l);
    return true;
}
string Download::name() const {return "Download";}

bool Scan::apply(GameAccess &g, const vector<string> &args) {
    if(args.size()!=1) return false;
    Link *l;
    if(g.currentPlayer()==1) l=linkOnBoard(g.player2(), args[0]);
    else l = linkOnBoard(g.player1(), args[0]);
    if(!l) return false;
    l->reveal();
    return true;
}

string Scan::name() const {return "Scan";}

bool Polarize::apply(GameAccess &g, const vector<string> &args) {
    if(args.size()!=1) return false;
    Link *l = linkOnBoard(g.player1(), args[0]);
    if(!l) l = linkOnBoard(g.player2(), args[0]);
    if(!l) return false;
    l->polarize();
    return true;
}

string Polarize::name() const {return "Polarize";}

bool Trace::apply(GameAccess &g, const vector<string> &args){
    int r;
    if(args.size() !=1 || !readInt(args[0], r)) return false;
    Board &b = g.board();
    if(r<0 || r>=Board::size) return false;
    for(int c = 0; c < Board::size; ++c){
        Link *l = b.cellAt(r, c).link();
        if(l && l->owner() != g.currentPlayer()) l->revealTypeTo(g.currentPlayer());
    }
    return true;
}
string Trace::name() const {return "Trace";}

bool StandardAbilityFactory::knows(char letter) const{
    string all = "LFDSPTQE";
    for(char c: all){if (c==letter) return true;}
    return false;
}

unique_ptr<Ability> StandardAbilityFactory::create(char c) const{
    if(c == 'L') return make_unique<LinkBoost>();
    if(c == 'F') return make_unique<Firewall>();
    if(c == 'D') return make_unique<Download>();
    if(c == 'S') return make_unique<Scan>();
    if(c == 'P') return make_unique<Polarize>();
    if(c == 'T') return make_unique<Trace>();
    if(c == 'Q') return make_unique<Quarantine>();
    if(c == 'E') return make_unique<Exchange>();
    throw invalid_argument{"unknown ability letter"};
}

