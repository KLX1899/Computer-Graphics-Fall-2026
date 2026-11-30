#pragma once

#include <citylab/CityLab.h>

namespace team22::drawing {
using Color = glm::vec3;

inline void color(Color c) {
    glColor3f(c.r, c.g, c.b);
}

inline void block(float x, float y, float z, float w, float h, float d, Color c) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(w, h, d);
    color(c);
    citylab::shapes::box(1, 1, 1);
    glPopMatrix();
}

inline void paving(float x, float y, float z, float w, float d, Color c) {
    glPushMatrix();
    glTranslatef(x, y, z);
    color(c);
    citylab::shapes::plane(w, d);
    glPopMatrix();
}
inline void luminousPanel(float x, float y, float z, float w, float h, float d, Color c) {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    block(x, y, z, w, h, d, c);
    glPopAttrib();
}

}
