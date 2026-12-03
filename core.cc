//===========================================
// Owner: Xiao Lu (GameAccess), Minghao Chen (Ability, Player, AbilityFactory)
// Purpose: the players and their abilities.
// Ability, GameAccess and Player all refer to each other
// (Player -> Ability -> GameAccess -> Player). A class from another module cannot
// be forward declared, so these share one module. Board is its own module: it
// reports downloads in a MoveResult instead of calling Player.
// Implementations: player-impl.cc (Player, Ability). The concrete abilities and
// StandardAbilityFactory are in player.cc / abilities-impl.cc.
//===========================================

export module core;
import <memory>;
import <string>;
import <utility>;
import <vector>;
import link;
import board;

export class Player;
export class GameAccess;
export class AbilityFactory;

// Template Method / NVI: use() is non-virtual, apply() is the hook.
export class Ability {
    bool used = false;
    public:
        virtual ~Ability();
    private:
        // false if the arguments are wrong (the card stays unused)
        virtual bool apply(GameAccess &g, const std::vector<std::string> &args) = 0;
    public:
        // true if the ability took effect (and is now used up)
        bool use(GameAccess &g, const std::vector<std::string> &args);
        bool isUsed() const;
        virtual std::string name() const = 0;
};

Ability::~Ability(){}

export class Player {
    int id_;
    std::vector<std::unique_ptr<Link>> links;
    std::vector<std::unique_ptr<Ability>> abilities;
    int data_downloaded = 0;
    int virus_downloaded = 0;
    public:
        // placement: 8 (type, strength) pairs for links a..h (A..H for player 2),
        // type is 'D' or 'V'
        Player(int id, const std::vector<std::pair<char, int>> &placement,
               const std::string &abilityLetters, const AbilityFactory &factory);
        int id() const;
        char firstLetter() const;  // 'a' for player 1, 'A' for player 2
        int linkCount() const;
        bool owns(char c) const;
        Link &link(char c);
        const Link &link(char c) const;
        int abilityCount() const;
        Ability &ability(int n);  // 1-based, as in "ability <N>"
        const Ability &ability(int n) const;
        int unusedAbilities() const;
        void download(Link &l);
        int dataCount() const;
        int virusCount() const;
};

// What Game shows the rest of the program.
// Abilities get a GameAccess & and may change the board and the players.
// Displays get a const GameAccess &, so they can only call the const methods.
export class GameAccess {
    public:
        virtual ~GameAccess();
        virtual Board &board() = 0;
        virtual Player &player1() = 0;
        virtual Player &player2() = 0;
        virtual int currentPlayer() const = 0;  // 1 or 2: whose turn it is
        virtual const Board &board() const = 0;
        virtual const Player &player(int id) const = 0;  // id is 1 or 2
};

GameAccess::~GameAccess(){}

// Factory Method: Player asks for abilities by letter without knowing the
// concrete classes. StandardAbilityFactory (player.cc) is the concrete one.
export class AbilityFactory {
    public:
        virtual ~AbilityFactory();
        virtual bool knows(char letter) const = 0;
        virtual std::unique_ptr<Ability> create(char letter) const = 0;
};

AbilityFactory::~AbilityFactory(){}
