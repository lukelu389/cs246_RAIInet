//===================================================
// Owner: Minghao Chen
// Purpose: impl file for player, abilityfactory 
// and ability classes. Refer to header files
// ==================================================
module graphicsdisplay;

import <memory>;
import <sstream>;
import <string>;
import <vector>;
import display;
import xwindow;
import link;
import cell;
import board;
import core;

const int CellSize = 50;
const int PanelHeight = 100;
const int Width = 400;
const int Height = PanelHeight + 8 * CellSize + PanelHeight;

int labelColour(const std::string &label){
    if(label[0] == 'D') return Xwindow::Green;
    if(label[0] == 'V') return Xwindow::Red;
    return Xwindow::Black;
}

int squareColour(const Cell &cell, int viewer){
    if(cell.link()) return labelColour(linkLabel(*cell.link(), viewer));
    if(cell.firewallOwner() != 0) return Xwindow::Gold;
    if(cell.isServerPort()) return Xwindow::Blue;
    return Xwindow::LightGray;
}

std::string squareKey(const Cell &cell, int viewer){
    std::ostringstream oss;
    oss<<cellSymbol(cell)<<squareColour(cell, viewer);
    return oss.str();
}

GraphicsDisplay::GraphicsDisplay(const GameAccess &game, int viewer): Display{game, viewer}{}

void GraphicsDisplay::open(){win = std::make_unique<Xwindow>(Width, Height);}

void GraphicsDisplay::setViewer(int player){Display::setViewer(player);}

std::string GraphicsDisplay::headerKey(const Player &p) const{
    std::ostringstream oss;
    oss<<p.id()<<"|"<<downloadLine(p)<<"|"<<p.unusedAbilities();
    for(int i = 0; i< p.linkCount(); ++i){
        char name = p.firstLetter()+i;
        oss<<"|"<<linkLabel(p.link(name), viewer_);
    }
    return oss.str();
}

void GraphicsDisplay::drawHeader(const Player &p, int top){
    win->fillRectangle(0, top, Width, PanelHeight, Xwindow::White);
    std::ostringstream title;
    title<<"Player"<<p.id()<<":";
    win->drawString(10, top+18, title.str());
    win->drawString(10, top+36, downloadLine(p));
    std::ostringstream abilities;
    abilities<<"Abilities: "<<p.unusedAbilities();
    win->drawString(10, top+54, abilities.str());
    for(int i = 0; i < p.linkCount(); ++i){
        char name = p.firstLetter()+i;
        std::string label = linkLabel(p.link(name), viewer_);
        std::ostringstream text;
        text<<name<<": "<<label;
        int x = 10 + (i % 4) * 95;
        int y = top + 76 + (i/4) * 18;
        win->drawString(x, y, text.str(), labelColour(label));
    }
}

void GraphicsDisplay::drawCell(int r, int c, const Cell &cell){
    int x = c * CellSize;
    int y = PanelHeight +r* CellSize;
    win->fillRectangle(x, y, CellSize, CellSize, Xwindow::White);
    win->fillRectangle(x+1, y+1, CellSize-2, CellSize-2, squareColour(cell, viewer_));
    char symbol = cellSymbol(cell);
    if(symbol != '.'){
        std::string text;
        text += symbol;
        win->drawString(x+CellSize/2-3, y+CellSize/2+4, text, Xwindow::White);
    }
}

void GraphicsDisplay::notify(){
    if(!win) return;
    const Board &b = game.board();
    if(!drawnOnce){
        win->fillRectangle(0, 0, Width, Height, Xwindow::White);
        for(int i = 0; i<Board::size * Board::size; ++i){cellCache.emplace_back("");}
        headerCache.emplace_back("");
        headerCache.emplace_back("");
        drawnOnce = true;
    }
    for(int id=1; id<=2; ++id){
        const Player &p = game.player(id);
        std::string key = headerKey(p);
        if(key != headerCache[id-1]){
            drawHeader(p, id==1?0:PanelHeight+Board::size*CellSize);
            headerCache[id-1] = key;
        }
    }

    for(int r = 0; r<Board::size; ++r){
        for(int c = 0; c<Board::size; ++c){
            const Cell &cell = b.cellAt(r, c);
            std::string key = squareKey(cell, viewer_);
            if(key != cellCache[r*Board::size+c]){
                drawCell(r, c, cell);
                cellCache[r*Board::size+c] = key;
            }
        }
    }
    win->flush();
}
