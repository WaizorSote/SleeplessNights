#include "GameState.h"

bool isG()
{
    return gl.isKeyPressed('G') || ((GetAsyncKeyState('G') & 0x8000) != 0);
}

bool isShift()
{
    return gl.isKeyPressed(VK_SHIFT) || ((GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0);
}

bool isMMB()
{
    return (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0;
}

void setGameEnd()
{
    if (inv)
    {
        carSpd = 0.0;
        carMove = 0.0;
        carAccel = false;
        steerDeg = 0.0;
        return;
    }

    if (!gameEnd)
    {
        saveScoreRec();
    }

    gameEnd = true;
    carSpd = 0.0;
    carMove = 0.0;
    carAccel = false;
    steerDeg = 0.0;
}

void resetRun()
{
    gameEnd = false;
    paused = false;
    gameTime = 0.0;
    monkeCnt = 0;
    score = 0;
    scoreSec = 0.0;
    recSaved = false;
    inv = false;
    iPrev = false;
    oPrev = false;
    monkeInvOn = false;
    invTime = 0.0;

    carX = ROOM_CX;
    carY = ROOM_CY;
    carAng = 180.0;

    carSpd = 0.0;

    steerDeg = 0.0;
    wheelDeg = 0.0;

    carMove = 0.0;
    carAccel = false;

    gridRad = GRID_R;

    fireMarks.clear();
    fireAcc = 0.0;

    enemyCars.clear();
    enemySpawnAcc = 0.0;

    goldMonkes.clear();
    monkeSpawnAcc = 0.0;

    carGhosts.clear();
    boomStars.clear();
    monkeRings.clear();
    ghostAcc = 0.0;

    boostMul = BOOST_MIN;

    fpMouseReady = false;
    fpYaw = 0.0;
    fpPitch = 0.0;

    spMouseReady = false;
    spYaw = 0.0;
    spPitch = 0.0;
    spZoom = 1.0;

    tpMidReady = false;
    tpZoom = 1.0;

    boostCamReady = false;

    camMode = 0;
    cam.setPosition(25.0, 25.0, 18.0);

    eclipseLight = 0.0;
    eclipseLightTgt = 0.0;
}

void keyRestart()
{
    bool rKey =
        gl.isKeyPressed('R') ||
        ((GetAsyncKeyState('R') & 0x8000) != 0);

    if (rKey && !rPrev)
    {
        resetRun();
    }

    rPrev = rKey;
}

void keyPause()
{
    bool pKey =
        gl.isKeyPressed('P') ||
        ((GetAsyncKeyState('P') & 0x8000) != 0);

    if (pKey && !pPrev)
    {
        paused = !paused;
    }

    pPrev = pKey;
}

void keyInv()
{
    bool iKey =
        gl.isKeyPressed('I') ||
        ((GetAsyncKeyState('I') & 0x8000) != 0);

    if (iKey && !iPrev)
    {
        inv = !inv;
        monkeInvOn = false;
        invTime = 0.0;
    }

    iPrev = iKey;
}

void keySwitch(OpenGL* sender, KeyEventArg arg)
{
    auto key = LOWORD(MapVirtualKeyA(arg.key, MAPVK_VK_TO_CHAR));

    switch (key)
    {
    case 'L':
        lightOn = !lightOn;
        break;

    case 'T':
        texOn = !texOn;
        break;

    case 'Q':
        if (camMode != 1)
        {
            alphaOn = !alphaOn;
        }
        break;
    }
}
