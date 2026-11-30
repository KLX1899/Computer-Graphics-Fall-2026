#include "Forecourt.h"
#include "Drawing.h"

#include <array>

namespace team22 {
namespace {
using namespace drawing;
constexpr Color paint{.09f, .29f, .30f};
constexpr Color belt{.12f, .16f, .16f};
constexpr Color glazing{.17f, .29f, .35f};
constexpr Color rim{.70f, .73f, .71f};

void panel(glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d, Color shade) {
    const auto n = glm::normalize(glm::cross(b - a, c - a));
    color(shade);
    glBegin(GL_QUADS);
    glNormal3f(n.x, n.y, n.z);
    for (const auto& p : {a, b, c, d}) glVertex3f(p.x, p.y, p.z);
    glEnd();
}

void wheel(float side, float z) {
    glPushMatrix();
    glTranslatef(side * .819f, .345f, z);
    glRotatef(-90 * side, 0, 0, 1);
    color(belt);
    citylab::shapes::cylinder(.344f, .235f, 20);
    glTranslatef(0, .239f, 0);
    color(rim);
    citylab::shapes::disk(.239f, 20);
    glTranslatef(0, .005f, 0);
    color(belt);
    for (int spoke = 0; spoke < 5; ++spoke) {
        glPushMatrix();
        glRotatef(72.f * spoke, 0, 1, 0);
        block(0, .006f, .137f, .055f, .015f, .125f, belt);
        glPopMatrix();
    }
    color(rim);
    citylab::shapes::cylinder(.066f, .024f, 14);
    glPopMatrix();
}

void bodywork() {
    struct Section { float z, width, top; };
    constexpr std::array<Section, 5> sections{{
        {-2.16f, .71f, .71f}, {-1.72f, .91f, .805f},
        {0, .94f, .86f}, {1.70f, .91f, .83f}, {2.16f, .74f, .72f}
    }};
    for (std::size_t i = 1; i < sections.size(); ++i) {
        const auto a = sections[i - 1], b = sections[i];
        panel({-a.width,a.top,a.z},{-b.width,b.top,b.z},
              {b.width,b.top,b.z},{a.width,a.top,a.z},paint);
        panel({a.width-.08f,.30f,a.z},{a.width,a.top,a.z},
              {b.width,b.top,b.z},{b.width-.08f,.30f,b.z},paint);
        panel({-b.width+.08f,.30f,b.z},{-b.width,b.top,b.z},
              {-a.width,a.top,a.z},{-a.width+.08f,.30f,a.z},paint);
    }
    const auto first = sections.front(), last = sections.back();
    panel({first.width-.08f,.30f,first.z},{-first.width+.08f,.30f,first.z},
          {-first.width,first.top,first.z},{first.width,first.top,first.z},paint);
    panel({-last.width+.08f,.30f,last.z},{last.width-.08f,.30f,last.z},
          {last.width,last.top,last.z},{-last.width,last.top,last.z},paint);

    // Glasshouse tapers in from the body. The windshields are separate planes.
    panel({.74f,.816f,-1.13f},{-.74f,.816f,-1.13f},
          {-.61f,1.43f,-.58f},{.61f,1.43f,-.58f},glazing);
    panel({-.73f,.820f,1.46f},{.73f,.820f,1.46f},
          {.59f,1.43f,.83f},{-.59f,1.43f,.83f},glazing);
    panel({.74f,.816f,-1.13f},{.61f,1.43f,-.58f},
          {.59f,1.43f,.83f},{.73f,.820f,1.46f},glazing);
    panel({-.73f,.820f,1.46f},{-.59f,1.43f,.83f},
          {-.61f,1.43f,-.58f},{-.74f,.816f,-1.13f},glazing);
    panel({-.61f,1.43f,-.58f},{-.59f,1.43f,.83f},
          {.59f,1.43f,.83f},{.61f,1.43f,-.58f},belt);
    for (float side : {-1.f,1.f}) {
        block(side * .697f, 1.10f, .14f, .027f, .51f, .067f, belt);
        block(side * .90f, .72f, -.75f, .19f, .105f, .24f, paint);
        block(side * .943f, .75f, .38f, .037f, .029f, .19f, rim);
        luminousPanel(side * .40f, .61f, -2.165f, .41f, .071f, .032f, {.89f, .96f, 1});
        luminousPanel(side * .40f, .61f, 2.165f, .42f, .067f, .032f, {.80f, .18f, .12f});
    }
    block(0, .468f, 2.169f, .36f, .10f, .027f, rim);
}
}  // namespace

void buildParkedEv(citylab::Context& ctx, float x, float z) {
    glPushMatrix();
    glTranslatef(x, .024f, z);
    paving(0, .009f, 0, 1.98f, 4.44f, {.08f, .15f, .14f});
    bodywork();
    for (float side : {-1.f,1.f})
        for (float axle : {-1.36f, 1.33f}) wheel(side, axle);
    glPopMatrix();
    ctx.addCollider({x - 1.06f, 0, z - 2.18f}, {x + 1.06f, 1.46f, z + 2.18f});
}
}
