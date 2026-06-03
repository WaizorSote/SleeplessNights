#include "GameState.h"

void drawStar(double radiusOuter, double radiusInner, double alphaValue)
{
    const int rays = 5;

    glBegin(GL_TRIANGLE_FAN);
    glVertex3d(0.0, 0.0, 0.0);

    for (int i = 0; i <= rays * 2; ++i)
    {
        double a = PI * i / rays;
        double radius = (i % 2 == 0) ? radiusOuter : radiusInner;
        glVertex3d(cos(a) * radius, sin(a) * radius, 0.0);
    }

    glEnd();
}

void drawGhosts()
{
    if (carGhosts.empty())
    {
        return;
    }

    GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
    GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);
    GLboolean colorMaterialWasEnabled = glIsEnabled(GL_COLOR_MATERIAL);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    if (lightOn)
    {
        glEnable(GL_LIGHTING);
    }
    else
    {
        glDisable(GL_LIGHTING);
    }

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_COLOR_MATERIAL);
    setupCarMat();

    for (size_t i = 0; i < carGhosts.size(); ++i)
    {
        double age = tFull - carGhosts[i].birthTime;
        double t = clampD(age / GHOST_LIFE, 0.0, 1.0);
        double ghostAlpha = (1.0 - t) * 0.24;

        modelAlphaOverride = ghostAlpha;

        glPushMatrix();
        glTranslated(carGhosts[i].x, carGhosts[i].y, carGhosts[i].z);
        glRotated(carGhosts[i].angleDeg, 0.0, 0.0, 1.0);
        glScaled(CAR_SCL, CAR_SCL, CAR_SCL);

        setEmit(0.18, 0.14, 0.02);
        drawCarColor(1.0, 0.82, 0.02, false);
        resetEmit();

        glPopMatrix();
    }

    modelAlphaOverride = -1.0;
    glDepthMask(GL_TRUE);

    if (!blendWasEnabled)
    {
        glDisable(GL_BLEND);
    }

    if (!colorMaterialWasEnabled)
    {
        glDisable(GL_COLOR_MATERIAL);
    }

    if (textureWasEnabled)
    {
        glEnable(GL_TEXTURE_2D);
    }
    else
    {
        glDisable(GL_TEXTURE_2D);
    }

    if (lightingWasEnabled)
    {
        glEnable(GL_LIGHTING);
    }
    else
    {
        glDisable(GL_LIGHTING);
    }
}

void drawBooms()
{
    if (boomStars.empty())
    {
        return;
    }

    GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
    GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);

    for (size_t i = 0; i < boomStars.size(); ++i)
    {
        double age = tFull - boomStars[i].birthTime;
        double t = clampD(age / BOOM_LIFE, 0.0, 1.0);
        double alphaValue = (1.0 - t) * 0.95;

        double px = boomStars[i].x + boomStars[i].vx * age;
        double py = boomStars[i].y + boomStars[i].vy * age;
        double pz = boomStars[i].z + boomStars[i].vz * age - 0.9 * age * age;

        if (pz < 0.02)
        {
            pz = 0.02;
        }

        double size = boomStars[i].size * (1.0 + 0.65 * t);
        double rotation = boomStars[i].rotationDeg + boomStars[i].spinDegPerSecond * age;

        glPushMatrix();
        glTranslated(px, py, pz);
        glRotated(rotation, 0.0, 0.0, 1.0);

        glColor4d(boomStars[i].r, boomStars[i].g, boomStars[i].b, alphaValue);
        drawStar(size, size * 0.42, alphaValue);

        glColor4d(1.0, 0.98, 0.65, alphaValue * 0.55);
        drawStar(size * 0.50, size * 0.20, alphaValue * 0.55);

        glPopMatrix();
    }

    glDepthMask(GL_TRUE);

    if (!blendWasEnabled)
    {
        glDisable(GL_BLEND);
    }

    if (textureWasEnabled)
    {
        glEnable(GL_TEXTURE_2D);
    }
    else
    {
        glDisable(GL_TEXTURE_2D);
    }

    if (lightingWasEnabled)
    {
        glEnable(GL_LIGHTING);
    }
    else
    {
        glDisable(GL_LIGHTING);
    }

    glColor4d(1.0, 1.0, 1.0, 1.0);
}

void drawRing(double innerRadius, double outerRadius, int segments = 64)
{
    glBegin(GL_TRIANGLE_STRIP);

    for (int i = 0; i <= segments; ++i)
    {
        double a = 2.0 * PI * i / segments;
        double ca = cos(a);
        double sa = sin(a);

        glVertex3d(ca * outerRadius, sa * outerRadius, 0.0);
        glVertex3d(ca * innerRadius, sa * innerRadius, 0.0);
    }

    glEnd();
}

void drawMonkeRings()
{
    if (monkeRings.empty())
    {
        return;
    }

    GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
    GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);

    Shader::DontUseShaders();
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    for (size_t i = 0; i < monkeRings.size(); ++i)
    {
        double age = tFull - monkeRings[i].birthTime;
        double t = clampD(age / MONKE_RING_LIFE, 0.0, 1.0);

        double baseRadius = MONKE_RING_R0 + (MONKE_RING_R1 - MONKE_RING_R0) * t;
        double ringThickness = 0.08 * (1.0 - 0.45 * t);
        double alphaValue = (1.0 - t) * 0.85;

        glPushMatrix();
        glTranslated(monkeRings[i].x, monkeRings[i].y, monkeRings[i].z);

        glColor4d(1.0, 0.92, 0.18, alphaValue);
        drawRing(
            ((baseRadius - ringThickness) > 0.0 ? (baseRadius - ringThickness) : 0.0),
            baseRadius + ringThickness,
            72
        );

        glColor4d(1.0, 0.82, 0.05, alphaValue * 0.70);
        drawRing(
            (((baseRadius * 0.65) - ringThickness * 0.80) > 0.0 ? ((baseRadius * 0.65) - ringThickness * 0.80) : 0.0),
            (baseRadius * 0.65) + ringThickness * 0.80,
            72
        );

        glPopMatrix();
    }

    glDepthMask(GL_TRUE);
    glColor4d(1.0, 1.0, 1.0, 1.0);

    if (!blendWasEnabled)
    {
        glDisable(GL_BLEND);
    }

    if (textureWasEnabled)
    {
        glEnable(GL_TEXTURE_2D);
    }
    else
    {
        glDisable(GL_TEXTURE_2D);
    }

    if (lightingWasEnabled)
    {
        glEnable(GL_LIGHTING);
    }
    else
    {
        glDisable(GL_LIGHTING);
    }
}

void drawFireDisk(double cx, double cy, double cz, double radius, double alphaValue)
{
    const int segments = 18;

    glBegin(GL_TRIANGLE_FAN);

    glColor4d(1.0, 0.45, 0.0, alphaValue * 0.65);
    glVertex3d(cx, cy, cz);

    for (int i = 0; i <= segments; ++i)
    {
        double a = 2.0 * PI * i / segments;
        double x = cx + cos(a) * radius;
        double y = cy + sin(a) * radius;

        glColor4d(0.95, 0.05, 0.0, 0.0);
        glVertex3d(x, y, cz);
    }

    glEnd();

    glBegin(GL_TRIANGLE_FAN);

    glColor4d(1.0, 0.95, 0.2, alphaValue);
    glVertex3d(cx, cy, cz + 0.002);

    for (int i = 0; i <= segments; ++i)
    {
        double a = 2.0 * PI * i / segments;
        double x = cx + cos(a) * radius * 0.55;
        double y = cy + sin(a) * radius * 0.55;

        glColor4d(1.0, 0.55, 0.0, 0.0);
        glVertex3d(x, y, cz + 0.002);
    }

    glEnd();
}

void drawFire()
{
    if (fireMarks.empty())
    {
        return;
    }

    GLboolean lightWasEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
    GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    glDepthMask(GL_FALSE);

    for (size_t i = 0; i < fireMarks.size(); ++i)
    {
        double age = tFull - fireMarks[i].birthTime;
        double t = age / FIRE_LIFE;

        if (t < 0.0)
        {
            t = 0.0;
        }

        if (t > 1.0)
        {
            t = 1.0;
        }

        double alphaValue = (1.0 - t) * 0.95;
        double radius = fireMarks[i].size * (1.0 + 0.80 * t);

        drawFireDisk(
            fireMarks[i].x,
            fireMarks[i].y,
            fireMarks[i].z,
            radius,
            alphaValue
        );
    }

    glDepthMask(GL_TRUE);

    if (!blendWasEnabled)
    {
        glDisable(GL_BLEND);
    }

    if (textureWasEnabled)
    {
        glEnable(GL_TEXTURE_2D);
    }

    if (lightWasEnabled)
    {
        glEnable(GL_LIGHTING);
    }
}
