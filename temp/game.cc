//===========================================
// Owner: Xiao Lu
// Purpose: The controller (MVC): owns the board, players, commands and displays,
// runs turns, and implements GameAccess for the abilities and the displays.
//===========================================

export module game;
import <iostream>;
import <memory>;
import <string>;
import <utility>;
import <vector>;
import board;
import player;
import core;
import commandinterpreter;
import display;
import textdisplay;
import graphicsdisplay;

export struct GameConfig{
    std::string abilities1 = "LFDSP", abilities2 = "LFDSP";
    std::vector<std::pair<char, int>> links1, links2;
    bool graphics = false;
};

export class Game: public GameAccess{
    StandardAbilityFactory factory;
    Board board_;
    std::vector<std::unique_ptr<Player>> players;
    CommandInterpreter commands;
    std::ostream &out;
    TextDisplay textdisplay;
    GraphicsDisplay graphicsdisplay;
    std::vector<Display *> displays;
    int current = 1;
    bool abilitiesUsedThisTurn = false;
    bool quitting = false;
    int winner_ = 0;
    int sequenceDepth = 0;

    void registerCommands();
    void runCommand(const std::string &cmd, const std::vector<std::string> &args);
    void checkWinner();
    void refresh();
    bool finished() const;

    public:
        Game(const GameConfig &cfg, std::ostream &out);
        ~Game();
        void run(std::istream &in);
        void runLine(const std::string &line);
        void moveLink(char id, const std::string &dir);
        void useAbility(int n, const std::vector<std::string> &args);
        void listAbilities() const;
        void switchTurn();
        int winner() const;
        int currentPlayer () const override;
        
        //GameAccess
        Board &board() override;
        Player &player1() override;
        Player &player2() override;
        const Board &board() const override;
        const Player &player(int id) const override;
};

Game::~Game(){for (Display *d:displays) board_.detach(d);}
