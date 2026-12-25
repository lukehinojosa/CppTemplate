#pragma once

#include <objects/Component.h>

// What happens with coins, for whatever cares: the rules count them
struct CoinPlaced
{
    static constexpr const char* TYPE = "CoinPlaced";

    int worth = 1;

    void visit(objects::Properties& values) { values("worth", worth); }
};

struct CoinTaken
{
    static constexpr const char* TYPE = "CoinTaken";

    int worth = 1;

    void visit(objects::Properties& values) { values("worth", worth); }
};
