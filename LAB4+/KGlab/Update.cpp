#include "GameState.h"

void updInvBonus(double delta_time)
{
    if (!monkeInvOn)
    {
        return;
    }

    if (gameEnd || paused)
    {
        return;
    }

    invTime -= delta_time;

    if (invTime <= 0.0)
    {
        invTime = 0.0;
        monkeInvOn = false;
        inv = false;
    }
}

void updGameTime(double delta_time)
{
    if (!paused && !gameEnd)
    {
        gameTime += delta_time;
    }
}

void updScoreTime(double delta_time)
{
    if (paused || gameEnd)
    {
        return;
    }

    scoreSec += delta_time;

    while (scoreSec >= 1.0)
    {
        addScore(20);
        scoreSec -= 1.0;
    }
}

void updLightFade(double delta_time)
{
    eclipseLightTgt = 0.55;

    eclipseLight = moveToD(
        eclipseLight,
        eclipseLightTgt,
        LIGHT_FADE * delta_time
    );

    eclipseLight = clampD(eclipseLight, 0.0, 1.0);
}

void updEndGrid(double delta_time)
{
    if (gameEnd)
    {
        gridRad += GRID_R_GROW * delta_time;

        if (gridRad > GRID_R_END)
        {
            gridRad = GRID_R_END;
        }
    }
    else
    {
        gridRad = GRID_R;
    }
}

double enemySpdBonus()
{
    if (gameTime <= 0.0)
    {
        return 0.0;
    }

    int increaseSteps = (int)(gameTime / ENEMY_SPD_UP_TIME);
    return increaseSteps * ENEMY_SPD_STEP;
}

double enemyMinSpdNow()
{
    return min(ENEMY_MIN_SPD + enemySpdBonus(), ENEMY_SPD_LIMIT);
}

double enemyRateNow()
{
    if (gameTime <= 0.0)
    {
        return ENEMY_RATE;
    }

    int increaseSteps = (int)(gameTime / ENEMY_RATE_UP_TIME);
    return ENEMY_RATE + increaseSteps * ENEMY_RATE_STEP;
}

bool isGridVisible(
    double x1, double y1, double z1,
    double x2, double y2, double z2)
{
    double mx = (x1 + x2) * 0.5;
    double my = (y1 + y2) * 0.5;
    double mz = (z1 + z2) * 0.5;

    double dx = mx - carX;
    double dy = my - carY;
    double dz = mz - 0.0;

    double dist = sqrt(dx * dx + dy * dy + dz * dz);

    return dist <= gridRad;
}

void gridLineIf(
    double x1, double y1, double z1,
    double x2, double y2, double z2)
{
    if (!isGridVisible(x1, y1, z1, x2, y2, z2))
    {
        return;
    }

    glVertex3d(x1, y1, z1);
    glVertex3d(x2, y2, z2);
}

void gridLine(
    double x1, double y1, double z1,
    double x2, double y2, double z2)
{
    glVertex3d(x1, y1, z1);
    glVertex3d(x2, y2, z2);
}

void setGridCol()
{
    if (gameEnd)
    {
        glColor3d(1.0, 0.0, 0.0);
    }
    else if (inv)
    {
        double rainbowTime = tFull * 2.8;

        double r = 0.5 + 0.5 * sin(rainbowTime);
        double g = 0.5 + 0.5 * sin(rainbowTime + 2.0 * PI / 3.0);
        double b = 0.5 + 0.5 * sin(rainbowTime + 4.0 * PI / 3.0);

        glColor4d(r, g, b, 1.0);
    }
    else if (paused)
    {
        glColor4d(0.0, 0.35, 1.0, 1.0);
    }
    else
    {
        glColor4d(1.0, 1.0, 1.0, modelAlpha());
    }
}
