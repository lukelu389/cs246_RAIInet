module Swap;
import <string>;
import <vector>;
import Board;
import Link;
import Player;

bool Swap::apply(GameAccess &g, const std::vector<std::string> &args) {

    if (args.size() != 2 || args[0].size() != 1 || args[1].size() != 1) {
        return false;
    }
    char id1 = args[0][0];
    char id2 = args[1][0];

    // two different links, both mine
    Player &me = g.me();
    if (id1 == id2) {
        return false;
    }

    if (Link::ownerOfId(id1) != me.id() || Link::ownerOfId(id2) != me.id()) {
        return false;
    }

    Link &a = me.link(id1);
    Link &b = me.link(id2);
    MoveResult res = g.board().swap(a, b);

    if (res.outcome == Outcome::Illegal) {
        return false;
    }

    // a firewall can download a virus after the swap
    for (const Download &d : res.downloads) {
        if (d.downloader == me.id()) {
            me.download(*d.link);
        }
        else {
            g.opponent().download(*d.link);
        }
    }
    
    return true;
}

std::string Swap::name() const {
    return "Swap";
}
