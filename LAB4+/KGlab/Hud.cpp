#include "GameState.h"

void drawTextBg(int x, int y, int w, int h)
{
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);

    glDisable(GL_TEXTURE_2D);

    glColor4d(1.0, 1.0, 1.0, TEXT_BG_A);

    glBegin(GL_QUADS);

    glVertex2i(x, y);
    glVertex2i(x + w, y);
    glVertex2i(x + w, y + h);
    glVertex2i(x, y + h);

    glEnd();

    if (textureWasEnabled)
    {
        glEnable(GL_TEXTURE_2D);
    }
}

void drawRect2D(int x, int y, int w, int h, double r, double g, double b, double a)
{
    glColor4d(r, g, b, a);

    glBegin(GL_QUADS);

    glVertex2i(x, y);
    glVertex2i(x + w, y);
    glVertex2i(x + w, y + h);
    glVertex2i(x, y + h);

    glEnd();
}

void drawHud()
{
    GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    GLboolean depthWasEnabled = glIsEnabled(GL_DEPTH_TEST);
    GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);

    Shader::DontUseShaders();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();

    glOrtho(0, gl.getWidth() - 1, 0, gl.getHeight() - 1, 0, 1);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    int hudH = 226;
    int hudX = gl.getWidth() - HUD_W - 10;

    int hudTopY = gl.getHeight() - 10;
    int hudY = hudTopY - hudH;

    drawRect2D(
        hudX,
        hudY,
        HUD_W,
        hudH,
        1.0,
        1.0,
        1.0,
        TEXT_BG_A
    );

    std::wstringstream ss;

    ss
        << L"Нажмите H для помощи\n"
        << L"Нажмите R для перезапуска\n"
        << L"Время игры: " << fmtTime(gameTime) << L"\n"
        << L"Собрано монке - " << monkeCnt << L"\n"
        << L"Счёт: " << score << L"\n"
        << L"Лучший счёт: " << bestScore;

    if (monkeInvOn && invTime > 0.0)
    {
        ss
            << L"\nНеуязвимость: "
            << std::fixed
            << std::setprecision(1)
            << invTime
            << L" сек";
    }

    if (gameEnd)
    {
        ss << L"\nКонец игры";
    }

    hudStr = ss.str();

    hudHintText.setPosition(hudX + 8, hudY + 54);
    hudHintText.setText(hudStr.c_str());

    glColor4d(0.0, 0.0, 0.0, 1.0);
    hudHintText.Draw();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();

    glColor4d(1.0, 1.0, 1.0, 1.0);

    if (!blendWasEnabled)
    {
        glDisable(GL_BLEND);
    }

    if (depthWasEnabled)
    {
        glEnable(GL_DEPTH_TEST);
    }

    if (lightingWasEnabled)
    {
        glEnable(GL_LIGHTING);
    }

    if (textureWasEnabled)
    {
        glEnable(GL_TEXTURE_2D);
    }
    else
    {
        glDisable(GL_TEXTURE_2D);
    }
}
