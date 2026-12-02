export module Cell;

import Link;

// one square of the board, only points at the link standing on it
export class Cell {

    int theRow;
    int theCol;
    Link *occupant = nullptr;
    int port = 0;
    int firewall = 0;

    public:
        Cell(int row, int col);
        int row() const;
        int col() const;
        Link *link() const;
        void setLink(Link *l);

        // port owner is 0 if this is not a server port
        bool isServerPort() const;
        int portOwner() const;
        void setPortOwner(int owner);

        // firewall owner is 0 if there is no firewall
        int firewallOwner() const;
        void setFirewall(int owner);
};
