export module Quarantine;

import <string>;
import <vector>;
import Ability;
import GameAccess;

// the opponents link cant move for their next 2 turns
export class Quarantine : public Ability {

    bool apply(GameAccess &g, const std::vector<std::string> &args) override;

    public:
        std::string name() const override;
};
