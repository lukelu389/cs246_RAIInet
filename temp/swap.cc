export module exchange;
import <string>;
import <vector>;
import core;


//swaps the positions of two of your own links
export class Exchange : public Ability {

    bool apply(GameAccess &g, const std::vector<std::string> &args) override;

    public:
        std::string name() const override;
};
