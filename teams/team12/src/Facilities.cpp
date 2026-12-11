#include "Facilities.h"

#include <array>
#include <citylab/Shapes.h>

#include "Geometry.h"

namespace team12 {
namespace {

constexpr float officeHeight = 3.35f;
constexpr glm::vec3 windowGlass{0.20f, 0.34f, 0.42f};
constexpr glm::vec3 glassHighlight{0.38f, 0.54f, 0.60f};
constexpr std::array<float, 2> billboardPostOffsets{-1.75f, 1.75f};
constexpr glm::vec3 billboardPostSize{0.19f, 2.64f, 0.24f};

void drawSignFace(glm::vec3 position, glm::vec2 size, float yawDegrees, GLuint texture) {
    if (texture == 0) return;

    const ScopedMatrix sign;
    glTranslatef(position.x, position.y, position.z);
    glRotatef(yawDegrees, 0.0f, 1.0f, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT);
    glEnable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glBindTexture(GL_TEXTURE_2D, texture);
    glColor3f(1.0f, 1.0f, 1.0f);
    citylab::shapes::plane(size.x, size.y);
    glPopAttrib();
}

void drawTicketOffice(const Footprint& office, GLuint sign) {
    const ScopedMatrix booth;
    glTranslatef(office.center.x, 0.0f, office.center.y);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);  // Windows face the gate path.
    const float scale = office.size.x / ticketOfficeSize.x;
    glScalef(scale, scale, scale);

    drawBox({0,0.09f,0}, {5.2f,0.18f,3.4f}, palette::concrete);
    drawBox({0,1.58f,-1.59f}, {5.2f,2.80f,0.22f}, palette::facadeWhite);
    for (const float x : {-2.49f, 2.49f}) {
        drawBox({x,1.58f,-0.01f}, {0.22f,2.80f,2.94f}, palette::facadeWhite);
    }

    // Break the storefront wall at the two recessed sales windows.
    drawBox({0,0.58f,1.58f}, {5.2f,0.80f,0.24f}, palette::facadeRed);
    drawBox({0,2.55f,1.58f}, {5.2f,0.86f,0.24f}, palette::facadeRed);
    for (const float x : {-2.43f, 0.0f, 2.43f}) {
        drawBox({x,1.55f,1.58f}, {0.34f,1.14f,0.24f}, palette::facadeRed);
    }
    for (const float x : {-1.215f, 1.215f}) {
        drawBox({x,1.55f,1.53f}, {2.09f,1.14f,0.14f}, palette::steel);
        drawBox({x,1.57f,1.61f}, {1.91f,0.96f,0.04f}, windowGlass);
        drawBox({x,1.93f,1.634f}, {1.87f,0.05f,0.01f}, glassHighlight);
        drawBox({x,1.14f,1.641f}, {0.58f,0.13f,0.018f}, palette::steel);
        drawBox({x,0.99f,1.69f}, {2.13f,0.12f,0.42f}, palette::facadeWhite);
    }

    drawBox({0,1.29f,-1.72f}, {1.17f,2.22f,0.10f}, palette::steel);
    drawBox({0,1.26f,-1.78f}, {1.00f,2.10f,0.04f}, palette::facadeRed);
    drawBox({0.36f,1.12f,-1.82f}, {0.14f,0.05f,0.07f}, palette::facadeWhite);

    drawBox({0,3.05f,0.30f}, {5.55f,0.16f,4.27f}, palette::steel);
    drawBox({0,3.24f,0.30f}, {5.55f,0.22f,4.27f}, palette::facadeRed);
    constexpr glm::vec2 signSize{2.25f, 0.5625f};
    drawSignFace({0,2.68f,1.705f}, signSize, 0.0f, sign);
    drawSignFace({2.605f,2.60f,0}, signSize, 90.0f, sign);
}

void drawEntranceBillboard(const Footprint& billboard, GLuint texture) {
    constexpr float panelY = 3.62f;
    constexpr float panelWidth = 5.4f;
    constexpr float imageAspect = 893.0f / 531.0f;
    constexpr glm::vec2 panelSize{panelWidth, panelWidth / imageAspect};

    const ScopedMatrix frame;
    glTranslatef(billboard.center.x, 0.0f, billboard.center.y);
    const float scale = billboard.size.x / entranceBillboardSize.x;
    glScalef(scale, scale, scale);
    for (const float x : billboardPostOffsets) {
        drawBox({x,0.11f,0}, {0.58f,0.22f,entranceBillboardSize.y}, palette::concrete);
        drawBox({x,0.22f + billboardPostSize.y * 0.5f,0}, billboardPostSize, palette::steel);
    }
    drawBox({0,panelY,0}, {entranceBillboardSize.x,panelSize.y + 0.20f,0.22f}, palette::steel);
    drawBox({0,panelY,0.11f}, {panelSize.x,panelSize.y,0.02f}, palette::facadeRed);
    drawSignFace({0,panelY,0.122f}, panelSize, 0.0f, texture);
}

}  // namespace

StadiumFacilities makeFacilities(const StadiumLayout& layout, citylab::Context& ctx) {
    const auto& office = layout.ticketOffice;
    const auto half = office.size * 0.5f;
    const float scale = office.size.x / ticketOfficeSize.x;
    ctx.addCollider({office.center.x - half.x, 0.0f, office.center.y - half.y},
                    {office.center.x + half.x, officeHeight * scale, office.center.y + half.y});
    const auto& billboard = layout.entranceBillboard;
    const float billboardScale = billboard.size.x / entranceBillboardSize.x;
    const auto postHalf = billboardPostSize * (0.5f * billboardScale);
    for (const float x : billboardPostOffsets) {
        const float postX = billboard.center.x + x * billboardScale;
        ctx.addCollider({postX - postHalf.x, 0.0f, billboard.center.y - postHalf.z},
                        {postX + postHalf.x, (0.22f + billboardPostSize.y) * billboardScale,
                         billboard.center.y + postHalf.z});
    }
    const citylab::TextureOptions signOptions{false, true, false};
    return {ctx.loadTexture("assets/ticket-office-sign.png", signOptions),
            ctx.loadTexture("assets/shahr-farsh-billboard.png", signOptions)};
}

void drawFacilities(const StadiumLayout& layout, const StadiumFacilities& facilities) {
    drawPad(layout.playerFacilities, previewMarkingHeight, palette::facadeWhite);
    drawPad(layout.fanShop, previewMarkingHeight, palette::facadeWhite);
    drawTicketOffice(layout.ticketOffice, facilities.ticketOfficeSign);
    drawEntranceBillboard(layout.entranceBillboard, facilities.entranceBillboardImage);
}

}  // namespace team12
