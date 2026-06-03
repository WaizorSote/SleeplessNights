#include "GameState.h"

void keyCamMode()
{
    bool cKey = gl.isKeyPressed('C');

    if (cKey && !cPrev)
    {
        camMode = (camMode + 1) % 3;

        if (camMode == 1)
        {
            fpMouseReady = false;
            fpYaw = 0.0;
            fpPitch = 0.0;
        }
        else
        {
            fpMouseReady = false;
        }

        if (camMode == 2)
        {
            spMouseReady = false;
            spYaw = 0.0;
            spPitch = 0.0;
        }
        else
        {
            spMouseReady = false;
        }

        if (camMode != 0)
        {
            tpMidReady = false;
        }
    }

    cPrev = cKey;
}

void keyHelp()
{
    bool hKey = gl.isKeyPressed('H');

    if (hKey && !hPrev)
    {
        helpOn = !helpOn;
    }

    hPrev = hKey;
}

void keyBoostWheel()
{
    double currentCameraX = cam.x();
    double currentCameraY = cam.y();
    double currentCameraZ = cam.z();

    if (!boostCamReady)
    {
        prevCamX = currentCameraX;
        prevCamY = currentCameraY;
        prevCamZ = currentCameraZ;
        boostCamReady = true;
        return;
    }

    bool shiftPressed = isShift();

    double previousDistance = sqrt(
        prevCamX * prevCamX +
        prevCamY * prevCamY +
        prevCamZ * prevCamZ
    );

    double currentDistance = sqrt(
        currentCameraX * currentCameraX +
        currentCameraY * currentCameraY +
        currentCameraZ * currentCameraZ
    );

    double distanceDelta = currentDistance - previousDistance;

    if (isG())
    {
        cam.setPosition(prevCamX, prevCamY, prevCamZ);
        return;
    }

    if (fabs(distanceDelta) > 0.0001)
    {
        if (shiftPressed)
        {
            if (currentDistance < previousDistance)
            {
                boostMul += BOOST_STEP;

                if (boostMul > BOOST_MAX)
                {
                    boostMul = BOOST_MAX;
                }
            }
            else
            {
                boostMul -= BOOST_STEP;

                if (boostMul < BOOST_MIN)
                {
                    boostMul = BOOST_MIN;
                }
            }

            cam.setPosition(prevCamX, prevCamY, prevCamZ);
            return;
        }

        if (camMode == 2)
        {
            if (currentDistance < previousDistance)
            {
                spZoom -= SP_ZOOM_STEP;
            }
            else
            {
                spZoom += SP_ZOOM_STEP;
            }

            spZoom = clampD(
                spZoom,
                SP_ZOOM_MIN,
                SP_ZOOM_MAX
            );

            cam.setPosition(prevCamX, prevCamY, prevCamZ);
            return;
        }
    }

    prevCamX = cam.x();
    prevCamY = cam.y();
    prevCamZ = cam.z();
}

void lookFP()
{
    if (camMode != 1)
    {
        fpMouseReady = false;
        return;
    }

    if (isG())
    {
        fpMouseReady = false;
        return;
    }

    POINT mousePoint;

    if (!GetCursorPos(&mousePoint))
    {
        return;
    }

    if (!fpMouseReady)
    {
        fpLastX = mousePoint.x;
        fpLastY = mousePoint.y;
        fpMouseReady = true;
        return;
    }

    int dx = mousePoint.x - fpLastX;
    int dy = mousePoint.y - fpLastY;

    fpLastX = mousePoint.x;
    fpLastY = mousePoint.y;

    fpYaw -= dx * FP_SENS;
    fpPitch -= dy * FP_SENS;

    fpYaw = clampD(
        fpYaw,
        -FP_YAW_MAX,
        FP_YAW_MAX
    );

    fpPitch = clampD(
        fpPitch,
        -FP_PITCH_MAX,
        FP_PITCH_MAX
    );
}

void lookSP()
{
    if (camMode != 2)
    {
        spMouseReady = false;
        return;
    }

    if (isG())
    {
        spMouseReady = false;
        return;
    }

    POINT mousePoint;

    if (!GetCursorPos(&mousePoint))
    {
        return;
    }

    if (!spMouseReady)
    {
        spLastX = mousePoint.x;
        spLastY = mousePoint.y;
        spMouseReady = true;
        return;
    }

    int dx = mousePoint.x - spLastX;
    int dy = mousePoint.y - spLastY;

    spLastX = mousePoint.x;
    spLastY = mousePoint.y;

    spYaw -= dx * SP_SENS;
    spPitch -= dy * SP_SENS;

    spYaw = clampD(
        spYaw,
        -SP_YAW_MAX,
        SP_YAW_MAX
    );

    spPitch = clampD(
        spPitch,
        -SP_PITCH_DOWN,
        SP_PITCH_UP
    );
}

void zoomTP()
{
    if (isG())
    {
        tpMidReady = false;
        return;
    }

    if (camMode != 0)
    {
        tpMidReady = false;
        return;
    }

    bool middlePressed = isMMB();

    if (!middlePressed)
    {
        tpMidReady = false;
        return;
    }

    POINT mousePoint;

    if (!GetCursorPos(&mousePoint))
    {
        return;
    }

    if (!tpMidReady)
    {
        tpLastY = mousePoint.y;
        tpMidReady = true;
        return;
    }

    int dy = mousePoint.y - tpLastY;
    tpLastY = mousePoint.y;

    tpZoom += dy * TP_ZOOM_SPD;
    tpZoom = clampD(
        tpZoom,
        TP_ZOOM_MIN,
        TP_ZOOM_MAX
    );
}
