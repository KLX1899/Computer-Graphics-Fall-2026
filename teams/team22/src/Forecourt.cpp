#include "Forecourt.h"
#include "Drawing.h"

namespace team22 {
namespace {
using namespace drawing;
constexpr Color steel{.13f, .17f, .18f};
constexpr Color ivory{.93f, .91f, .84f};
constexpr Color mint{.09f, .53f, .47f};
constexpr Color honeyOak{.70f, .46f, .24f};
constexpr Color leaves{.33f, .50f, .19f};
constexpr float deckX = 18.f;
constexpr float deckZ = -17.f;

void terraceSolid(citylab::Context& ctx, float x, float y, float z,
                  float w, float h, float d, Color c) {
    block(x, y, z, w, h, d, c);
    const glm::vec3 center{x, y, z}, half{w / 2, h / 2, d / 2};
    ctx.addCollider(center - half + glm::vec3{deckX, 0, deckZ},
                    center + half + glm::vec3{deckX, 0, deckZ});
}

void terraceBench(citylab::Context& ctx, float x, float z) {
    for (float end : {-1.f, 1.f})
        block(x + end * 1.03f, .30f, z, .09f, .38f, .58f, steel);
    terraceSolid(ctx, x, .48f, z, 2.45f, .13f, .70f, honeyOak);
    block(x, .64f, z - .25f, 2.42f, .20f, .12f, mint);
    block(x, .80f, z - .25f, 2.42f, .09f, .13f, steel);
}

void terracePlanter(citylab::Context& ctx, float x, float z) {
    terraceSolid(ctx, x, .29f, z, 2.20f, .32f, 1.06f, ivory);
    block(x, .455f, z, 1.99f, .035f, .88f, {.31f, .30f, .20f});
    for (int i = -1; i <= 1; ++i) {
        glPushMatrix();
        glTranslatef(x + i * .55f, .58f, z);
        glScalef(.42f, .36f + .07f * (i == 0), .39f);
        color(i == 0 ? mint : leaves);
        citylab::shapes::sphere(1, 8, 5);
        glPopMatrix();
    }
}
void cafeDirectory(citylab::Context& ctx) {
    constexpr float x = 7.1f, z = -18.68f;
    block(x, .12f, z, .47f, .24f, .38f, ivory);
    block(x, .84f, z, .11f, 1.53f, .12f, steel);
    block(x, 1.38f, z, 1.23f, .41f, .13f, mint);
    ctx.addCollider({x - .24f, 0, z - .19f}, {x + .24f, 1.59f, z + .19f});

    block(x + .24f, 1.36f, z + .074f, .24f, .14f, .028f, ivory);
    block(x + .368f, 1.37f, z + .074f, .079f, .024f, .028f, ivory);
    block(x + .400f, 1.34f, z + .074f, .027f, .075f, .028f, ivory);
    block(x + .24f, 1.25f, z + .074f, .36f, .023f, .028f, ivory);
    block(x - .18f, 1.37f, z + .074f, .37f, .038f, .028f, ivory);
    for (float direction : {-1.f, 1.f}) {
        glPushMatrix();
        glTranslatef(x - .36f, 1.37f + direction * .045f, z + .074f);
        glRotatef(direction * 34.f, 0, 0, 1);
        block(0, 0, 0, .15f, .035f, .029f, ivory);
        glPopMatrix();
    }
}
}  // namespace

void buildWaitingTerrace(citylab::Context& ctx) {
    cafeDirectory(ctx);
    // The branch meets the shop approach on the north side of the stall row.
    paving(6.7f, .028f, deckZ, 10.1f, 2.65f, {.77f, .74f, .65f});
    for (int i = 0; i < 7; ++i)
        paving(2.2f + i * 1.45f, .030f, deckZ, .024f, 2.62f, {.53f, .53f, .46f});

    glPushMatrix();
    glTranslatef(deckX, 0, deckZ);
    terraceSolid(ctx, 0, .059f, 0, 12.6f, .118f, 6.5f, ivory);
    block(0, .105f, 0, 12.1f, .03f, 6.02f, honeyOak);
    for (int i = -11; i <= 11; ++i)
        paving(i * .49f, .121f, 0, .019f, 5.98f, {.39f, .27f, .19f});

    for (float z : {-2.73f, 2.73f}) {
        for (float x : {-5.6f, 5.6f})
            terraceSolid(ctx, x, 1.68f, z, .19f, 3.14f, .23f, steel);
        block(0, 3.23f, z, 11.6f, .26f, .27f, steel);
        block(0, 3.38f, z, 11.65f, .076f, .32f, mint);
    }
    for (int i = -9; i <= 9; ++i)
        block(i * .62f, 3.43f, 0, .19f, .17f, 6.03f, honeyOak);
    luminousPanel(0, 3.08f, -2.72f, 9.10f, .034f, .070f, {1, .84f, .59f});

    for (float x : {-3.35f, 3.35f}) {
        terraceBench(ctx, x, -.78f);
        terracePlanter(ctx, x, -2.08f);
    }
    terraceSolid(ctx, 0, .394f, .46f, .94f, .55f, .91f, mint);
    block(0, .69f, .46f, 1.14f, .062f, 1.08f, ivory);
    glPopMatrix();
}
}
