export module Swap;
import <string>;
import <vector>;
import Ability;
import GameAccess;

//swaps the positions of two of your own links
export class Swap : public Ability {

    bool apply(GameAccess &g, const std::vector<std::string> &args) override;

    public:
        std::string name() const override;
};
