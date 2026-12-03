//===================================================
// Owner: Minghao Chen
// Purpose: header file for player, abilityfactory 
// and ability classes. Factory & template design pattern
// ==================================================
export module player;

import <memory>;
import <string>;
import <vector>;
import core;


// ability classes
export class LinkBoost : public Ability {
    bool apply(GameAccess &g, const std::vector<std::string> &args) override;
    public:
        std::string name() const override;
};

export class Firewall : public Ability {
    bool apply(GameAccess &g, const std::vector<std::string> &args) override;
    public:
        std::string name() const override;
};

export class Download : public Ability {
    bool apply(GameAccess &g, const std::vector<std::string> &args) override;
    std::string name() const override;
};

export class Scan : public Ability {
    bool apply(GameAccess &g, const std::vector<std::string> &args) override;
    std::string name() const override;
};

export class Polarize : public Ability {
    bool apply(GameAccess &g, const std::vector<std::string> &args) override;
    std::string name() const override;
};

// new abilities classes

export class Trace : public Ability {
    bool apply(GameAccess &g, const std::vector<std::string> &args) override;
    std::string name() const override;
};

export class StandardAbilityFactory: public AbilityFactory{
    public:
        bool knows(char letter) const override;
        std::unique_ptr<Ability> create(char letter) const override;
};
