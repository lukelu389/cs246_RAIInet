module Quarantine;
import <string>;
import <vector>;
import Link;
import Player;

bool Quarantine::apply(GameAccess &g, const std::vector<std::string> &args) {

    if (args.size() != 1 || args[0].size() != 1) {
        return false;
    }
    char id = args[0][0];

    // has to be one of the opponents links
    Player &opp = g.opponent();
    if (Link::ownerOfId(id) != opp.id()) {
        return false;
    }

    Link &target = opp.link(id);
    if (target.isDownloaded()) {
        return false;
    }

    target.freeze(2);
    return true;
}

std::string Quarantine::name() const {
    return "Quarantine";
}
