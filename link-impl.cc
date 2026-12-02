module Link;

static bool validViewer(int viewer) {
    return viewer >= 1 && viewer <= 2;
}

Link::Link(char id, int owner, LinkType type, int strength) : theId{id}, theOwner{owner}, theType{type}, theStrength{strength}, typeKnown{false, false, false}, strengthKnown{false, false, false} {}

char Link::id() const {
    return theId;
}

int Link::owner() const {
    return theOwner;
}

LinkType Link::type() const {
    return theType;
}

int Link::strength() const {
    return theStrength;
}

// you always see your own links
bool Link::typeVisibleTo(int viewer) const {
    if (viewer == theOwner) {
        return true;
    }
    return validViewer(viewer) && typeKnown[viewer];
}

bool Link::strengthVisibleTo(int viewer) const {

    if (viewer == theOwner) {
        return true;
    }
    return validViewer(viewer) && strengthKnown[viewer];
}

bool Link::isRevealed() const {

    for (int v = 1; v <= 2; ++v) {
        if (!typeVisibleTo(v) || !strengthVisibleTo(v)) {
            return false;
        }
    }
    return true;
}

// reveal to both players
void Link::reveal() {
    revealTo(1);
    revealTo(2);
}

// reveal type and strength to one player
void Link::revealTo(int viewer) {
    revealTypeTo(viewer);
    if (validViewer(viewer)) {
        strengthKnown[viewer] = true;
    }
}

// reveal only the type to one player
void Link::revealTypeTo(int viewer) {
    if (validViewer(viewer)) {
        typeKnown[viewer] = true;
    }
}

void Link::polarize() {

    if (theType == LinkType::Data) {
        theType = LinkType::Virus;
    }
    else {
        theType = LinkType::Data;
    }
}

// boost lasts until the link is downloaded
void Link::boost() {
    step = 2;
}

int Link::stepSize() const {
    return step;
}

// link cant move for the owners next few turns
void Link::freeze(int turns) {

    if (turns > 0) {
        frozenTurns = turns;
    }
    else {
        frozenTurns = 0;
    }
}

bool Link::isFrozen() const {
    return frozenTurns > 0;
}

// called when the owners turn ends
void Link::tickTurn() {

    if (frozenTurns > 0) {
        --frozenTurns;
    }
}

void Link::markDownloaded() {
    downloaded = true;
}

bool Link::isDownloaded() const {
    return downloaded;
}

int Link::ownerOfId(char c) {

    if (c >= 'a' && c <= 'h') {
        return 1;
    }
    if (c >= 'A' && c <= 'H') {
        return 2;
    }
    return 0;
}
