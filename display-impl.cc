module display;

import <sstream>;
import <string>;
import link;
import cell;
import core;

Display::Display(const GameAccess &game, int viewer): game{game}, viewer_{viewer}{}

void Display::setViewer(int player){viewer_ = player;}

int Display::viewer() const{return viewer_;}

std::string linkLabel(const Link &l, int viewer){
    bool typeKnown = l.typeVisibleTo(viewer);
    bool strengthKnown = l.strengthVisibleTo(viewer);
    std::ostringstream oss;
    if(typeKnown && strengthKnown){oss<<l.type()<<l.strength();}
    else if(typeKnown){oss<<l.type()<<"?";}
    else{oss<<"?";}
    return oss.str();
}

char cellSymbol(const Cell &c){
    if(c.link()) return c.link()->id();
    if(c.firewallOwner() == 1) return 'm';
    if(c.firewallOwner() == 2) return 'w';
    if(c.isServerPort()) return 'S';
    return '.';  
}

std::string downloadLine(const Player &p){
    std::ostringstream oss;
    oss<<"Downloaded: "<<p.dataCount()<<"D, "<<p.virusCount()<<"V";
    return oss.str();
}
