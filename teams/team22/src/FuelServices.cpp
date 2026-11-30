#include "FuelServices.h"
#include "Drawing.h"
#include "PersianSign.h"

namespace team22 {
namespace {
using namespace drawing;
constexpr Color steel{.12f, .16f, .17f};
constexpr Color ivory{.93f, .91f, .83f};
constexpr Color jade{.07f, .44f, .36f};
constexpr Color amber{1.f, .61f, .16f};
constexpr Color oak{.62f, .43f, .26f};
constexpr float officeX = -13.6f;
constexpr float officeZ = -17.5f;

void officeSolid(citylab::Context& ctx, float x, float y, float z,
                 float w, float h, float d, Color shade) {
    block(x, y, z, w, h, d, shade);
    const glm::vec3 center{x + officeX, y, z + officeZ}, half{w / 2, h / 2, d / 2};
    ctx.addCollider(center - half, center + half);
}

void attendant(citylab::Context& ctx, float x, float y, float z, float yaw) {
    constexpr Color uniform{.18f, .31f, .29f};
    constexpr Color skin{.63f, .44f, .32f};
    constexpr Color vest{.96f, .57f, .16f};
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(yaw, 0, 1, 0);
    for (float side : {-1.f, 1.f}) {
        block(side * .10f, .39f, 0, .155f, .65f, .17f, uniform);
        block(side * .10f, .065f, .035f, .165f, .13f, .27f, steel);
        glPushMatrix();
        glTranslatef(side * .256f, 1.07f, .018f);
        glRotatef(side * 14.f, 0, 0, 1);
        block(0, .09f, 0, .105f, .35f, .128f, uniform);
        block(0, -.10f, 0, .087f, .10f, .095f, skin);
        glPopMatrix();
    }
    block(0, 1.02f, 0, .40f, .51f, .235f, vest);
    block(0, .965f, .121f, .38f, .045f, .014f, ivory);
    block(-.105f, 1.17f, .123f, .10f, .048f, .012f, ivory);
    block(0, 1.308f, 0, .10f, .14f, .10f, skin);
    glPushMatrix();
    glTranslatef(0, 1.47f, 0);
    glScalef(.126f, .156f, .119f);
    color(skin);
    citylab::shapes::sphere(1, 8, 5);
    glPopMatrix();
    block(0, 1.62f, 0, .242f, .074f, .235f, jade);
    block(0, 1.586f, .103f, .245f, .028f, .135f, jade);
    glPopMatrix();
    ctx.addCollider({x - .30f, y, z - .25f}, {x + .30f, y + 1.66f, z + .25f});
}

void office(citylab::Context& ctx) {
    glPushMatrix();
    glTranslatef(officeX, 0, officeZ);
    officeSolid(ctx, 0, .075f, 0, 7.8f, .15f, 6.3f, ivory);
    officeSolid(ctx, 0, 1.72f, -2.91f, 7.6f, 3.14f, .24f, ivory);
    for (float side : {-1.f, 1.f})
        officeSolid(ctx, side * 3.70f, 1.72f, 0, .20f, 3.14f, 5.94f, ivory);
    officeSolid(ctx, -2.14f, 1.44f, 2.92f, 3.19f, 2.58f, .23f, ivory);
    officeSolid(ctx, 2.95f, 1.44f, 2.92f, 1.41f, 2.58f, .23f, ivory);
    officeSolid(ctx, 0, 2.875f, 2.92f, 7.6f, .30f, .23f, jade);
    officeSolid(ctx, 0, 3.27f, 0, 8.00f, .24f, 6.35f, ivory);
    block(0, 3.20f, 3.18f, 7.95f, .24f, .17f, jade);
    block(-2.16f, 1.74f, 3.047f, 2.58f, 1.16f, .06f, steel);
    for (float x : {-2.83f, -1.49f})
        block(x, 1.75f, 3.087f, 1.23f, 1.035f, .06f, {.28f, .52f, .54f});
    for (float x : {-.50f, 2.19f})
        block(x, 1.43f, 3.015f, .10f, 2.58f, .19f, steel);
    persianSign(Notice::office, .85f, 2.88f, 3.044f, 3.08f, .205f, ivory);

    officeSolid(ctx, -.71f, .54f, -1.61f, 2.66f, .78f, .91f, oak);
    block(-.71f, .976f, -1.61f, 2.75f, .09f, .98f, steel);
    block(-1.40f, 1.18f, -1.77f, .53f, .33f, .13f, steel);
    block(-1.40f, 1.18f, -1.694f, .46f, .24f, .019f, jade);
    block(.16f, 1.02f, -1.41f, .26f, .012f, .22f, ivory);
    officeSolid(ctx, -2.98f, 1.07f, -1.46f, .81f, 1.82f, 1.98f, steel);
    for (float z : {-1.93f, -.99f})
        block(-2.562f, 1.05f, z, .028f, 1.70f, .86f, jade);
    luminousPanel(.53f, 3.125f, -.63f, 3.18f, .055f, .22f, {1, .9f, .73f});
    glPopMatrix();

    paving(-8.05f, .029f, -13.5f, 13.7f, 2.03f, {.75f, .73f, .66f});
    attendant(ctx, officeX + 1.70f, .15f, officeZ - .67f, -20);
}

}  // namespace

void buildStaffFacilities(citylab::Context& ctx) {
    office(ctx);
    attendant(ctx, -7.75f, .02f, 22.20f, 18);
    constexpr float markerX = -8.90f, markerZ = 22.84f;
    block(markerX, 1.03f, markerZ, .074f, 1.93f, .089f, steel);
    block(markerX, 2.035f, markerZ, 1.24f, .24f, .09f, jade);
    persianSign(Notice::staff, markerX, 2.034f, markerZ + .051f, 1.11f, .15f, ivory);
    ctx.addCollider({markerX - .04f, .065f, markerZ - .05f},
                    {markerX + .04f, 2.16f, markerZ + .05f});
}
void buildTankerBay(citylab::Context& ctx) {
    constexpr float x = -27.65f, z = -17.5f;
    paving(x, .024f, z, 7.15f, 18.5f, {.42f, .43f, .42f});
    for (float side : {-1.f, 1.f}) {
        paving(x + side * 3.50f, .027f, z, .13f, 18.5f, amber);
        for (int i = 0; i < 10; ++i) {
            glPushMatrix();
            glTranslatef(x + side * 3.05f, .031f, z - 7.85f + i * 1.64f);
            glRotatef(side * 32.f, 0, 1, 0);
            paving(0, 0, 0, .135f, .91f, amber);
            glPopMatrix();
        }
    }
    paving(x, .029f, z - 9.18f, 7.1f, .14f, amber);

    // Low access island and capped, color-coded delivery covers.
    block(-22.8f, .09f, -21.05f, 2.55f, .18f, 5.65f, ivory);
    for (int i = 0; i < 3; ++i) {
        glPushMatrix();
        glTranslatef(-22.78f, .18f, -22.60f + i * 1.42f);
        color(steel);
        citylab::shapes::cylinder(.40f, .040f, 12);
        glTranslatef(0, .043f, 0);
        color(i == 2 ? jade : amber);
        citylab::shapes::disk(.25f, 12);
        glPopMatrix();
    }
    for (float stopZ : {-23.85f, -18.35f}) {
        block(-21.78f, .52f, stopZ, .13f, .80f, .13f, steel);
        block(-21.78f, .70f, stopZ, .15f, .17f, .15f, amber);
        ctx.addCollider({-21.86f, .18f, stopZ - .075f}, {-21.70f, .92f, stopZ + .075f});
    }

    constexpr float signX = -33.15f, signZ = -11.15f;
    for (float side : {-1.f, 1.f}) {
        block(signX + side * 1.32f, 1.19f, signZ, .11f, 2.20f, .125f, steel);
        ctx.addCollider({signX + side * 1.32f - .06f, 0, signZ - .07f},
                        {signX + side * 1.32f + .06f, 2.30f, signZ + .07f});
    }
    block(signX, 2.14f, signZ, 3.39f, .92f, .14f, steel);
    block(signX, 2.17f, signZ + .077f, 3.22f, .78f, .017f, amber);
    persianSign(Notice::tanker, signX, 2.31f, signZ + .089f, 3.02f, .235f, steel);
    persianSign(Notice::noParking, signX, 1.995f, signZ + .089f, 2.94f, .205f, steel);
}
}
