module quarantine;
import <string>;
import <vector>;
import link;

bool Quarantine::apply(GameAccess &g, const std::vector<std::string> &args) {

    if (args.size() != 1 || args[0].size() != 1) {
        return false;
    }
    char id = args[0][0];

    // has to be one of the opponents links
    int owner = Link::ownerOfId(id);
    if(owner==0 || owner ==g.currentPlayer()){
        return false;
    }

    Link &target = owner == 1?g.player1().link(id):g.player2().link(id);
    if (target.isDownloaded()) {
        return false;
    }

    target.freeze(2);
    return true;
}

std::string Quarantine::name() const {
    return "Quarantine";
}
