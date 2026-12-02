module textdisplay;
import <iostream>;
import link;
import cell;
import display;
import board;
import core;

TextDisplay::TextDisplay(const GameAccess &game, std::ostream &out, int viewer): Display{game, viewer}, out{out}{}

void TextDisplay::printPlayer(const Player &p) const{
  out<<"Player "<<p.id()<<":"<<std::endl;
  out<<downloadLine(p)<<std::endl;
  out<<"Abilities: "<< p.unusedAbilities()<< std::endl;
  for(int i = 0; i <p.linkCount(); ++i){
    char name = p.firstLetter() + i;
    out<< name<<": "<<linkLabel(p.link(name), viewer_);
    if (i % 4 == 3 || i == p.linkCount() - 1){out<<std::endl;} 
    else{out<< ' ';}
  }
}

void TextDisplay::notify() {
  const Board &b = game.board();
  printPlayer(game.player(1));
  out << "========" << std::endl;
  for(int r = 0; r < Board::size; ++r){
    for(int c = 0; c < Board::size; ++c){out<<cellSymbol(b.cellAt(r, c));}
    out<<std::endl;
  }
  out<<"========"<<std::endl;
  printPlayer(game.player(2));
}
