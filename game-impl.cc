//===========================================
// Owner: Xiao Lu
// Purpose: turn order, commands, win/loss. Refer to game.cc
//===========================================
module game;
import <fstream>;
import <iostream>;
import <memory>;
import <sstream>;
import <stdexcept>;
import <string>;
import <vector>;
import link;
import board;
import core;
import player;
import commandinterpreter;
import display;
import textdisplay;
import graphicsdisplay;

Game::Game(const GameConfig &cfg, std::ostream &out)
    : out{out}, textdisplay{*this, out, 1}, graphicsdisplay{*this, 1} {
  players.emplace_back(std::make_unique<Player>(1, cfg.links1, cfg.abilities1, factory));
  players.emplace_back(std::make_unique<Player>(2, cfg.links2, cfg.abilities2, factory));
  for (auto &p : players) {
    for (int i = 0; i < p->linkCount(); ++i) board_.placeStart(p->link(p->firstLetter() + i));
  }
  registerCommands();

  displays.emplace_back(&textdisplay);
  if (cfg.graphics) {
    try {
      graphicsdisplay.open();
      displays.emplace_back(&graphicsdisplay);
    } catch (std::runtime_error &e) {
      std::cerr << "Graphics unavailable (" << e.what() << "); using text only." << std::endl;
    }
  }
  for (Display *d : displays) board_.attach(d);
}

void Game::registerCommands() {
  commands.addCommand("move");
  commands.addCommand("abilities");
  commands.addCommand("ability");
  commands.addCommand("board");
  commands.addCommand("sequence");
  commands.addCommand("quit");
}

void Game::run(std::istream &in) {
  refresh();
  std::string line;
  while (!finished() && std::getline(in, line)) runLine(line);
}

void Game::runLine(const std::string &line) {
  std::istringstream iss{line};
  std::string first;
  if (!(iss >> first)) return;  // blank line
  std::string cmd;
  std::vector<std::string> args;
  if (!commands.parse(line, cmd, args)) {
    out << "Unknown command: " << first << std::endl;
    return;
  }
  runCommand(cmd, args);
}

void Game::runCommand(const std::string &cmd, const std::vector<std::string> &args) {
  if (cmd == "move") {
    if (args.size() != 2 || args[0].length() != 1) {
      out << "Usage: move <link> <up|down|left|right>" << std::endl;
      return;
    }
    moveLink(args[0][0], args[1]);
  } else if (cmd == "abilities") {
    listAbilities();
  } else if (cmd == "ability") {
    int n = 0;
    if (args.empty() || !(std::istringstream{args[0]} >> n)) {
      out << "Usage: ability <N> [arguments]" << std::endl;
      return;
    }
    std::vector<std::string> rest;  // everything after <N>
    bool skippedN = false;
    for (auto &a : args) {
      if (skippedN) rest.emplace_back(a);
      skippedN = true;
    }
    useAbility(n, rest);
  } else if (cmd == "board") {
    textdisplay.notify();
  } else if (cmd == "sequence") {
    if (args.size() != 1) {
      out << "Usage: sequence <file>" << std::endl;
      return;
    }
    if (sequenceDepth >= 10) {
      out << "Sequence files are nested too deeply." << std::endl;
      return;
    }
    std::ifstream file{args[0]};
    if (!file) {
      out << "Cannot open " << args[0] << std::endl;
      return;
    }
    ++sequenceDepth;
    std::string line;
    while (!finished() && std::getline(file, line)) runLine(line);
    --sequenceDepth;
  } else if (cmd == "quit") {
    quitting = true;
  }
}

void Game::moveLink(char id, const std::string &dir) {
  Player &p = current == 1 ? player1() : player2();
  if (!p.owns(id)) {
    out << "You do not control link " << id << "." << std::endl;
    return;
  }
  Link &l = p.link(id);
  if (l.isDownloaded()) {
    out << "Link " << id << " has already been downloaded." << std::endl;
    return;
  }
  if (l.isFrozen()) {
    out << "Link " << id << " is quarantined and cannot move." << std::endl;
    return;
  }
  MoveResult res = board_.move(l, dir);
  if (res.outcome == MoveResult::Illegal) {
    out << "Invalid move." << std::endl;
    return;
  }
  // Board says who downloads what (battle loser, server port, firewall virus, far edge).
  for (auto &d : res.downloads) players[d.downloader - 1]->download(*d.link);
  // End of this player's turn: count down their quarantined links.
  for (int i = 0; i < p.linkCount(); ++i) {
    char name = p.firstLetter() + i;
    p.link(name).tickTurn();
  }
  checkWinner();
  if (!finished()) switchTurn();
  refresh();
  if (winner_ != 0) out << "Player " << winner_ << " wins!" << std::endl;
}

void Game::useAbility(int n, const std::vector<std::string> &args) {
  Player &p = current == 1 ? player1() : player2();
  if (n < 1 || n > p.abilityCount()) {
    out << "No ability " << n << "." << std::endl;
    return;
  }
  if (abilitiesUsedThisTurn) {
    out << "You have already used an ability this turn." << std::endl;
    return;
  }
  Ability &a = p.ability(n);
  if (a.isUsed()) {
    out << "Ability " << n << " (" << a.name() << ") has already been used." << std::endl;
    return;
  }
  if (!a.use(*this, args)) {
    out << a.name() << " could not be used with those arguments." << std::endl;
    return;
  }
  abilitiesUsedThisTurn = true;
  checkWinner();
  if (winner_ != 0) {
    refresh();
    out << "Player " << winner_ << " wins!" << std::endl;
    return;
  }
  // Text is only printed on moves and "board"; the window always shows the latest state.
  for (Display *d : displays) {
    if (d != &textdisplay) d->notify();
  }
}

void Game::listAbilities() const {
  const Player &p = *players[current - 1];
  for (int i = 1; i <= p.abilityCount(); ++i) {
    const Ability &a = p.ability(i);
    out << i << ": " << a.name();
    if (a.isUsed()) out << " (used)";
    out << std::endl;
  }
}

void Game::switchTurn() {
  current = 3 - current;
  abilitiesUsedThisTurn = false;
  for (Display *d : displays) d->setViewer(current);
}

void Game::checkWinner() {
  for (int id = 1; id <= 2 && winner_ == 0; ++id) {
    const Player &p = *players[id - 1];
    if (p.dataCount() >= 4) winner_ = id;
    else if (p.virusCount() >= 4) winner_ = 3 - id;
  }
}

void Game::refresh() { board_.notifyObservers(); }

bool Game::finished() const { return quitting || winner_ != 0; }

int Game::winner() const { return winner_; }
int Game::currentPlayer() const { return current; }

Board &Game::board() { return board_; }
Player &Game::player1() { return *players[0]; }
Player &Game::player2() { return *players[1]; }
const Board &Game::board() const { return board_; }
const Player &Game::player(int id) const { return *players[id - 1]; }
