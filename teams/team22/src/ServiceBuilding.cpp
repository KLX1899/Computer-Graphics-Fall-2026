#include "ServiceBuilding.h"
#include "Drawing.h"

namespace team22 {
namespace {
using citylab::Context;
using drawing::block;
using drawing::Color;

constexpr Color wall{.91f, .88f, .81f};
constexpr Color frame{.14f, .16f, .17f};
constexpr Color floorTile{.73f, .70f, .63f};
constexpr Color fascia{1.f, .56f, .10f};
constexpr float ground = .12f;
constexpr float upper = 3.72f;
constexpr float facade = -29.60f;
constexpr float paneZ = facade + .055f;

void solid(Context& ctx, float x, float y, float z, float w, float h, float d, Color c) {
    block(x, y, z, w, h, d, c);
    const glm::vec3 center{x, y, z};
    const glm::vec3 half{w / 2, h / 2, d / 2};
    ctx.addCollider(center - half, center + half);
}

void windowFrame(float x, float bottom, float top, float width) {
    const float h = top - bottom;
    for (float edge : {-1.f, 1.f}) {
        block(x + edge * width / 2, (top + bottom) / 2, paneZ, .11f, h, .16f, frame);
        block(x, (top + bottom) / 2 + edge * h / 2, paneZ, width, .10f, .16f, frame);
    }
}

void pane(float x0, float x1, float y0, float y1) {
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    glVertex3f(x0, y0, paneZ);
    glVertex3f(x1, y0, paneZ);
    glVertex3f(x1, y1, paneZ);
    glVertex3f(x0, y1, paneZ);
    glEnd();
}
constexpr Color oak{.68f, .43f, .23f};
constexpr Color darkOak{.40f, .24f, .14f};
constexpr Color jade{.06f, .52f, .46f};
constexpr Color porcelain{.99f, .97f, .89f};

void stockedProduct(float x, float y, float z, float height, Color brand, int style) {
    if (style == 1) {
        block(x, y + height / 2, z, .27f, height, .26f, brand);
        block(x + .139f, y + height * .60f, z, .014f, .046f, .195f, porcelain);
        block(x - .139f, y + height * .60f, z, .014f, .046f, .195f, porcelain);
        return;
    }
    const float radius = style == 0 ? .102f : .087f;
    glPushMatrix();
    glTranslatef(x, y, z);
    drawing::color(brand);
    citylab::shapes::cylinder(radius, height, 6, false);
    glTranslatef(0, height * .38f, 0);
    drawing::color(porcelain);
    citylab::shapes::cylinder(radius + .003f, .045f, 6, false);
    glTranslatef(0, height * .62f, 0);
    drawing::color(style == 0 ? frame : brand);
    citylab::shapes::disk(radius, 6);
    if (style == 2) citylab::shapes::cylinder(.047f, .044f, 6);
    glPopMatrix();
}

void shopShelf(Context& ctx, float x, float z) {
    solid(ctx, x, .21f, z, 1.48f, .18f, 4.35f, frame);
    ctx.addCollider({x - .74f, ground, z - 2.175f}, {x + .74f, 1.68f, z + 2.175f});
    block(x, .92f, z, .13f, 1.52f, 4.35f, darkOak);
    constexpr Color packs[] = {{.92f, .58f, .19f}, {.2f, .58f, .5f},
                               {.74f, .29f, .22f}, {.92f, .84f, .61f}};
    for (int level = 0; level < 3; ++level) {
        const float y = .37f + .44f * level;
        block(x, y, z, 1.44f, .065f, 4.33f, oak);
        for (float side : {-1.f, 1.f}) {
            block(x + side * .73f, y, z, .045f, .09f, 4.33f, jade);
            for (int product = 0; product < 10; ++product) {
                const float pz = z + (product - 4.5f) * .405f;
                const float height = .20f + (product % 3) * .045f;
                stockedProduct(x + side * .45f, y + .035f, pz, height,
                               packs[(product + level) % 4], level);
            }
        }
    }
    block(x, 1.69f, z, 1.52f, .10f, 4.40f, darkOak);
}

void lampBar(float x, float y, float z, float length) {
    block(x, y + .065f, z, length, .13f, .25f, frame);
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    block(x, y - .014f, z, length - .12f, .035f, .17f, porcelain);
    glPopAttrib();
}

void wallLetter(float x, float y, float z, const char* const (&rows)[5]) {
    constexpr float pixel = .073f;
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 5; ++col) {
            if (rows[row][col] != '#') continue;
            const float dx = x + col * pixel;
            const float dy = y + (4 - row) * pixel;
            glVertex3f(dx, dy, z);
            glVertex3f(dx + pixel, dy, z);
            glVertex3f(dx + pixel, dy + pixel, z);
            glVertex3f(dx, dy + pixel, z);
        }
    }
    glEnd();
}

void serviceSign(float x, float y, float z, const char* word) {
    constexpr const char* alphabet = "ACDEFIKMNRST";
    constexpr const char* letters[][5] = {
        {".###.", "#...#", "#####", "#...#", "#...#"},
        {".####", "#....", "#....", "#....", ".####"},
        {"####.", "#...#", "#...#", "#...#", "####."},
        {"#####", "#....", "####.", "#....", "#####"},
        {"#####", "#....", "####.", "#....", "#...."},
        {"#####", "..#..", "..#..", "..#..", "#####"},
        {"#...#", "#..#.", "###..", "#..#.", "#...#"},
        {"#...#", "##.##", "#.#.#", "#...#", "#...#"},
        {"#...#", "##..#", "#.#.#", "#..##", "#...#"},
        {"####.", "#...#", "####.", "#..#.", "#...#"},
        {".####", "#....", ".###.", "....#", "####."},
        {"#####", "..#..", "..#..", "..#..", "..#.."}
    };
    drawing::color(porcelain);
    for (; *word; ++word, x += .49f) {
        for (int i = 0; alphabet[i]; ++i) {
            if (alphabet[i] == *word) {
                wallLetter(x, y, z, letters[i]);
                break;
            }
        }
    }
}

constexpr float coolerZ = -36.98f;
constexpr float coolerFace = -9.21f;

void drinkCooler(Context& ctx) {
    block(-10.698f, 1.64f, coolerZ, .08f, 3.04f, 6.32f, darkOak);
    for (int i = -10; i <= 10; ++i)
        block(-10.643f, 1.64f, coolerZ + i * .285f, .061f, 3.03f, .11f, oak);
    glPushMatrix();
    glTranslatef(coolerFace + .054f, 2.14f, coolerZ);
    glRotatef(90, 0, 1, 0);
    glScalef(.67f, .67f, 1.f);
    serviceSign(-1.407f, -.177f, 0, "DRINKS");
    glPopMatrix();
    ctx.addCollider({-10.57f, ground, coolerZ - 2.46f}, {-9.17f, 2.30f, coolerZ + 2.46f});
    block(-10.52f, 1.22f, coolerZ, .10f, 2.2f, 4.92f, frame);
    block(-9.85f, .25f, coolerZ, 1.35f, .28f, 4.92f, frame);
    block(-9.85f, 2.14f, coolerZ, 1.35f, .32f, 4.92f, jade);
    drawing::luminousPanel(-9.31f, 1.96f, coolerZ, .10f, .036f, 4.70f, {.78f, .97f, 1.f});
    for (float edge : {-2.42f, -.82f, .82f, 2.42f})
        block(coolerFace, 1.14f, coolerZ + edge, .105f, 1.59f, .06f, frame);
    for (float edge : {-2.40f, 2.40f})
        block(-9.84f, 1.14f, coolerZ + edge, 1.30f, 1.61f, .084f, frame);
    for (int level = 0; level < 4; ++level) {
        const float y = .43f + level * .36f;
        block(-9.88f, y, coolerZ, 1.18f, .045f, 4.78f, {.61f, .71f, .70f});
        for (int drink = 0; drink < 15; ++drink) {
            constexpr Color drinks[] = {{.82f,.47f,.20f}, {.30f,.65f,.59f}, {.80f,.76f,.47f}};
            stockedProduct(-9.55f, y + .025f, coolerZ + (drink - 7) * .30f,
                           .17f + (drink % 3) * .03f, drinks[(drink + level) % 3], level % 3);
        }
    }
    for (float offset : {-.96f, .67f, 2.29f})
        block(-9.14f, 1.20f, coolerZ + offset, .10f, .37f, .051f, porcelain);
}

void retailGroundFloor(Context& ctx) {
    using drawing::paving;
    // The oak aisle takes visitors from the doorway straight to the counter.
    paving(0, ground + .007f, -34.48f, 3.65f, 9.84f, {.70f, .54f, .36f});
    paving(0, ground + .013f, -31.08f, 3.5f, 1.65f, {.18f, .25f, .24f});
    for (int i = 0; i < 9; ++i)
        paving(0, ground + .010f, -32.3f - .74f * i, 3.63f, .018f, darkOak);
    for (float z : {-32.7f, -35.6f, -38.5f})
        for (float x : {-6.3f, 6.3f})
            paving(x, ground + .003f, z, 8.7f, .022f, {.61f, .58f, .52f});

    shopShelf(ctx, -3.48f, -35.4f);
    shopShelf(ctx, 3.48f, -35.4f);
    solid(ctx, 0, .61f, -38.72f, 5.85f, .98f, 1.17f, oak);
    block(0, 1.13f, -38.72f, 6.02f, .13f, 1.32f, frame);
    block(0, .78f, -38.12f, 5.56f, .21f, .04f, jade);
    for (float x : {-1.65f, 1.65f}) {
        block(x, 1.29f, -38.65f, .37f, .20f, .25f, frame);
        block(x, 1.48f, -38.70f, .48f, .25f, .11f, frame);
        block(x, 1.49f, -38.637f, .39f, .17f, .018f, jade);
    }
    block(0, 2.58f, -40.10f, 5.95f, .66f, .19f, jade);
    serviceSign(-1.41f, 2.40f, -39.998f, "MARKET");
    for (int i = -8; i <= 8; ++i)
        block(i * .34f, 1.20f, -40.11f, .18f, 2.06f, .14f, darkOak);

    drinkCooler(ctx);

    glPushMatrix();
    glTranslatef(10.64f, 2.47f, -32.0f);
    glRotatef(-90, 0, 1, 0);
    block(0, 0, 0, 2.63f, .62f, .09f, jade);
    serviceSign(-.91f, -.18f, .054f, "CAFE");
    glPopMatrix();

    for (float x : {-6.4f, 0.f, 6.4f})
        for (float z : {-32.45f, -35.4f, -38.4f})
            lampBar(x, 3.40f, z, 2.45f);
}

void stairAndLanding(Context& ctx) {
    constexpr float stairX = 9.35f;
    constexpr float run = .39f;
    constexpr float rise = .18f;
    constexpr float startZ = -30.90f;
    constexpr int steps = 20;
    solid(ctx, -1.35f, upper - .09f, -35, 18.70f, .18f, 10.54f, floorTile);
    solid(ctx, 9.35f, upper - .09f, -39.485f, 2.70f, .18f, 1.57f, floorTile);
    solid(ctx, 8.03f, upper + .47f, -34.17f, .13f, .94f, 9.06f, frame);

    for (int step = 0; step < steps; ++step) {
        const float top = ground + rise * (step + 1);
        const float z = startZ - run * (step + .5f);
        solid(ctx, stairX, (ground + top) / 2, z, 2.28f, top - ground, run, darkOak);
        block(stairX, top - .025f, z, 2.30f, .05f, run - .009f, oak);
        block(stairX, top - .026f, z + run / 2 - .025f, 2.27f, .032f, .047f, porcelain);
        if (step % 4 == 0)
            block(8.15f, top + .40f, z, .065f, .86f, .065f, frame);
        ctx.addCollider({8.08f, top, z - run / 2}, {8.22f, top + .88f, z + run / 2});
    }
    glPushMatrix();
    glTranslatef(8.15f, 2.86f, -34.8f);
    glRotatef(24.8f, 1, 0, 0);
    block(0, 0, 0, .10f, .10f, 8.60f, jade);
    glPopMatrix();
}

void ceramicCup(float x, float y, float z, Color glaze) {
    glPushMatrix();
    glTranslatef(x, y, z);
    drawing::color(glaze);
    citylab::shapes::cylinder(.075f, .117f, 12);
    glTranslatef(0, .118f, 0);
    drawing::color({.32f, .18f, .10f});
    citylab::shapes::disk(.060f, 12);
    glPopMatrix();
}

void cafePlant(Context& ctx, float x, float z) {
    ctx.addCollider({x - .26f, upper, z - .26f}, {x + .26f, upper + .53f, z + .26f});
    glPushMatrix();
    glTranslatef(x, upper, z);
    drawing::color({.76f, .45f, .33f});
    citylab::shapes::cylinder(.26f, .44f, 12);
    glTranslatef(0, .443f, 0);
    drawing::color(darkOak);
    citylab::shapes::disk(.225f, 12);
    for (float angle : {0.f, 72.f, 144.f, 216.f, 288.f}) {
        glPushMatrix();
        glRotatef(angle, 0, 1, 0);
        glRotatef(28, 1, 0, 0);
        glTranslatef(0, .28f, 0);
        glScalef(.092f, .31f, .080f);
        drawing::color({.31f, .55f, .24f});
        citylab::shapes::sphere(1, 8, 5);
        glPopMatrix();
    }
    glPopMatrix();
}

void pendant(float x, float z) {
    block(x, 7.19f, z, .045f, 1.68f, .045f, frame);
    glPushMatrix();
    glTranslatef(x, 6.27f, z);
    drawing::color({.77f, .43f, .19f});
    citylab::shapes::cone(.31f, .34f, 16);
    glPopMatrix();
    drawing::luminousPanel(x, 6.252f, z, .37f, .036f, .37f, {1, .83f, .58f});
}

void windowBar(Context& ctx) {
    constexpr float z = -30.18f;
    solid(ctx, -.60f, upper + .88f, z, 15.3f, .095f, .63f, oak);
    for (float x : {-7.6f, -2.95f, 1.65f, 6.3f})
        block(x, upper + .44f, z - .16f, .075f, .87f, .10f, frame);
    for (float x : {-6.62f, -3.27f, .08f, 3.43f, 6.35f}) {
        solid(ctx, x, upper + .325f, -31.145f, .38f, .65f, .39f, frame);
        block(x, upper + .68f, -31.145f, .48f, .13f, .45f, jade);
        ceramicCup(x + .22f, upper + .929f, z, porcelain);
    }
    cafePlant(ctx, -9.50f, -30.48f);
    cafePlant(ctx, 7.49f, -30.42f);
}

void cafeTable(Context& ctx, float x, float z) {
    solid(ctx, x, upper + .36f, z, .15f, .72f, .15f, frame);
    solid(ctx, x, upper + .74f, z, 1.48f, .10f, .85f, oak);
    for (float side : {-1.f, 1.f}) {
        const float seatZ = z + side * .84f;
        for (float leg : {-.23f, .23f})
            block(x + leg, upper + .19f, seatZ, .047f, .38f, .38f, frame);
        solid(ctx, x, upper + .40f, seatZ, .61f, .12f, .51f, jade);
        block(x, upper + .63f, seatZ + side * .22f, .61f, .45f, .12f, jade);
        block(x, upper + .47f, seatZ, .54f, .07f, .43f, {.31f, .63f, .53f});
    }
    ceramicCup(x - .29f, upper + .79f, z + .18f, porcelain);
    ceramicCup(x + .29f, upper + .79f, z - .18f, jade);
}

void upstairsCafe(Context& ctx) {
    drawing::paving(-1.35f, upper + .007f, -34.04f, 18.06f, 8.67f, {.67f, .52f, .38f});
    for (int i = 0; i < 25; ++i) {
        const float x = -10.0f + i * .72f;
        drawing::paving(x, upper + .009f, -34.04f, .016f, 8.64f, {.51f, .36f, .23f});
        drawing::paving(x + .35f, upper + .009f, i % 2 == 0 ? -33.8f : -36.1f,
                        .68f, .014f, {.51f, .36f, .23f});
    }
    block(-10.67f, upper + 1.28f, -36.79f, .095f, 2.51f, 5.84f, darkOak);
    for (int i = -8; i <= 8; ++i)
        block(-10.58f, upper + 1.28f, -36.79f + i * .32f, .10f, 2.50f, .12f, oak);
    drawing::luminousPanel(-10.53f, upper + 2.49f, -36.79f,
                           .035f, .053f, 5.31f, {1, .77f, .43f});
    windowBar(ctx);
    for (float x : {-6.30f, -2.35f, 1.60f, 5.55f})
        cafeTable(ctx, x, -33.30f);
    solid(ctx, -4.35f, upper + .50f, -39.40f, 9.9f, 1, 1.19f, oak);
    block(-4.35f, upper + 1.01f, -39.40f, 10.1f, .12f, 1.32f, frame);
    block(-3.15f, upper + 1.29f, -39.47f, 1.04f, .49f, .58f, frame);
    block(-3.15f, upper + 1.36f, -39.13f, .72f, .18f, .15f, porcelain);
    for (float x : {-8.6f, -8.24f, -7.88f, -7.52f})
        block(x, upper + 1.18f, -39.44f, .21f, .23f, .22f, porcelain);
    block(-4.35f, upper + 2.20f, -40.1f, 9.6f, .67f, .19f, jade);
    serviceSign(-5.27f, upper + 2.02f, -39.998f, "CAFE");

    for (float x : {-6.30f, -2.35f, 1.60f, 5.55f})
        pendant(x, -33.30f);
    for (int i = 0; i < 12; ++i)
        block(-9.45f + i * .89f, upper + .49f, -38.79f, .046f, .72f, .03f, darkOak);
    lampBar(-4.35f, 7.12f, -38.88f, 8.65f);
}

}

void buildServiceBuilding(Context& ctx) {
    // All coordinates are already plot-local. Each wall has its own collider.
    solid(ctx, 0, ground / 2, -35, 22.8f, ground, 11.6f, floorTile);
    solid(ctx, 0, 4.12f, -40.27f, 22, 8, .26f, wall);
    for (float side : {-1.f, 1.f}) {
        solid(ctx, side * 10.86f, 4.12f, -35, .28f, 8, 10.8f, wall);
        solid(ctx, side * 10.40f, 4.12f, facade, 1.20f, 8, .28f, wall);
        const float windowCenter = side * 5.91f;
        ctx.addCollider({windowCenter - 3.89f, ground, facade - .09f},
                        {windowCenter + 3.89f, 3.12f, facade + .09f});
        // The centre opening remains clear all the way to the floor.
        windowFrame(side * 5.86f, .20f, 3.05f, 7.60f);
        block(side * 5.86f, 2.23f, paneZ, 7.60f, .054f, .10f, frame);
        block(side * 4.65f, 1.65f, paneZ, .09f, 2.83f, .11f, frame);
    }

    solid(ctx, 0, 3.49f, facade, 19.6f, .78f, .30f, wall);
    solid(ctx, 0, 4.35f, facade, 19.6f, .94f, .30f, wall);
    solid(ctx, 0, 7.61f, facade, 19.6f, 1.03f, .30f, wall);
    solid(ctx, 0, 8.18f, -35, 22.6f, .34f, 11.3f, wall);
    block(0, 3.68f, -29.37f, 22.3f, .24f, .58f, fascia);
    block(0, 2.67f, paneZ, 4.08f, .13f, .22f, frame);
    for (float side : {-1.f, 1.f})
        block(side * 2.03f, 1.37f, paneZ, .13f, 2.56f, .24f, frame);
    for (int i = -4; i <= 4; ++i)
        block(i * 2.45f, 5.95f, paneZ, .11f, 2.30f, .16f, frame);
    windowFrame(0, 4.83f, 7.10f, 19.6f);
    retailGroundFloor(ctx);
    stairAndLanding(ctx);
    upstairsCafe(ctx);
}

void drawServiceGlazing() {
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_CULL_FACE);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(.41f, .55f, .57f, .24f);
    pane(-9.8f, 9.8f, 4.83f, 7.10f);
    pane(-9.65f, -2.04f, .20f, 3.05f);
    pane(2.04f, 9.65f, .20f, 3.05f);
    pane(-2.01f, 2.01f, 2.74f, 3.10f);
    glColor4f(.41f, .66f, .71f, .22f);
    glBegin(GL_QUADS);
    glNormal3f(1, 0, 0);
    glVertex3f(coolerFace + .057f, .40f, coolerZ + 2.38f);
    glVertex3f(coolerFace + .057f, .40f, coolerZ - 2.38f);
    glVertex3f(coolerFace + .057f, 1.95f, coolerZ - 2.38f);
    glVertex3f(coolerFace + .057f, 1.95f, coolerZ + 2.38f);
    glEnd();
    glPopAttrib();
}
}
