//===========================================
// Owner: Xiao Lu
// Purpose: Text display
//===========================================

export module textdisplay;
import <iostream>;
import display;
import core;

export class TextDisplay: public Display{
    std::ostream &out;
    void printPlayer(const Player &p) const;
    public:
        TextDisplay(const GameAccess &game, std::ostream &out, int viewer);
        ~TextDisplay();
        void notify() override;
};

TextDisplay::~TextDisplay(){}
