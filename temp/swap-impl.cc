module exchange;
import <string>;
import <vector>;
import board;
import link

bool Exchange::apply(GameAccess &g, const std::vector<std::string> &args) {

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

    if (Link::ownerOfId(id1) != g.currentPlayer() || Link::ownerOfId(id) != g.currentPlayer()) {
        return false;
    }

    Link &a = g.currentPlayer ==1? g.player1().link(id1):g.player2().link(id1);
    Link &b = g.currentPlayer ==1? g.player1().link(id2):g.player2().link(id2);
    MoveResult res = g.board().swap(a, b);

    if (res.outcome == MoveResult::Illegal) {
        return false;
    }

    // a firewall can download a virus after the swap
    for (const DownloadEvent &d : res.downloads) {
        if (d.downloader == me.id()) {
            g.player1().download(*d.link);
        }
        else {
            g.player2().download(*d.link);
        }
    }
    
    return true;
}

std::string Exchange::name() const {
    return "Exchange";
}
