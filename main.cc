//===========================================
// Owner: Xiao Lu
// Purpose: reads the command-line options, then runs the game.
//===========================================
import <fstream>;
import <iostream>;
import <random>;
import <string>;
import <utility>;
import <vector>;
import core;
import player;
import game;

// Reads a placement file such as "V1 D4 V3 V2 D3 V4 D2 D1". Each of D1-D4 and V1-V4
// must appear exactly once. Returns false if the file is missing or invalid.
bool readPlacement(const std::string &file, std::vector<std::pair<char, int>> &placement) {
  std::ifstream in{file};
  if (!in) return false;
  bool seen[2][5] = {{false, false, false, false, false}, {false, false, false, false, false}};
  std::string token;
  while (in >> token) {
    if (token.length() != 2) return false;
    char type = token[0];
    int strength = token[1] - '0';
    if ((type != 'D' && type != 'V') || strength < 1 || strength > 4) return false;
    int t = (type == 'D') ? 0 : 1;
    if (seen[t][strength]) return false;
    seen[t][strength] = true;
    placement.emplace_back(type, strength);
  }
  return placement.size() == 8;
}

// No -linkN option: D1-D4 and V1-V4 in a random order.
// <random> is not in the course notes, but the spec requires random placement.
std::vector<std::pair<char, int>> randomPlacement(std::mt19937 &gen) {
  std::vector<std::pair<char, int>> placement;
  for (int s = 1; s <= 4; ++s) placement.emplace_back('V', s);
  for (int s = 1; s <= 4; ++s) placement.emplace_back('D', s);
  // Fisher-Yates shuffle.
  for (int i = placement.size() - 1; i > 0; --i) {
    std::uniform_int_distribution<int> pick{0, i};
    int j = pick(gen);
    std::pair<char, int> tmp = placement[i];
    placement[i] = placement[j];
    placement[j] = tmp;
  }
  return placement;
}

// Five letters, each a known ability, at most two of each kind.
bool validAbilities(const std::string &letters, const AbilityFactory &factory) {
  if (letters.length() != 5) return false;
  for (char c : letters) {
    if (!factory.knows(c)) return false;
    int count = 0;
    for (char d : letters) {
      if (d == c) ++count;
    }
    if (count > 2) return false;
  }
  return true;
}

int main(int argc, char *argv[]) {
  GameConfig cfg;
  std::string linkFile1, linkFile2;
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    bool hasValue = i + 1 < argc;
    if (arg == "-ability1" && hasValue) {
      cfg.abilities1 = argv[++i];
    } else if (arg == "-ability2" && hasValue) {
      cfg.abilities2 = argv[++i];
    } else if (arg == "-link1" && hasValue) {
      linkFile1 = argv[++i];
    } else if (arg == "-link2" && hasValue) {
      linkFile2 = argv[++i];
    } else if (arg == "-graphics") {
      cfg.graphics = true;
    } else {
      std::cerr << "Unknown or incomplete option: " << arg << std::endl;
      std::cerr << "Usage: raiinet [-ability1 ABCDE] [-ability2 ABCDE] [-link1 file] [-link2 file]"
                << " [-graphics]" << std::endl;
      return 1;
    }
  }

  StandardAbilityFactory factory;
  if (!validAbilities(cfg.abilities1, factory)) {
    std::cerr << "Invalid abilities for player 1: " << cfg.abilities1 << std::endl;
    return 1;
  }
  if (!validAbilities(cfg.abilities2, factory)) {
    std::cerr << "Invalid abilities for player 2: " << cfg.abilities2 << std::endl;
    return 1;
  }

  std::random_device rd;
  std::mt19937 gen{rd()};
  if (linkFile1.empty()) {
    cfg.links1 = randomPlacement(gen);
  } else if (!readPlacement(linkFile1, cfg.links1)) {
    std::cerr << "Invalid placement file for player 1: " << linkFile1 << std::endl;
    return 1;
  }
  if (linkFile2.empty()) {
    cfg.links2 = randomPlacement(gen);
  } else if (!readPlacement(linkFile2, cfg.links2)) {
    std::cerr << "Invalid placement file for player 2: " << linkFile2 << std::endl;
    return 1;
  }

  Game game{cfg, std::cout};
  game.run(std::cin);
}
