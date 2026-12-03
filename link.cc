export module link;

// one data or virus piece, it does not know where it is on the board
export class Link {

    char theId;
    int theOwner;
    char theType; //'D' = data, 'V' = virus
    int theStrength;
    bool typeKnown[3];
    bool strengthKnown[3];
    int step = 1;
    int frozenTurns = 0;
    bool downloaded = false;

    public:
        Link(char id, int owner, char type, int strength);
        char id() const;
        int owner() const;
        char type() const;
        int strength() const;

        // what each player is allowed to see
        bool typeVisibleTo(int viewer) const;
        bool strengthVisibleTo(int viewer) const;
        bool isRevealed() const;
        void reveal();
        void revealTo(int viewer);
        void revealTypeTo(int viewer);
        void polarize();
        void boost();
        int stepSize() const;
        void freeze(int turns);
        bool isFrozen() const;
        void tickTurn();
        void markDownloaded();
        bool isDownloaded() const;

        // a-h is player 1 -  A-H is player 2 - anything else gives 0
        static int ownerOfId(char c);
};
