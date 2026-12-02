//===========================================
// Owner: Xiao Lu
// Purpose: Draws the board in an X window and redraws only what changed.
//===========================================

export module graphicsdisplay;
import <memory>;
import <string>;
import <vector>;
import display;
import xwindow;
import cell;
import core;

export class GraphicsDisplay: public Display{
    std::unique_ptr<Xwindow> win;
    std::vector<std::string> cellCache;
    std::vector<std::string> headerCache;
    bool drawnOnce = false;
    void drawCell(int r, int c, const Cell &cell);
    void drawHeader(const Player &p, int top);
    std::string headerKey(const Player &p) const;

    public:
        GraphicsDisplay(const GameAccess &game, int viewer);
        ~GraphicsDisplay();
        void open();
        void setViewer(int player) override;
        void notify() override;
};

GraphicsDisplay::~GraphicsDisplay(){}
