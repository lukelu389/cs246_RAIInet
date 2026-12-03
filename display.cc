//===========================================
// Owner: Xiao Lu
// Purpose: Shared base for every view of the game, plus the visibility
// helpers both displays use, so the "what can this viewer see" rule lives once.
//===========================================


export module display;
import <string>;
import observer;
import link;
import cell;
import core;

export class Display: public Observer{
    protected:
        const GameAccess &game;
        int viewer_;
    public:
        Display(const GameAccess &game, int viewer);
        virtual ~Display();
        virtual void setViewer(int player);
        int viewer() const;
};

Display::~Display(){}

export std::string linkLabel(const Link &l, int viewer);

export char cellSymbol(const Cell &c);

export std::string downloadLine(const Player &p);

