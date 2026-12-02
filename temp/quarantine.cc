export module 1uarantine;

import <string>;
import <vector>;
import core;

// the opponents link cant move for their next 2 turns
export class Quarantine : public Ability {

    bool apply(GameAccess &g, const std::vector<std::string> &args) override;

    public:
        std::string name() const override;
};
