module Cell;

Cell::Cell(int row, int col) : theRow{row}, theCol{col} {}

int Cell::row() const {
    return theRow;
}

int Cell::col() const {
    return theCol;
}

Link *Cell::link() const {
    return occupant;
}

void Cell::setLink(Link *l) {
    occupant = l;
}

bool Cell::isServerPort() const {
    return port != 0;
}

int Cell::portOwner() const {
    return port;
}

void Cell::setPortOwner(int owner) {
    port = owner;
}

int Cell::firewallOwner() const {
    return firewall;
}

void Cell::setFirewall(int owner) {
    firewall = owner;
}
