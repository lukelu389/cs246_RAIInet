export module Board;
import <optional>;
import <string>;
import <utility>;
import <vector>;
import Types;
import Cell;
import Link;
import Subject;

// what happened after a move or a swap
export enum class Outcome { Illegal, Moved, Battle, Downloaded };

// a link that got downloaded and the player who gets it
export struct Download {
    Link *link;
    int downloader;
};

export struct MoveResult {
    Outcome outcome = Outcome::Illegal;
    std::vector<Download> downloads;
    Link *winner = nullptr;
    Link *loser = nullptr;
    std::string reason;
};

// the 8x8 board, it follows the movement rules but does not own the links
export class Board : public Subject {

    std::vector<Cell> cells;

    static bool onBoard(int r, int c);
    std::optional<std::pair<int, int>> locate(const Link &l) const;
    bool hitFirewall(Link &l, const Cell &c);

    public:
        static constexpr int size = 8;
        Board();
        Cell &cellAt(int r, int c);
        const Cell &cellAt(int r, int c) const;

        // puts a link on its starting square using its id letter
        void placeStart(Link &l);
        MoveResult move(Link &l, Direction d);

        // higher strength wins, tie goes to the attacker
        Link &battle(Link &attacker, Link &defender);
        bool placeFirewall(int r, int c, int owner);
        MoveResult swap(Link &a, Link &b);

        // takes a downloaded link off the board
        void removeLink(Link &l);
};
