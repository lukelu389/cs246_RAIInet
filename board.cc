export module board;
import <string>;
import <vector>;
import cell;
import link;
import subject;

// a link that got downloaded and the player who gets it
export struct DownloadEvent {
    Link *link;
    int downloader;
};

//what happened after a move or a swap
export struct MoveResult {
    static const int Illegal = 0, Moved = 1, Battle = 2, Downloaded =3;
    int outcome = Illegal;
    std::vector<DownloadEvent> downloads;
    Link *winner = nullptr;
    Link *loser = nullptr;
    std::string reason;
};

// the 8x8 board, it follows the movement rules but does not own the links
export class Board : public Subject {

    std::vector<Cell> cells;

    static bool onBoard(int r, int c);
    bool locate(const Link &l, int &r, int &c) const;
    bool hitFirewall(Link &l, const Cell &c);

    public:
        static const int size = 8;
        Board();
        Cell &cellAt(int r, int c);
        const Cell &cellAt(int r, int c) const;

        // puts a link on its starting square using its id letter
        void placeStart(Link &l);
        MoveResult move(Link &l, const std::string &dir);

        // higher strength wins, tie goes to the attacker
        Link &battle(Link &attacker, Link &defender);
        bool placeFirewall(int r, int c, int owner);
        MoveResult swap(Link &a, Link &b);

        // takes a downloaded link off the board
        void removeLink(Link &l);
};
