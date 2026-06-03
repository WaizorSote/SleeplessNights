#include "GameState.h"

void drawGrid()
{
    GLboolean lightWasEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glLineWidth(1.4f);
    setGridCol();

    glBegin(GL_LINES);

    for (int y = ROOM_MIN; y <= ROOM_YMAX; ++y)
    {
        for (int x = ROOM_MIN; x < ROOM_XMAX; ++x)
        {
            gridLineIf(x, y, ROOM_MIN, x + 1, y, ROOM_MIN);
            gridLineIf(x, y, ROOM_ZMAX, x + 1, y, ROOM_ZMAX);
        }
    }

    for (int x = ROOM_MIN; x <= ROOM_XMAX; ++x)
    {
        for (int y = ROOM_MIN; y < ROOM_YMAX; ++y)
        {
            gridLineIf(x, y, ROOM_MIN, x, y + 1, ROOM_MIN);
            gridLineIf(x, y, ROOM_ZMAX, x, y + 1, ROOM_ZMAX);
        }
    }

    for (int z = ROOM_MIN; z <= ROOM_ZMAX; ++z)
    {
        for (int x = ROOM_MIN; x < ROOM_XMAX; ++x)
        {
            gridLineIf(x, ROOM_MIN, z, x + 1, ROOM_MIN, z);
            gridLineIf(x, ROOM_YMAX, z, x + 1, ROOM_YMAX, z);
        }
    }

    for (int x = ROOM_MIN; x <= ROOM_XMAX; ++x)
    {
        for (int z = ROOM_MIN; z < ROOM_ZMAX; ++z)
        {
            gridLineIf(x, ROOM_MIN, z, x, ROOM_MIN, z + 1);
            gridLineIf(x, ROOM_YMAX, z, x, ROOM_YMAX, z + 1);
        }
    }

    for (int z = ROOM_MIN; z <= ROOM_ZMAX; ++z)
    {
        for (int y = ROOM_MIN; y < ROOM_YMAX; ++y)
        {
            gridLineIf(ROOM_MIN, y, z, ROOM_MIN, y + 1, z);
            gridLineIf(ROOM_XMAX, y, z, ROOM_XMAX, y + 1, z);
        }
    }

    for (int y = ROOM_MIN; y <= ROOM_YMAX; ++y)
    {
        for (int z = ROOM_MIN; z < ROOM_ZMAX; ++z)
        {
            gridLineIf(ROOM_MIN, y, z, ROOM_MIN, y, z + 1);
            gridLineIf(ROOM_XMAX, y, z, ROOM_XMAX, y, z + 1);
        }
    }

    glEnd();

    glLineWidth(3.0f);
    setGridCol();

    glBegin(GL_LINES);

    gridLine(ROOM_MIN, ROOM_MIN, ROOM_MIN, ROOM_XMAX, ROOM_MIN, ROOM_MIN);
    gridLine(ROOM_XMAX, ROOM_MIN, ROOM_MIN, ROOM_XMAX, ROOM_YMAX, ROOM_MIN);
    gridLine(ROOM_XMAX, ROOM_YMAX, ROOM_MIN, ROOM_MIN, ROOM_YMAX, ROOM_MIN);
    gridLine(ROOM_MIN, ROOM_YMAX, ROOM_MIN, ROOM_MIN, ROOM_MIN, ROOM_MIN);

    gridLine(ROOM_MIN, ROOM_MIN, ROOM_ZMAX, ROOM_XMAX, ROOM_MIN, ROOM_ZMAX);
    gridLine(ROOM_XMAX, ROOM_MIN, ROOM_ZMAX, ROOM_XMAX, ROOM_YMAX, ROOM_ZMAX);
    gridLine(ROOM_XMAX, ROOM_YMAX, ROOM_ZMAX, ROOM_MIN, ROOM_YMAX, ROOM_ZMAX);
    gridLine(ROOM_MIN, ROOM_YMAX, ROOM_ZMAX, ROOM_MIN, ROOM_MIN, ROOM_ZMAX);

    gridLine(ROOM_MIN, ROOM_MIN, ROOM_MIN, ROOM_MIN, ROOM_MIN, ROOM_ZMAX);
    gridLine(ROOM_XMAX, ROOM_MIN, ROOM_MIN, ROOM_XMAX, ROOM_MIN, ROOM_ZMAX);
    gridLine(ROOM_XMAX, ROOM_YMAX, ROOM_MIN, ROOM_XMAX, ROOM_YMAX, ROOM_ZMAX);
    gridLine(ROOM_MIN, ROOM_YMAX, ROOM_MIN, ROOM_MIN, ROOM_YMAX, ROOM_ZMAX);

    glEnd();

    glLineWidth(1.0f);
    glColor3d(1.0, 1.0, 1.0);

    if (textureWasEnabled)
    {
        glEnable(GL_TEXTURE_2D);
    }

    if (lightWasEnabled)
    {
        glEnable(GL_LIGHTING);
    }
}

void drawBox(double sx, double sy, double sz)
{
    double hx = sx * 0.5;
    double hy = sy * 0.5;
    double hz = sz * 0.5;

    glBegin(GL_QUADS);

    glNormal3d(0, 0, 1);
    glVertex3d(-hx, -hy, hz);
    glVertex3d(hx, -hy, hz);
    glVertex3d(hx, hy, hz);
    glVertex3d(-hx, hy, hz);

    glNormal3d(0, 0, -1);
    glVertex3d(-hx, -hy, -hz);
    glVertex3d(-hx, hy, -hz);
    glVertex3d(hx, hy, -hz);
    glVertex3d(hx, -hy, -hz);

    glNormal3d(1, 0, 0);
    glVertex3d(hx, -hy, -hz);
    glVertex3d(hx, hy, -hz);
    glVertex3d(hx, hy, hz);
    glVertex3d(hx, -hy, hz);

    glNormal3d(-1, 0, 0);
    glVertex3d(-hx, -hy, -hz);
    glVertex3d(-hx, -hy, hz);
    glVertex3d(-hx, hy, hz);
    glVertex3d(-hx, hy, -hz);

    glNormal3d(0, 1, 0);
    glVertex3d(-hx, hy, -hz);
    glVertex3d(-hx, hy, hz);
    glVertex3d(hx, hy, hz);
    glVertex3d(hx, hy, -hz);

    glNormal3d(0, -1, 0);
    glVertex3d(-hx, -hy, -hz);
    glVertex3d(hx, -hy, -hz);
    glVertex3d(hx, -hy, hz);
    glVertex3d(-hx, -hy, hz);

    glEnd();
}

void drawBoxTex(double sx, double sy, double sz)
{
    double hx = sx * 0.5;
    double hy = sy * 0.5;
    double hz = sz * 0.5;

    glBegin(GL_QUADS);

    glNormal3d(0, 0, 1);
    glTexCoord2d(0, 0); glVertex3d(-hx, -hy, hz);
    glTexCoord2d(1, 0); glVertex3d(hx, -hy, hz);
    glTexCoord2d(1, 1); glVertex3d(hx, hy, hz);
    glTexCoord2d(0, 1); glVertex3d(-hx, hy, hz);

    glNormal3d(0, 0, -1);
    glTexCoord2d(0, 0); glVertex3d(-hx, -hy, -hz);
    glTexCoord2d(1, 0); glVertex3d(hx, -hy, -hz);
    glTexCoord2d(1, 1); glVertex3d(hx, hy, -hz);
    glTexCoord2d(0, 1); glVertex3d(-hx, hy, -hz);

    glNormal3d(1, 0, 0);
    glTexCoord2d(0, 0); glVertex3d(hx, -hy, -hz);
    glTexCoord2d(1, 0); glVertex3d(hx, hy, -hz);
    glTexCoord2d(1, 1); glVertex3d(hx, hy, hz);
    glTexCoord2d(0, 1); glVertex3d(hx, -hy, hz);

    glNormal3d(-1, 0, 0);
    glTexCoord2d(0, 0); glVertex3d(-hx, -hy, -hz);
    glTexCoord2d(1, 0); glVertex3d(-hx, hy, -hz);
    glTexCoord2d(1, 1); glVertex3d(-hx, hy, hz);
    glTexCoord2d(0, 1); glVertex3d(-hx, -hy, hz);

    glNormal3d(0, 1, 0);
    glTexCoord2d(0, 0); glVertex3d(-hx, hy, -hz);
    glTexCoord2d(1, 0); glVertex3d(hx, hy, -hz);
    glTexCoord2d(1, 1); glVertex3d(hx, hy, hz);
    glTexCoord2d(0, 1); glVertex3d(-hx, hy, hz);

    glNormal3d(0, -1, 0);
    glTexCoord2d(0, 0); glVertex3d(-hx, -hy, -hz);
    glTexCoord2d(1, 0); glVertex3d(hx, -hy, -hz);
    glTexCoord2d(1, 1); glVertex3d(hx, -hy, hz);
    glTexCoord2d(0, 1); glVertex3d(-hx, -hy, hz);

    glEnd();
}

void drawBodyBox(double sx, double sy, double sz, bool useTexture)
{
    if (useTexture)
    {
        drawBoxTex(sx, sy, sz);
    }
    else
    {
        drawBox(sx, sy, sz);
    }
}

void drawOuterBox()
{
    GLboolean lightWasEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
    GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);
    GLboolean depthMaskWasEnabled = GL_TRUE;

    glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMaskWasEnabled);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    double minX = ROOM_MIN - BOX_PAD_XY;
    double maxX = ROOM_XMAX + BOX_PAD_XY;

    double minY = ROOM_MIN - BOX_PAD_XY;
    double maxY = ROOM_YMAX + BOX_PAD_XY;

    double minZ = ROOM_FLOOR_Z - BOX_PAD_BOT;
    double maxZ = ROOM_ZMAX + BOX_PAD_TOP;

    bool cameraInsideBlackBox =
        sceneCamX >= minX && sceneCamX <= maxX &&
        sceneCamY >= minY && sceneCamY <= maxY &&
        sceneCamZ >= minZ && sceneCamZ <= maxZ;

    if (cameraInsideBlackBox)
    {

        glDisable(GL_BLEND);
        glDepthMask(GL_TRUE);
        glColor4d(0.0, 0.0, 0.0, 1.0);
    }
    else
    {

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glColor4d(0.0, 0.0, 0.0, 0.28);
    }

    double sizeX = maxX - minX;
    double sizeY = maxY - minY;
    double sizeZ = maxZ - minZ;

    double centerX = (minX + maxX) * 0.5;
    double centerY = (minY + maxY) * 0.5;
    double centerZ = (minZ + maxZ) * 0.5;

    glPushMatrix();
    glTranslated(centerX, centerY, centerZ);
    drawBox(sizeX, sizeY, sizeZ);
    glPopMatrix();

    glDepthMask(depthMaskWasEnabled);

    glColor4d(1.0, 1.0, 1.0, 1.0);

    if (blendWasEnabled)
    {
        glEnable(GL_BLEND);
    }
    else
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

    if (lightWasEnabled)
    {
        glEnable(GL_LIGHTING);
    }
    else
    {
        glDisable(GL_LIGHTING);
    }
}

void setEmit(double r, double g, double b)
{
    GLfloat emission[] =
    {
        (GLfloat)r,
        (GLfloat)g,
        (GLfloat)b,
        1.0f
    };

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
}

void resetEmit()
{
    GLfloat emission[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
}

void drawLightMark(double x, double y, double z)
{
    double savedLightX = light.x();
    double savedLightY = light.y();
    double savedLightZ = light.z();

    light.SetPosition(x, y, z);
    light.DrawLightGizmo();

    light.SetPosition(savedLightX, savedLightY, savedLightZ);
}
