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
    glPopAttrib();
}
}
