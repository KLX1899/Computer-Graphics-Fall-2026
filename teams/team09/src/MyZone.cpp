// team09 - Hotel
//
// Your zone. Coordinates are plot-local metres:
// x from -40 to 40 across the frontage, z from -50 (back) to +50 (the gate
// on the street), y up from 0 to 40.
//
//     py tools\citylab.py run team09      build and walk straight to your plot
//     py tools\citylab.py check team09    the same checks the graders run

#include <citylab/CityLab.h>

#include "Environment.h"

namespace team09 {

using namespace citylab;

class MyZone : public Zone {
public:
    void init(Context& ctx) override {
        environment_.init(ctx);  // ground, plaza, fountain, props, barrier, colliders
        ctx.log("hello from " + ctx.teamId() + " on plot " + ctx.plot().id);
    }

    void draw(const Context& ctx) const override { environment_.draw(ctx); }

private:
    env::Environment environment_;
};

}  // namespace team09

CITYLAB_REGISTER_ZONE(team09::MyZone);
