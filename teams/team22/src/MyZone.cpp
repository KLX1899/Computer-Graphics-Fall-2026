// Static geometry for SV-4. All coordinates are in plot-local metres.
#include "Drawing.h"
#include "Forecourt.h"
#include "FuelServices.h"
#include "PersianSign.h"
#include "ServiceBuilding.h"

#include <array>
#include <cmath>

namespace team22 {
namespace {
using namespace citylab;

using drawing::block;
using drawing::color;
using drawing::paving;
using drawing::Color;
const Color asphalt{.21f, .25f, .29f};
const Color concrete{.67f, .71f, .72f};
const Color white{.94f, .96f, .94f};
const Color ink{.12f, .15f, .16f};
const Color teal{.04f, .65f, .59f};
const Color amber{1.f, .61f, .17f};
const Color grass{.32f, .49f, .29f};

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
    for (auto p : outline) vertex({p.x, bottom, p.y});
    glEnd();

    glBegin(GL_QUADS);
    for (std::size_t i = 0; i < N; ++i) {
        const auto a = outline[i];
        const auto b = outline[(i + 1) % N];
        const auto n = glm::normalize(glm::vec2{b.y - a.y, a.x - b.x});
        glNormal3f(n.x, 0, n.y);
        vertex({b.x, bottom, b.y});
        vertex({a.x, bottom, a.y});
        vertex({a.x, top, a.y});
        vertex({b.x, top, b.y});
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

void hangingHose(float x, float y, float z, float stretch) {
    constexpr std::array<glm::vec2, 8> path{{
        {0, 0}, {.18f, -.26f}, {.27f, -.59f}, {.21f, -.88f},
        {.08f, -1.03f}, {-.07f, -.96f}, {-.13f, -.64f}, {-.08f, -.32f}
    }};
    color(ink);
    for (std::size_t i = 1; i < path.size(); ++i) {
        const auto start = path[i - 1] * stretch;
        const auto delta = path[i] * stretch - start;
        glPushMatrix();
        glTranslatef(x + start.x, y + start.y, z);
        glRotatef(glm::degrees(std::atan2(-delta.x, delta.y)), 0, 0, 1);
        shapes::cylinder(.033f, glm::length(delta) + .022f, 7, false);
        glPopMatrix();
    }
}

void pump(float x, float z, Color grade) {
    glPushMatrix();
    glTranslatef(x, .20f, z);
    glPushMatrix();
    glScalef(1.05f, 1.8f, .78f);
    color(white);
    prism(cabinet, 0, 1);
    glPopMatrix();
    for (float side : {-1.f, 1.f}) {
        block(0, .54f, side * .399f, .76f, .72f, .035f, grade);
        block(0, 1.26f, side * .399f, .73f, .48f, .03f, ink);
        block(0, 1.34f, side * .421f, .44f, .16f, .014f, teal);
    }
    block(0, 1.78f, 0, .89f, .12f, .71f, grade);
    block(.53f, .98f, 0, .16f, .33f, .16f, ink);
    hangingHose(.63f, 1.48f, .12f, 1.05f);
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
    hangingHose(.48f, 1.36f, .16f, .94f);
    glPopMatrix();
}

constexpr float fuelDepth = 16.f;
constexpr float chargeDepth = 18.f;

void bayNumber(int number, float x, float z) {
    constexpr unsigned digits[] = {0, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d};
    struct Segment { float x, y, w, h; };
    constexpr Segment segments[] = {
        {0,.15f,.14f,.03f},{.08f,.075f,.03f,.13f},{.08f,-.075f,.03f,.13f},
        {0,-.15f,.14f,.03f},{-.08f,-.075f,.03f,.13f},{-.08f,.075f,.03f,.13f},
        {0,0,.14f,.03f}
    };
    block(x, 2.45f, z, .40f, .52f, .095f, ink);
    for (unsigned i = 0; i < 7; ++i) {
        const auto& segment = segments[i];
        if (digits[number] & (1u << i))
            block(x + segment.x, 2.45f + segment.y, z + .057f,
                  segment.w, segment.h, .015f, {1, .83f, .46f});
    }
}

void bollard(float x, float z) {
    glPushMatrix();
    glTranslatef(x, .22f, z);
    color(ink);
    shapes::cylinder(.102f, .72f, 12);
    glTranslatef(0, .48f, 0);
    color(amber);
    shapes::cylinder(.106f, .145f, 12);
    glTranslatef(0, .24f, 0);
    color(ink);
    shapes::cylinder(.103f, .065f, 10);
    glPopMatrix();
}

void fuelIslandSigns(float x, bool premium) {
    const Color green{.035f, .43f, .30f};
    block(x, 1.03f, 7.24f, .085f, 1.68f, .10f, ink);
    block(x, 1.89f, 7.24f, 1.72f, .64f, .115f, ink);
    block(x, 1.89f, 7.304f, 1.64f, .565f, .018f, {.96f, .93f, .84f});
    persianSign(Notice::noCard, x, 2.013f, 7.316f, 1.46f, .175f, ink);
    persianSign(Notice::noRequest, x, 1.775f, 7.316f, 1.47f, .148f, ink);
    if (premium) {
        block(x, 2.53f, 7.24f, 1.72f, .48f, .12f, green);
        persianSign(Notice::premium, x, 2.54f, 7.305f, 1.40f, .25f, white);
    }
}

void canopy(Context& ctx) {
    int bay = 1;
    glPushMatrix();  // station -> canopy
    glTranslatef(-15, 0, fuelDepth);
    for (float x : {-9.f, 0.f, 9.f}) {
        const bool premium = x > 0;
        const Color grade = premium ? Color{.07f, .48f, .31f} : amber;
        fuelIslandSigns(x, premium);
        const float plotX = x - 15;
        ctx.addCollider({plotX - .86f, .22f, fuelDepth + 7.16f},
                        {plotX + .86f, premium ? 2.77f : 2.21f, fuelDepth + 7.32f});
        block(x, .11f, 0, 1.95f, .22f, 16, white);
        block(x, .205f, 0, 1.72f, .05f, 15.62f, concrete);
        for (float end : {-7.8f, 7.8f})
            block(x, .228f, end, 1.65f, .012f, .20f, grade);
        const float height = 5.3f + std::abs(x) * .194f;
        for (float z : {-6.f, 6.f})
            block(x, height / 2, z, .48f, height, .60f, ink);
        for (float z : {-3.6f, 3.6f}) {
            pump(x, z, grade);
            bayNumber(bay++, x, z + .31f);
            for (float offset : {-.82f, .82f}) {
                const float guardZ = z + 1.10f;
                bollard(x + offset, guardZ);
                const float centerX = x + offset - 15;
                ctx.addCollider({centerX - .11f, .22f, guardZ + fuelDepth - .11f},
                                {centerX + .11f, 1.04f, guardZ + fuelDepth + .11f});
            }
        }
    }

    glPushMatrix();  // canopy -> roof valley
    glTranslatef(0, 5.3f, 0);
    block(0, .32f, 0, .32f, .64f, 19, white);
    for (float wing : {-1.f, 1.f}) {
        glPushMatrix();  // roof valley -> folded wing
        glRotatef(wing * 11.f, 0, 0, 1);
        block(wing * 7, .32f, 0, 14, .64f, 19, white);
        for (float z : {-9.48f, 9.48f})
            block(wing * 7, .53f, z, 14, .36f, .26f, white);
        for (float z : {-9.48f, 9.48f})
            block(wing * 7, .30f, z, 14, .16f, .28f, amber);
        block(wing * 13.95f, .18f, 0, .14f, .28f, 19, amber);
        for (float z : {-8.f, -5.3f, -2.7f, 0.f, 2.7f, 5.3f, 8.f})
            block(wing * 7, -.12f, z, 13.8f, .25f, .19f, white);

        for (float x : {3.f, 7.f, 11.f}) {
            for (float z : {-5.6f, 5.6f}) {
                glPushMatrix();  // folded wing -> fixture
                glTranslatef(wing * x, 0, z);
                block(0, -.10f, 0, 1.8f, .20f, .28f, ink);
                drawing::luminousPanel(0, -.22f, 0, 1.67f, .055f, .17f, {1, .88f, .67f});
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
    glTranslatef(0, 0, chargeDepth);
    block(16, .08f, -24, 27, .16f, 2.8f, concrete);
    for (float x : {3.5f, 13.5f, 23.5f, 28.5f})
        block(x, 1.95f, -25, .26f, 3.9f, .32f, ink);
    glPushMatrix();
    glTranslatef(16, 4.12f, -20.6f);
    glRotatef(-5, 1, 0, 0);
    block(0, 0, 0, 27, .40f, 10.1f, white);
    block(0, .035f, 5.04f, 27, .32f, .19f, teal);
    for (float x : {-13.4f, 13.4f})
        block(x, 0, 0, .18f, .30f, 10.1f, teal);
    for (int i = -5; i <= 5; ++i)
        block(i * 2.45f, -.21f, 0, .16f, .22f, 9.9f, white);
    for (float x : {-9.8f, 0.f, 9.8f})
        drawing::luminousPanel(x, -.26f, 1.2f, 4.f, .045f, .115f, {.78f, .98f, .94f});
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

constexpr float signX = -11.9f;
constexpr float signZ = 44.8f;

void sign() {
    glPushMatrix();
    glTranslatef(signX, 0, signZ);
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

void tree(Context& ctx, float x, float z, float size) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    glScalef(size, size, size);
    color({.38f, .27f, .17f});
    shapes::cylinder(.19f, 3.2f, 8);
    for (const glm::vec3& crown : {glm::vec3{-.55f, 3.55f, 0},
                                   glm::vec3{.63f, 3.77f, .10f},
                                   glm::vec3{0, 4.38f, -.47f}}) {
        glPushMatrix();
        glTranslatef(crown.x, crown.y, crown.z);
        glScalef(1, 1.18f, .88f);
        color(crown.x < 0.f ? Color{.27f, .48f, .20f} : Color{.39f, .56f, .20f});
        shapes::sphere(1.13f, 8, 5);
        glPopMatrix();
    }
    glPopMatrix();
    const float radius = .19f * size;
    ctx.addCollider({x - radius, 0, z - radius}, {x + radius, 3.2f * size, z + radius});
}

void terrain(Context& ctx) {
    const auto& plot = ctx.plot();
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
    // Brushed concrete at the pumps, sandstone at the building, and asphalt
    // reserved for moving vehicles. Narrow joints keep the scale legible.
    paving(-15, .022f, fuelDepth, 28.1f, 18.4f, {.60f, .61f, .58f});
    for (int i = -4; i <= 4; ++i)
        paving(-15, .024f, fuelDepth + i * 2.15f, 28.0f, .030f, {.43f, .45f, .43f});
    for (float x : {-28.8f, -1.2f})
        paving(x, .025f, fuelDepth, .14f, 18.2f, {.95f, .77f, .36f});
    for (float x : {-29.f, -.9f})
        paving(x, .020f, fuelDepth, .72f, 18.4f, {.33f, .36f, .36f});

    paving(0, .022f, -27.85f, 22.8f, 3.5f, {.75f, .72f, .65f});
    for (int i = -5; i <= 5; ++i)
        paving(i * 2.f, .024f, -27.85f, .027f, 3.48f, {.52f, .51f, .48f});
    paving(0, .021f, -26.4f, 46, 1.5f, concrete);
    paving(0, .022f, -.75f, 3.46f, 51.5f, {.44f, .47f, .45f});
    for (int row = 0; row < 23; ++row) {
        const float z = 23.8f - row * 2.2f;
        const Color tile = row % 3 == 1 ? Color{.79f, .76f, .68f} : Color{.83f, .80f, .72f};
        for (float x : {-1.05f, 1.05f})
            paving(x, .027f, z, 1.29f, 2.165f, tile);
        paving(0, .027f, z, .77f, 2.165f, {.90f, .86f, .77f});
    }

    for (float side : {-1.f, 1.f}) {
        planter(side * 7.6f, halfDepth - 2.7f, 2.6f, 2.6f);
        planter(side * 11.9f, halfDepth - 2.5f, 3.2f, 2.f);
        for (float z : {-23.f, -11.f, 7.f, 18.f})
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
    for (float side : {-1.f, 1.f}) {
        for (float z : {-31.f, -15.f, 10.f, 28.f})
            tree(ctx, side * (halfWidth - 3.2f), z, .92f);
        for (float x : {14.8f, 24.f, 32.f})
            tree(ctx, side * x, -halfDepth + 6.f, 1.12f);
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
        for (float x : {-24.f, -15.f, -6.f}) {
            for (float z : {-6.f, 6.f})
                ctx.addCollider({x - .24f, 0, z + fuelDepth - .30f}, {x + .24f, 5.3f + std::abs(x + 15) * .194f, z + fuelDepth + .30f});
            for (float z : {-3.6f, 3.6f})
                ctx.addCollider({x - .53f, 0, z + fuelDepth - .40f}, {x + .62f, 2, z + fuelDepth + .40f});
        }
        for (float x : {6.f, 11.f, 16.f, 21.f, 26.f})
            ctx.addCollider({x - .39f, 0, chargeDepth - 24.1f}, {x + .50f, 1.8f, chargeDepth - 23.5f});
        for (float x : {3.5f, 13.5f, 23.5f, 28.5f})
            ctx.addCollider({x - .13f, 0, chargeDepth - 25.16f}, {x + .13f, 3.9f, chargeDepth - 24.84f});
        ctx.addCollider({signX - 1.025f, 0, signZ - .375f},
                        {signX + 1.025f, 7.8f, signZ + .375f});

        scenery_ = glGenLists(1);
        glNewList(scenery_, GL_COMPILE);
        terrain(ctx);
        canopy(ctx);
        buildStaffFacilities(ctx);
        buildTankerBay(ctx);
        chargingShelter();
        buildParkedEv(ctx, 21.f, chargeDepth - 17.65f);
        buildWaitingTerrace(ctx);
        buildServiceBuilding(ctx);
        barrier(11, 0, 61);
        barrier(21, 180, 51);
        sign();
        glEndList();
    }

    void draw(const citylab::Context&) const override {
        glCallList(scenery_);
        drawServiceGlazing();
    }

private:
    GLuint scenery_ = 0;
};
}  // namespace team22

CITYLAB_REGISTER_ZONE(team22::FuelStation);
