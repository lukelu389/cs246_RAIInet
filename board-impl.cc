module Board;
import <optional>;
import <stdexcept>;
import <string>;
import <utility>;
import <vector>;

static MoveResult illegalMove(const std::string &why) {
    MoveResult res;
    res.outcome = MoveResult::Illegal;
    res.reason = why;
    return res;
}

Board::Board() {

    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            cells.emplace_back(r, c);
        }
    }

    // server ports are the middle two squares of the first and last row
    cellAt(0, 3).setPortOwner(1);
    cellAt(0, 4).setPortOwner(1);
    cellAt(size - 1, 3).setPortOwner(2);
    cellAt(size - 1, 4).setPortOwner(2);
}

bool Board::onBoard(int r, int c) {
    return r >= 0 && r < size && c >= 0 && c < size;
}

Cell &Board::cellAt(int r, int c) {

    if (!onBoard(r, c)) {
        throw std::out_of_range("square is off the board");
    }

    return cells[r * size + c];
}

const Cell &Board::cellAt(int r, int c) const {

    if (!onBoard(r, c)) {
        throw std::out_of_range("square is off the board");
    }

    return cells[r * size + c];
}

//find which square a link is standing on
std::optional<std::pair<int, int>> Board::locate(const Link &l) const {

    for (const Cell &cell : cells) {

        if (cell.link() == &l) {
            return std::make_pair(cell.row(), cell.col());
        }
    }
    return std::nullopt;
}

void Board::placeStart(Link &l) {

    int owner = Link::ownerOfId(l.id());
    if (owner == 0 || owner != l.owner()) {
        throw std::invalid_argument("link id does not match its owner");
    }

    int col;
    if (owner == 1) {
        col = l.id() - 'a';
    } else {
        col = l.id() - 'A';
    }

    // the two links that would be on the server ports go one row in
    bool inner = (col == 3 || col == 4);
    int row;
    if (owner == 1) {
        row = inner ? 1 : 0;
    }
    else {
        row = inner ? size - 2 : size - 1;
    }

    Cell &cell = cellAt(row, col);
    if (cell.link() != nullptr) {
        throw std::invalid_argument("starting square is already taken");
    }

    cell.setLink(&l);

}

Link &Board::battle(Link &attacker, Link &defender) {

    attacker.reveal();
    defender.reveal();

    if (attacker.strength() >= defender.strength()) {
        return attacker;
    }
    return defender;
}

bool Board::placeFirewall(int r, int c, int owner) {

    if (owner < 1 || owner > 2 || !onBoard(r, c)) {
        return false;
    }

    Cell &cell = cellAt(r, c);
    if (cell.isServerPort() || cell.link() != nullptr || cell.firewallOwner() != 0) {
        return false;
    }

    cell.setFirewall(owner);
    return true;
}

void Board::removeLink(Link &l) {

    auto pos = locate(l);
    if (pos) {
        cellAt(pos->first, pos->second).setLink(nullptr);
    }
    l.markDownloaded();
}

// opponent firewall reveals the link  a virus gets downloaded by its owner
bool Board::hitFirewall(Link &l, const Cell &c) {

    int fw = c.firewallOwner();
    if (fw == 0 || fw == l.owner()) {
        return false;
    }

    l.reveal();
    if (l.type() == LinkType::Virus) {
        removeLink(l);
        return true;
    }
    return false;
}

MoveResult Board::move(Link &l, Direction d) {

    if (l.isDownloaded()) {
        return illegalMove("that link was already downloaded");
    }
    if (l.isFrozen()) {
        return illegalMove("that link is quarantined and cannot move");
    }
    auto pos = locate(l);
    if (!pos) {
        return illegalMove("that link is not on the board");
    }

    int dr = 0;
    int dc = 0;
    if (d == Direction::Up) {
        dr = -1;
    }
    else if (d == Direction::Down) {
        dr = 1;
    }
    else if (d == Direction::Left) {
        dc = -1;
    }
    else {
        dc = 1;
    }

    // boosted links move 2 squares
    int r = pos->first + dr * l.stepSize();
    int c = pos->second + dc * l.stepSize();
    int owner = l.owner();

    MoveResult res;
    if (c < 0 || c >= size) {
        return illegalMove("cannot move off the side of the board");
    }

    // leaving through the opponent's edge downloads the link for its owner
    bool farEdge = (owner == 1 && r >= size) || (owner == 2 && r < 0);
    if (farEdge) {
        removeLink(l);
        res.downloads.push_back({&l, owner});
        res.outcome = Outcome::Downloaded;
        return res;
    }

    if (r < 0 || r >= size) {
        return illegalMove("cannot move off your own edge");
    }

    Cell &from = cellAt(pos->first, pos->second);
    Cell &to = cellAt(r, c);

    if (to.isServerPort() && to.portOwner() == owner) {
        return illegalMove("cannot move onto your own server port");
    }
    if (to.link() != nullptr && to.link()->owner() == owner) {
        return illegalMove("cannot move onto your own link");
    }

    // opponent's server port they download the link
    if (to.isServerPort()) {
        removeLink(l);
        res.downloads.push_back({&l, to.portOwner()});
        res.outcome = Outcome::Downloaded;
        return res;
    }

    // firewall happens before any battle
    if (hitFirewall(l, to)) {
        res.downloads.push_back({&l, owner});
        res.outcome = Outcome::Downloaded;
        return res;
    }

    // battle
    Link *defender = to.link();
    if (defender != nullptr) {
        Link &winner = battle(l, *defender);
        Link &loser = (&winner == &l) ? *defender : l;
        removeLink(loser);

        if (&winner == &l) {
            from.setLink(nullptr);
            to.setLink(&l);
        }

        res.downloads.push_back({&loser, winner.owner()});
        res.winner = &winner;
        res.loser = &loser;
        res.outcome = Outcome::Battle;
        return res;
    }

    // normal move
    from.setLink(nullptr);
    to.setLink(&l);
    res.outcome = Outcome::Moved;
    return res;
}

MoveResult Board::swap(Link &a, Link &b) {

    if (&a == &b) {
        return illegalMove("cannot swap a link with itself");
    }
    if (a.isDownloaded() || b.isDownloaded()) {
        return illegalMove("a downloaded link cannot be swapped");
    }

    auto pa = locate(a);
    auto pb = locate(b);
    if (!pa || !pb) {
        return illegalMove("both links must be on the board");
    }

    Cell &ca = cellAt(pa->first, pa->second);
    Cell &cb = cellAt(pb->first, pb->second);
    if (ca.isServerPort() || cb.isServerPort()) {
        return illegalMove("cannot swap onto a server port");
    }

    // everything is checked so the swap cant fail half way
    ca.setLink(&b);
    cb.setLink(&a);

    MoveResult res;
    if (hitFirewall(a, cb)) {
        res.downloads.push_back({&a, a.owner()});
    }
    if (hitFirewall(b, ca)) {
        res.downloads.push_back({&b, b.owner()});
    }

    if (res.downloads.empty()) {
        res.outcome = Outcome::Moved;
    }
    else {
        res.outcome = Outcome::Downloaded;
    }
    return res;
}
