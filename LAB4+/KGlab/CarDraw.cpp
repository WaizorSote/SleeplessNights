#include "GameState.h"

void drawCylY(double radius, double width, int segments = 32)
{
    double halfW = width * 0.5;

    glBegin(GL_QUAD_STRIP);

    for (int i = 0; i <= segments; ++i)
    {
        double a = 2.0 * PI * i / segments;

        double x = radius * cos(a);
        double z = radius * sin(a);

        glNormal3d(cos(a), 0.0, sin(a));

        glVertex3d(x, -halfW, z);
        glVertex3d(x, halfW, z);
    }

    glEnd();

    glBegin(GL_TRIANGLE_FAN);

    glNormal3d(0, 1, 0);
    glVertex3d(0, halfW, 0);

    for (int i = 0; i <= segments; ++i)
    {
        double a = 2.0 * PI * i / segments;
        glVertex3d(radius * cos(a), halfW, radius * sin(a));
    }

    glEnd();

    glBegin(GL_TRIANGLE_FAN);

    glNormal3d(0, -1, 0);
    glVertex3d(0, -halfW, 0);

    for (int i = segments; i >= 0; --i)
    {
        double a = 2.0 * PI * i / segments;
        glVertex3d(radius * cos(a), -halfW, radius * sin(a));
    }

    glEnd();
}

void drawWheelMark(double radius, double width)
{
    double halfW = width * 0.5 + 0.004;

    GLboolean lightWasEnabled = glIsEnabled(GL_LIGHTING);

    if (lightWasEnabled)
    {
        glDisable(GL_LIGHTING);
    }

    glLineWidth(3.0f);
    glColor4d(0.95, 0.95, 0.95, modelAlpha());

    glBegin(GL_LINES);

    glVertex3d(0.0, halfW, 0.0);
    glVertex3d(radius * 0.85, halfW, 0.0);

    glVertex3d(0.0, -halfW, 0.0);
    glVertex3d(radius * 0.85, -halfW, 0.0);

    glEnd();

    glLineWidth(1.0f);

    if (lightWasEnabled)
    {
        glEnable(GL_LIGHTING);
    }
}

void drawWheel(double radius, double width, bool steer, bool drawSpinMarkFlag)
{
    glPushMatrix();

    if (steer)
    {
        glRotated(steerDeg, 0.0, 0.0, 1.0);
    }

    glRotated(wheelDeg, 0.0, 1.0, 0.0);

    glDisable(GL_TEXTURE_2D);

    glColor4d(0.07, 0.07, 0.07, modelAlpha());
    drawCylY(radius, width, 36);

    glColor4d(0.75, 0.75, 0.75, modelAlpha());
    drawCylY(0.075, width + 0.015, 24);

    if (drawSpinMarkFlag)
    {
        drawWheelMark(radius, width);
    }

    glPopMatrix();
}

void drawGlow(double x, double y, double z, double sx, double sy, double sz, double r, double g, double b, double a)
{
    GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);

    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    glDepthMask(GL_FALSE);
    glColor4d(r, g, b, a);

    glPushMatrix();
    glTranslated(x, y, z);
    drawBox(sx, sy, sz);
    glPopMatrix();

    glDepthMask(GL_TRUE);

    if (!blendWasEnabled)
    {
        glDisable(GL_BLEND);
    }

    if (lightingWasEnabled)
    {
        glEnable(GL_LIGHTING);
    }

    glColor4d(1.0, 1.0, 1.0, 1.0);
}

void drawCarColor(double bodyR, double bodyG, double bodyB, bool useBodyTexture)
{
    const double wheelRadius = 0.20;
    const double wheelWidth = 0.14;
    const double cabinX = -0.12;

    GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);

    bool bodyTextureEnabled = useBodyTexture && texOn;
    bool cassiniBodyTextureEnabled = playerCassiniOn && texOn;
    bool bodyGeometryTextureCoordsEnabled = bodyTextureEnabled || cassiniBodyTextureEnabled;

    if (cassiniBodyTextureEnabled)
    {
        glDisable(GL_TEXTURE_2D);

        cassiniSh.UseShader();

        loc = glGetUniformLocationARB(cassiniSh.program, "Time");
        glUniform1fARB(loc, (float)tFull);

        loc = glGetUniformLocationARB(cassiniSh.program, "size");
        glUniform2fARB(loc, 100.0f, 100.0f);
    }
    else if (bodyTextureEnabled)
    {
        Shader::DontUseShaders();

        glEnable(GL_TEXTURE_2D);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glActiveTexture(GL_TEXTURE0);
        vbTex.Bind();
    }
    else
    {
        Shader::DontUseShaders();
        glDisable(GL_TEXTURE_2D);
    }

    if (cassiniBodyTextureEnabled && fullCassiniOn)
    {
        glColor4d(1.0, 1.0, 1.0, modelAlpha());
    }
    else
    {
        glColor4d(bodyR, bodyG, bodyB, modelAlpha());
    }

    glPushMatrix();
    glTranslated(0.0, 0.0, 0.38);
    drawBodyBox(1.90, 0.90, 0.36, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX - 0.05, 0.36, 0.62);
    drawBodyBox(0.86, 0.08, 0.12, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX - 0.05, -0.36, 0.62);
    drawBodyBox(0.86, 0.08, 0.12, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX - 0.05, 0.36, 0.82);
    drawBodyBox(0.86, 0.08, 0.12, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX - 0.05, -0.36, 0.82);
    drawBodyBox(0.86, 0.08, 0.12, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX - 0.50, 0.31, 0.72);
    drawBodyBox(0.08, 0.10, 0.32, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX - 0.50, -0.31, 0.72);
    drawBodyBox(0.08, 0.10, 0.32, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX - 0.50, 0.0, 0.59);
    drawBodyBox(0.08, 0.72, 0.08, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX - 0.50, 0.0, 0.85);
    drawBodyBox(0.08, 0.72, 0.08, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX + 0.38, 0.32, 0.72);
    drawBodyBox(0.08, 0.08, 0.32, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX + 0.38, -0.32, 0.72);
    drawBodyBox(0.08, 0.08, 0.32, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX - 0.05, 0.0, 0.91);
    drawBodyBox(0.92, 0.72, 0.08, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(1.0, 0.0, 0.24);
    drawBodyBox(0.08, 0.82, 0.12, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    glPushMatrix();
    glTranslated(-1.0, 0.0, 0.24);
    drawBodyBox(0.08, 0.82, 0.12, bodyGeometryTextureCoordsEnabled);
    glPopMatrix();

    Shader::DontUseShaders();

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);

    glColor4d(1.0, 0.98, 0.70, modelAlpha());
    setEmit(0.95, 0.85, 0.20);

    glPushMatrix();
    glTranslated(0.975, 0.25, 0.42);
    drawBox(0.05, 0.12, 0.08);
    glPopMatrix();

    glPushMatrix();
    glTranslated(0.975, -0.25, 0.42);
    drawBox(0.05, 0.12, 0.08);
    glPopMatrix();

    resetEmit();

    drawGlow(1.00, 0.25, 0.42, 0.10, 0.18, 0.12, 1.0, 0.95, 0.45, 0.22);
    drawGlow(1.00, -0.25, 0.42, 0.10, 0.18, 0.12, 1.0, 0.95, 0.45, 0.22);

    glColor4d(1.0, 0.15, 0.10, modelAlpha());
    setEmit(0.85, 0.05, 0.02);

    glPushMatrix();
    glTranslated(-0.975, 0.25, 0.42);
    drawBox(0.05, 0.12, 0.08);
    glPopMatrix();

    glPushMatrix();
    glTranslated(-0.975, -0.25, 0.42);
    drawBox(0.05, 0.12, 0.08);
    glPopMatrix();

    resetEmit();

    drawGlow(-1.00, 0.25, 0.42, 0.08, 0.16, 0.10, 1.0, 0.10, 0.05, 0.18);
    drawGlow(-1.00, -0.25, 0.42, 0.08, 0.16, 0.10, 1.0, 0.10, 0.05, 0.18);

    glPushMatrix();
    glTranslated(0.58, 0.52, wheelRadius);
    drawWheel(wheelRadius, wheelWidth, true, false);
    glPopMatrix();

    glPushMatrix();
    glTranslated(0.58, -0.52, wheelRadius);
    drawWheel(wheelRadius, wheelWidth, true, false);
    glPopMatrix();

    glPushMatrix();
    glTranslated(-0.58, 0.52, wheelRadius);
    drawWheel(wheelRadius, wheelWidth, false, false);
    glPopMatrix();

    glPushMatrix();
    glTranslated(-0.58, -0.52, wheelRadius);
    drawWheel(wheelRadius, wheelWidth, false, true);
    glPopMatrix();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glColor4d(0.55, 0.82, 0.95, alphaOn ? 0.12 : 0.25);

    glPushMatrix();
    glTranslated(cabinX - 0.08, 0.375, 0.72);
    drawBox(0.58, 0.02, 0.16);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX - 0.08, -0.375, 0.72);
    drawBox(0.58, 0.02, 0.16);
    glPopMatrix();

    glPushMatrix();
    glTranslated(cabinX - 0.545, 0.0, 0.72);
    drawBox(0.025, 0.46, 0.18);
    glPopMatrix();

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

    glColor4d(1.0, 1.0, 1.0, 1.0);
}

void drawEnemyDriver()
{
    if (!texOn)
    {
        return;
    }

    GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
    GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);

    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glActiveTexture(GL_TEXTURE0);
    vbTex.Bind();

    glColor4d(1.0, 1.0, 1.0, modelAlpha());

    glPushMatrix();

    glTranslated(-0.12, 0.0, 0.73);
    glRotated(90.0, 1.0, 0.0, 0.0);
    glRotated(90.0, 0.0, 1.0, 0.0);

    glBegin(GL_QUADS);

    glNormal3d(0.0, 0.0, 1.0);

    glTexCoord2d(0.0, 0.0);
    glVertex3d(-0.22, -0.22, 0.0);

    glTexCoord2d(1.0, 0.0);
    glVertex3d(0.22, -0.22, 0.0);

    glTexCoord2d(1.0, 1.0);
    glVertex3d(0.22, 0.22, 0.0);

    glTexCoord2d(0.0, 1.0);
    glVertex3d(-0.22, 0.22, 0.0);

    glEnd();

    glPopMatrix();

    glBindTexture(GL_TEXTURE_2D, 0);

    if (!blendWasEnabled)
    {
        glDisable(GL_BLEND);
    }

    if (!textureWasEnabled)
    {
        glDisable(GL_TEXTURE_2D);
    }

    if (lightingWasEnabled)
    {
        glEnable(GL_LIGHTING);
    }
}

void drawDriverMonke()
{
    GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
    GLboolean colorMaterialWasEnabled = glIsEnabled(GL_COLOR_MATERIAL);

    Shader::DontUseShaders();

    if (lightOn)
    {
        glEnable(GL_LIGHTING);
    }
    else
    {
        glDisable(GL_LIGHTING);
    }

    if (texOn)
    {
        glEnable(GL_TEXTURE_2D);
        glActiveTexture(GL_TEXTURE0);
        monkeyTex.Bind();
    }
    else
    {
        glDisable(GL_TEXTURE_2D);
    }

    glColor4d(1.0, 1.0, 1.0, modelAlpha());

    GLfloat specular[] = { 0.30f, 0.30f, 0.30f, 1.0f };
    GLfloat emission[] = { 0.0f, 0.0f, 0.0f, 1.0f };

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 48.0f);

    glPushMatrix();

    glTranslated(-0.54, 0.12, 0.72);

    glRotated(-90.0, 0.0, 0.0, 1.0);

    glScaled(0.04125, 0.04125, 0.04125);

    monkeyObj.Draw();

    glPopMatrix();

    glBindTexture(GL_TEXTURE_2D, 0);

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

    glColor4d(1.0, 1.0, 1.0, 1.0);
}

void drawMonkeCells()
{
    if (goldMonkes.empty() || gameEnd)
    {
        return;
    }

    GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);

    Shader::DontUseShaders();
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glLineWidth(3.0f);
    glColor4d(1.0, 0.88, 0.08, 1.0);

    glBegin(GL_LINES);

    for (size_t i = 0; i < goldMonkes.size(); ++i)
    {
        double cellX = floor(goldMonkes[i].x);
        double cellY = floor(goldMonkes[i].y);
        double z = ROOM_MIN + 0.01;

        glVertex3d(cellX, cellY, z);
        glVertex3d(cellX + 1, cellY, z);

        glVertex3d(cellX + 1, cellY, z);
        glVertex3d(cellX + 1, cellY + 1, z);

        glVertex3d(cellX + 1, cellY + 1, z);
        glVertex3d(cellX, cellY + 1, z);

        glVertex3d(cellX, cellY + 1, z);
        glVertex3d(cellX, cellY, z);
    }

    glEnd();

    glLineWidth(1.0f);
    glColor4d(1.0, 1.0, 1.0, 1.0);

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

void drawGoldMonkes()
{
    if (goldMonkes.empty())
    {
        return;
    }

    GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
    GLboolean colorMaterialWasEnabled = glIsEnabled(GL_COLOR_MATERIAL);
    GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);
    GLboolean depthMaskWasEnabled = GL_TRUE;

    glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMaskWasEnabled);

    Shader::DontUseShaders();

    if (lightOn)
    {
        glEnable(GL_LIGHTING);
    }
    else
    {
        glDisable(GL_LIGHTING);
    }

    glDisable(GL_TEXTURE_2D);

    if (alphaOn)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
    }

    GLint loc = -1;

    GLfloat ambient[] = { 0.42f, 0.30f, 0.04f, 1.0f };
    GLfloat diffuse[] = { 1.00f, 0.74f, 0.12f, 1.0f };
    GLfloat specular[] = { 1.00f, 0.92f, 0.45f, 1.0f };
    GLfloat emission[] = { 0.20f, 0.13f, 0.01f, 1.0f };

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 128.0f);

    if (texOn)
    {
        cassiniSh.UseShader();

        loc = glGetUniformLocationARB(cassiniSh.program, "Time");
        glUniform1fARB(loc, (float)tFull);

        loc = glGetUniformLocationARB(cassiniSh.program, "size");
        glUniform2fARB(loc, 100.0f, 100.0f);
    }
    else
    {
        Shader::DontUseShaders();
        glDisable(GL_TEXTURE_2D);
    }

    for (size_t i = 0; i < goldMonkes.size(); ++i)
    {
        double pulse = 0.5 + 0.5 * sin(tFull * 5.0 + i);

        glColor4d(1.0, 0.82 + 0.12 * pulse, 0.22, modelAlpha());

        glPushMatrix();
        glTranslated(goldMonkes[i].x, goldMonkes[i].y, goldMonkes[i].z);
        glRotated(goldMonkes[i].angleDeg + tFull * 25.0, 0.0, 0.0, 1.0);
        glScaled(MONKE_SCL, MONKE_SCL, MONKE_SCL);
        monkeyObj.Draw();
        glPopMatrix();
    }

    Shader::DontUseShaders();
    resetEmit();

    if (alphaOn)
    {
        glDepthMask(depthMaskWasEnabled);

        if (blendWasEnabled)
        {
            glEnable(GL_BLEND);
        }
        else
        {
            glDisable(GL_BLEND);
        }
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

    glColor4d(1.0, 1.0, 1.0, 1.0);
}

void setupCarMat()
{
    GLfloat ambient[] = { 0.22f, 0.22f, 0.22f, 1.0f };
    GLfloat diffuse[] = { 0.88f, 0.88f, 0.88f, 1.0f };
    GLfloat specular[] = { 0.92f, 0.92f, 0.92f, 1.0f };
    GLfloat emission[] = { 0.0f, 0.0f, 0.0f, 1.0f };

    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 108.0f);
}

void useCarPhong()
{
    phongSh.UseShader();

    GLint loc = -1;

    float light_pos[4] =
    {
        (float)light.x(),
        (float)light.y(),
        (float)light.z(),
        1.0f
    };

    float light_pos_v[4];

    matMul<float, 1, 4, 4, 4>(light_pos, viewMat, light_pos_v);

    loc = glGetUniformLocationARB(phongSh.program, "Ia");
    glUniform3fARB(loc, 1.0f, 1.0f, 1.0f);

    loc = glGetUniformLocationARB(phongSh.program, "Id");
    glUniform3fARB(loc, 1.0f, 1.0f, 1.0f);

    loc = glGetUniformLocationARB(phongSh.program, "Is");
    glUniform3fARB(loc, 1.0f, 1.0f, 1.0f);

    loc = glGetUniformLocationARB(phongSh.program, "ma");
    glUniform3fARB(loc, 0.1f, 0.1f, 0.1f);

    loc = glGetUniformLocationARB(phongSh.program, "md");
    glUniform3fARB(loc, 0.6f, 0.6f, 0.6f);

    loc = glGetUniformLocationARB(phongSh.program, "ms");
    glUniform4fARB(loc, 0.0f, 1.0f, 0.0f, 300.0f);

    loc = glGetUniformLocationARB(phongSh.program, "light_pos_v");
    glUniform3fvARB(loc, 1, light_pos_v);
}

void drawPlayerCar()
{
    if (inv)
    {
        setEmit(0.75, 0.62, 0.02);
        drawCarColor(1.0, 0.82, 0.02, false);
        resetEmit();

        drawGlow(
            0.0,
            0.0,
            0.36,
            1.80,
            0.95,
            0.48,
            1.0,
            0.82,
            0.02,
            0.08
        );

        return;
    }

    playerCassiniOn = false;
    fullCassiniOn = false;
    drawCarColor(0.55, 0.12, 0.12, false);
}

void drawEnemies()
{
    double savedWheelSpinDeg = wheelDeg;
    double savedFrontWheelSteerDeg = steerDeg;

    GLboolean colorMaterialWasEnabled = glIsEnabled(GL_COLOR_MATERIAL);

    glEnable(GL_COLOR_MATERIAL);
    setupCarMat();

    for (size_t i = 0; i < enemyCars.size(); ++i)
    {
        wheelDeg = enemyCars[i].wheelDeg;
        steerDeg = 0.0;

        glPushMatrix();
        glTranslated(enemyCars[i].x, enemyCars[i].y, 0.0);
        glRotated(enemyCars[i].angleDeg, 0.0, 0.0, 1.0);
        glScaled(CAR_SCL, CAR_SCL, CAR_SCL);

        playerCassiniOn = false;
        fullCassiniOn = false;
        drawCarColor(enemyCars[i].r, enemyCars[i].g, enemyCars[i].b, true);

        drawEnemyDriver();

        glPopMatrix();
    }

    setupCarMat();

    if (!colorMaterialWasEnabled)
    {
        glDisable(GL_COLOR_MATERIAL);
    }

    wheelDeg = savedWheelSpinDeg;
    steerDeg = savedFrontWheelSteerDeg;
}
