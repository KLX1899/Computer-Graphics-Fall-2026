// Static geometry for SV-4. All coordinates are in plot-local metres.
#include <citylab/CityLab.h>

#include <array>
#include <cmath>

namespace team22 {
namespace {
using namespace citylab;

using Color = glm::vec3;
const Color asphalt{.21f, .25f, .29f};
const Color concrete{.67f, .71f, .72f};
const Color white{.94f, .96f, .94f};
const Color ink{.08f, .19f, .24f};
const Color glass{.25f, .53f, .62f};
const Color teal{.04f, .65f, .59f};
const Color amber{1.f, .61f, .17f};
const Color grass{.32f, .49f, .29f};

void color(Color c) {
    glColor3f(c.r, c.g, c.b);
}

void block(float x, float y, float z, float w, float h, float d, Color c) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(w, h, d);
    color(c);
    shapes::box(1, 1, 1);
    glPopMatrix();
}

void paving(float x, float y, float z, float w, float d, Color c) {
    glPushMatrix();
    glTranslatef(x, y, z);
    color(c);
    shapes::plane(w, d);
    glPopMatrix();
}

void vertex(glm::vec3 v) {
    glVertex3f(v.x, v.y, v.z);
}

// The profile is convex and winds counterclockwise in the XZ coordinate pair.
// Its two caps and N side quads form a closed solid.
template <std::size_t N>
void prism(const std::array<glm::vec2, N>& outline, float bottom, float top) {
    glBegin(GL_POLYGON);
    glNormal3f(0, 1, 0);
    for (auto i = outline.rbegin(); i != outline.rend(); ++i)
        vertex({i->x, top, i->y});
    glEnd();

    glBegin(GL_POLYGON);
    glNormal3f(0, -1, 0);
    for (auto i = outline.rbegin(); i != outline.rend(); ++i)
        vertex({i->x, bottom, i->y});
    glEnd();

    glBegin(GL_QUADS);
    for (std::size_t i = 0; i < N; ++i) {
        const auto a = outline[i];
        const auto b = outline[(i + 1) % N];
        const auto n = glm::normalize(glm::vec2{b.y - a.y, a.x - b.x});
        glNormal3f(n.x, 0, n.y);
        vertex({a.x, bottom, a.y});
        vertex({b.x, bottom, b.y});
        vertex({b.x, top, b.y});
        vertex({a.x, top, a.y});
    }
    glEnd();
}

const std::array<glm::vec2, 8> cabinet{{
    {-.4f, .5f}, {-.5f, .4f}, {-.5f, -.4f}, {-.4f, -.5f},
    {.4f, -.5f}, {.5f, -.4f}, {.5f, .4f}, {.4f, .5f}
}};
const std::array<glm::vec2, 3> arrowhead{{{-1, 1}, {0, -1}, {1, 1}}};
const std::array<glm::vec2, 4> lightHousing{{
    {-.40f, .28f}, {-.55f, -.28f}, {.55f, -.28f}, {.40f, .28f}
}};

void lamp(float x, float z) {
    block(x, 2.25f, z, .16f, 4.5f, .16f, ink);
    block(x, 4.45f, z - .35f, .15f, .12f, .8f, ink);
    glPushMatrix();
    glTranslatef(x, 4.31f, z - .78f);
    color(white);
    prism(lightHousing, 0, .14f);
    glPopMatrix();
}

void arrow(float x, float z, float heading) {
    glPushMatrix();
    glTranslatef(x, .033f, z);
    glRotatef(heading, 0, 1, 0);
    color(white);
    prism(arrowhead, 0, .008f);
    paving(0, .005f, 1.65f, .45f, 1.3f, white);
    glPopMatrix();
}

void pump(float x, float z) {
    glPushMatrix();
    glTranslatef(x, .20f, z);
    glPushMatrix();
    glScalef(1.05f, 1.8f, .78f);
    color(white);
    prism(cabinet, 0, 1);
    glPopMatrix();
    for (float side : {-1.f, 1.f}) {
        block(0, .54f, side * .399f, .76f, .72f, .035f, amber);
        block(0, 1.26f, side * .399f, .73f, .48f, .03f, ink);
        block(0, 1.34f, side * .421f, .44f, .16f, .014f, teal);
    }
    block(0, 1.78f, 0, .89f, .12f, .71f, amber);
    block(.53f, .98f, 0, .16f, .33f, .16f, ink);
    glPopMatrix();
}

void charger(float x) {
    glPushMatrix();
    glTranslatef(x, .14f, -23.8f);
    glPushMatrix();
    glScalef(.78f, 1.62f, .56f);
    color(white);
    prism(cabinet, 0, 1);
    glPopMatrix();
    block(0, .83f, .287f, .51f, 1.46f, .032f, teal);
    block(0, 1.22f, .312f, .42f, .34f, .04f, ink);
    block(0, 1.29f, .342f, .28f, .11f, .02f, white);
    block(.43f, .91f, .13f, .14f, .29f, .14f, ink);
    glPopMatrix();
}

constexpr float fuelDepth = 9.f;

void canopy() {
    glPushMatrix();  // station -> canopy
    glTranslatef(-15, 0, fuelDepth);
    for (float x : {-9.f, 0.f, 9.f}) {
        block(x, .11f, 0, 1.95f, .22f, 16, concrete);
        const float height = 5.3f + std::abs(x) * .194f;
        for (float z : {-6.f, 6.f})
            block(x, height / 2, z, .48f, height, .60f, ink);
        for (float z : {-3.6f, 3.6f}) pump(x, z);
    }

    glPushMatrix();  // canopy -> roof valley
    glTranslatef(0, 5.3f, 0);
    block(0, .17f, 0, .32f, .34f, 19, white);
    for (float wing : {-1.f, 1.f}) {
        glPushMatrix();  // roof valley -> folded wing
        glRotatef(wing * 11.f, 0, 0, 1);
        block(wing * 7, .20f, 0, 14, .40f, 19, white);
        for (float z : {-9.48f, 9.48f})
            block(wing * 7, .18f, z, 14, .28f, .16f, amber);
        block(wing * 13.95f, .18f, 0, .14f, .28f, 19, amber);
        for (float z : {-8.f, -5.3f, -2.7f, 0.f, 2.7f, 5.3f, 8.f})
            block(wing * 7, -.12f, z, 13.8f, .25f, .19f, white);

        for (float x : {3.f, 7.f, 11.f}) {
            for (float z : {-5.6f, 5.6f}) {
                glPushMatrix();  // folded wing -> fixture
                glTranslatef(wing * x, 0, z);
                block(0, -.10f, 0, 1.50f, .20f, .52f, ink);
                block(0, -.22f, 0, 1.34f, .06f, .37f, white);
                glPopMatrix();
            }
        }
        glPopMatrix();
    }
    glPopMatrix();
    glPopMatrix();
}

void chargingShelter() {
    glPushMatrix();
    glTranslatef(0, 0, 9);
    block(16, .08f, -24, 27, .16f, 2.8f, concrete);
    for (float x : {3.5f, 13.5f, 23.5f, 28.5f})
        block(x, 1.95f, -25, .26f, 3.9f, .32f, ink);
    glPushMatrix();
    glTranslatef(16, 4.12f, -20.6f);
    glRotatef(-5, 1, 0, 0);
    block(0, 0, 0, 27, .29f, 10.1f, white);
    block(0, 0, 5.04f, 27, .30f, .16f, teal);
    for (float x : {-13.4f, 13.4f})
        block(x, 0, 0, .18f, .30f, 10.1f, teal);
    for (int i = -5; i <= 5; ++i)
        block(i * 2.45f, -.21f, 0, .16f, .22f, 9.9f, white);
    glPopMatrix();
    for (int i = 0; i < 5; ++i) {
        const float x = 6.f + i * 5.f;
        charger(x);
        paving(x, .027f, -17.9f, 2.85f, 6.8f, {.08f, .36f, .34f});
        paving(x - 1.52f, .032f, -17.9f, .11f, 6.8f, white);
        paving(x + 1.52f, .032f, -17.9f, .11f, 6.8f, white);
        paving(x, .033f, -15.0f, .28f, 1.55f, white);
        paving(x, .034f, -15.0f, .82f, .23f, white);
    }
    glPopMatrix();
}

void serviceBuilding() {
    block(0, .13f, -35, 22.8f, .26f, 11.6f, concrete);
    block(0, 4.12f, -35, 22, 8.0f, 10.8f, white);
    block(0, 8.18f, -35, 22.6f, .34f, 11.3f, white);
    block(0, 3.67f, -29.45f, 22.3f, .27f, .55f, amber);
    block(0, 5.85f, -29.55f, 19.8f, 2.45f, .20f, ink);
    block(0, 1.74f, -29.52f, 19.8f, 3.0f, .18f, ink);
    for (float x : {-8.6f, -5.75f, -2.9f, 0.f, 2.9f, 5.75f, 8.6f})
        block(x, 5.85f, -29.41f, 2.65f, 2.14f, .10f, glass);
    for (float x : {-8.1f, -5.35f, 5.35f, 8.1f})
        block(x, 1.74f, -29.39f, 2.55f, 2.71f, .10f, glass);
    for (float x : {-1.17f, 1.17f}) {
        block(x, 1.39f, -29.36f, 2.18f, 2.65f, .12f, glass);
        block(x * .36f, 1.22f, -29.26f, .33f, .07f, .10f, white);
    }
}

// Stations stand on either side of the optional service lane.
// The arm is centered at x=0 in its own frame, with the hinge at x=-2.4.
void barrier(float x, float yaw, float angle) {
    glPushMatrix();
    glTranslatef(x, 0, -35);
    glRotatef(yaw, 0, 1, 0);
    block(0, .6f, 0, .34f, 1.2f, .42f, ink);
    glTranslatef(2.4f, 1.05f, 0);
    const glm::vec3 pivot{-2.4f, 0, .16f};
    glTranslatef(pivot.x, pivot.y, pivot.z);
    glRotatef(angle, 0, 0, 1);
    glTranslatef(-pivot.x, -pivot.y, -pivot.z);
    block(0, 0, .16f, 4.8f, .12f, .16f, white);
    for (float offset : {.7f, 1.8f, 2.9f, 4.f})
        block(offset - 2.4f, 0, .16f, .52f, .128f, .168f, amber);
    glPopMatrix();
}

void sign() {
    glPushMatrix();
    glTranslatef(-8.6f, 0, 44);
    block(0, .22f, 0, 2.8f, .44f, 1.65f, concrete);
    block(0, 4.12f, 0, 2.05f, 7.36f, .75f, ink);

    block(-.18f, 6.05f, .40f, .85f, 1.20f, .09f, amber);
    block(-.18f, 6.25f, .46f, .63f, .37f, .05f, ink);
    block(.37f, 6.11f, .42f, .28f, .12f, .07f, amber);
    block(.56f, 5.94f, .42f, .12f, .42f, .07f, amber);
    block(.43f, 5.70f, .42f, .31f, .12f, .07f, amber);

    color(teal);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 0, 1);
    glVertex3f(0, 3.9f, .40f);
    glVertex3f(.28f, 4.77f, .40f);
    glVertex3f(-.62f, 3.78f, .40f);
    glVertex3f(-.13f, 3.78f, .40f);
    glVertex3f(-.35f, 2.99f, .40f);
    glVertex3f(.65f, 4.04f, .40f);
    glVertex3f(.16f, 4.04f, .40f);
    glVertex3f(.28f, 4.77f, .40f);
    glEnd();
    glPopMatrix();
}

void planter(float x, float z, float width, float depth) {
    block(x, .12f, z, width, .24f, depth, concrete);
    block(x, .24f, z, width - .22f, .10f, depth - .22f, grass);
    for (float offset : {-.29f, 0.f, .29f}) {
        glPushMatrix();
        glTranslatef(x, .48f, z + offset * depth);
        glScalef(.48f, .40f, .48f);
        color(offset == 0 ? Color{.37f, .56f, .20f} : Color{.23f, .43f, .19f});
        shapes::sphere(1, 8, 5);
        glPopMatrix();
    }
}

void terrain(const PlotInfo& plot) {
    const float halfWidth = plot.width / 2;
    const float halfDepth = plot.depth / 2;
    paving(0, .009f, 0, plot.width, plot.depth, grass);
    paving(0, .016f, 0, plot.width - 12, plot.depth - 16, asphalt);
    // Keep the entire gate clear and flare into the forecourt before the
    // pedestrian spine begins. The city owns the sidewalk beyond the gate.
    const float throat = plot.gateWidth / 2;
    const float flare = throat + 7;
    const std::array<glm::vec2, 4> driveway{{
        {-throat, halfDepth}, {-flare, halfDepth - 11},
        {flare, halfDepth - 11}, {throat, halfDepth}
    }};
    color(asphalt);
    prism(driveway, .015f, .018f);
    paving(-15, .022f, fuelDepth, 27.5f, 17, {.47f, .50f, .51f});
    paving(0, .022f, -27.85f, 22.8f, 3.5f, concrete);
    paving(0, .022f, -26.4f, 46, 1.5f, concrete);
    paving(0, .023f, -.75f, 3.2f, 51.5f, concrete);
    for (int i = -10; i <= 10; ++i)
        paving(0, .024f, i * 2.4f, 3.2f, .032f, {.50f, .55f, .55f});

    for (float side : {-1.f, 1.f}) {
        planter(side * 7.6f, halfDepth - 2.7f, 2.6f, 2.6f);
        for (float z : {-20.f, -11.f, 7.f, 18.f})
            planter(side * 2.45f, z, 1.44f, 4.f);
    }

    // A dashed centerline marks the gate lanes. Further in, the forecourt is open
    // across its width so an arriving vehicle can turn towards either bay.
    for (float distance : {1.6f, 4.5f, 7.4f})
        paving(0, .024f, halfDepth - distance, .11f, 1.35f, white);
    arrow(throat / 2, halfDepth - 5, 0);
    arrow(-throat / 2, halfDepth - 5, 180);
    arrow(-11, halfDepth - 15, 90);
    arrow(11, halfDepth - 15, -90);

    for (float x : {8.f, 18.f, 28.f})
        paving(x, .030f, 18, 3.1f, 8, {.26f, .31f, .34f});
    for (int i = -4; i <= 4; ++i)
        paving(i * .49f, .031f, 27, .23f, 4, white);
    for (float x : {-25.f, -15.f, -5.f}) arrow(x, fuelDepth + 13, 0);
    arrow(3, 20, 0);
    arrow(15, -8, 90);
    arrow(30, 2, 180);

    for (float z : {-35.f, -18.f, 0.f, 18.f, 35.f}) {
        for (float x : {-halfWidth + 3.4f, halfWidth - 3.4f}) {
            block(x, .18f, z, 3.9f, .36f, 5.2f, concrete);
            block(x, .33f, z, 3.6f, .10f, 4.9f, grass);
            lamp(x, z);
        }
    }
    for (float x : {-24.f, -12.f, 0.f, 12.f, 24.f}) {
        block(x, .18f, -halfDepth + 4, 8, .36f, 3.4f, concrete);
        block(x, .33f, -halfDepth + 4, 7.7f, .10f, 3.1f, grass);
    }
}
}  // namespace

class FuelStation : public citylab::Zone {
public:
    void init(citylab::Context& ctx) override {
        ctx.addCollider({-11, 0, -40.4f}, {11, 8.35f, -29.3f});
        for (float x : {-24.f, -15.f, -6.f}) {
            for (float z : {-6.f, 6.f})
                ctx.addCollider({x - .24f, 0, z + fuelDepth - .30f}, {x + .24f, 5.3f + std::abs(x + 15) * .194f, z + fuelDepth + .30f});
            for (float z : {-3.6f, 3.6f})
                ctx.addCollider({x - .53f, 0, z + fuelDepth - .40f}, {x + .62f, 2, z + fuelDepth + .40f});
        }
        for (float x : {6.f, 11.f, 16.f, 21.f, 26.f})
            ctx.addCollider({x - .39f, 0, -15.1f}, {x + .50f, 1.8f, -14.5f});
        for (float x : {3.5f, 13.5f, 23.5f, 28.5f})
            ctx.addCollider({x - .13f, 0, -16.16f}, {x + .13f, 3.9f, -15.84f});
        ctx.addCollider({-9.63f, 0, 43.62f}, {-7.57f, 7.8f, 44.38f});

        scenery_ = glGenLists(1);
        glNewList(scenery_, GL_COMPILE);
        terrain(ctx.plot());
        canopy();
        chargingShelter();
        serviceBuilding();
        barrier(11, 0, 61);
        barrier(21, 180, 51);
        sign();
        glEndList();
    }

    void draw(const citylab::Context&) const override {
        glCallList(scenery_);
    }

private:
    GLuint scenery_ = 0;
};
}  // namespace team22

CITYLAB_REGISTER_ZONE(team22::FuelStation);
