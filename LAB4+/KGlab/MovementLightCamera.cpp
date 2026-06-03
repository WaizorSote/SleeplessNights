#include "GameState.h"

void moveCar(double delta_time)
{
    carMove = 0.0;
    carAccel = false;

    if (gameEnd || paused)
    {
        steerDeg = 0.0;
        return;
    }

    bool keyShift = isShift();

    double speedMultiplier = keyShift ? boostMul : 1.0;

    double maxForwardSpeed = CAR_SPD * speedMultiplier;
    double maxBackwardSpeed = -CAR_SPD * speedMultiplier * REV_MUL;

    double turnStep = CAR_TURN * delta_time;

    bool keyW = gl.isKeyPressed('W');
    bool keyS = gl.isKeyPressed('S');
    bool keyA = gl.isKeyPressed('A');
    bool keyD = gl.isKeyPressed('D');

    if (keyA)
    {
        carAng += turnStep;
    }

    if (keyD)
    {
        carAng -= turnStep;
    }

    if (keyA && !keyD)
    {
        steerDeg = STEER_MAX;
    }
    else if (keyD && !keyA)
    {
        steerDeg = -STEER_MAX;
    }
    else
    {
        steerDeg = 0.0;
    }

    double targetSpeed = 0.0;

    if (keyW && !keyS)
    {
        targetSpeed = maxForwardSpeed;
    }
    else if (keyS && !keyW)
    {
        targetSpeed = maxBackwardSpeed;
    }

    double speedChangeRate = CAR_ROLL;

    if (fabs(targetSpeed) > 0.0001)
    {
        if (carSpd * targetSpeed < 0.0)
        {
            speedChangeRate = CAR_BRAKE;
        }
        else
        {
            speedChangeRate = CAR_ACC;
        }
    }

    carSpd = moveToD(
        carSpd,
        targetSpeed,
        speedChangeRate * delta_time
    );

    if (fabs(carSpd) < 0.001)
    {
        carSpd = 0.0;
    }

    double angleRad = carAng * PI / 180.0;

    double forwardX = cos(angleRad);
    double forwardY = sin(angleRad);

    double signedMoveDistance = carSpd * delta_time;

    double proposedCarX = carX + forwardX * signedMoveDistance;
    double proposedCarY = carY + forwardY * signedMoveDistance;

    double minCarX = ROOM_MIN + 0.5;
    double maxCarX = ROOM_XMAX - 0.5;
    double minCarY = ROOM_MIN + 0.5;
    double maxCarY = ROOM_YMAX - 0.5;

    bool hitWall =
        proposedCarX < minCarX ||
        proposedCarX > maxCarX ||
        proposedCarY < minCarY ||
        proposedCarY > maxCarY;

    if (hitWall)
    {
        carX = clampD(proposedCarX, minCarX, maxCarX);
        carY = clampD(proposedCarY, minCarY, maxCarY);

        if (inv)
        {
            carSpd = 0.0;
            carMove = 0.0;
            carAccel = false;
            return;
        }

        setGameEnd();

        return;
    }

    carX = proposedCarX;
    carY = proposedCarY;

    carMove = fabs(signedMoveDistance);

    if (keyShift && (keyW || keyS) && fabs(signedMoveDistance) > 0.00001)
    {
        carAccel = true;
    }

    const double wheelWorldRadius = 0.20 * CAR_SCL;

    if (fabs(signedMoveDistance) > 0.00001 && wheelWorldRadius > 0.0001)
    {
        double spinDeltaRad = fabs(signedMoveDistance) / wheelWorldRadius;
        double spinDeltaDeg = spinDeltaRad * 180.0 / PI;

        if (signedMoveDistance > 0.0)
        {
            wheelDeg += spinDeltaDeg;
        }
        else
        {
            wheelDeg -= spinDeltaDeg;
        }
    }
}

void updCarLight()
{
    double carAngleRad = carAng * PI / 180.0;

    double dirX = cos(carAngleRad);
    double dirY = sin(carAngleRad);

    double leftX = -dirY;
    double leftY = dirX;

    double localLightX = -0.05;
    double localLightY = 0.0;
    double localLightZ = 0.82;

    double lightX = carX + (dirX * localLightX + leftX * localLightY) * CAR_SCL;
    double lightY = carY + (dirY * localLightX + leftY * localLightY) * CAR_SCL;
    double lightZ = localLightZ * CAR_SCL;

    light.SetPosition(lightX, lightY, lightZ);
}

void setupEclipseLight()
{
    double maxZ = ROOM_ZMAX + BOX_PAD_TOP;

    double eclipseMoveAngle = tFull * 0.35;
    double eclipseMoveRadiusX = 10.0;
    double eclipseMoveRadiusY = 7.0;

    eclipseX = ROOM_CX + cos(eclipseMoveAngle) * eclipseMoveRadiusX;
    eclipseY = ROOM_CY + sin(eclipseMoveAngle * 0.85) * eclipseMoveRadiusY;
    eclipseZ = maxZ - 0.08;

    if (!lightOn || eclipseLight <= 0.001)
    {
        glDisable(GL_LIGHT1);
        return;
    }

    GLfloat lightPosition[] =
    {
        (GLfloat)eclipseX,
        (GLfloat)eclipseY,
        (GLfloat)eclipseZ,
        1.0f
    };

    GLfloat ambient[] =
    {
        (GLfloat)(0.010 * eclipseLight),
        (GLfloat)(0.010 * eclipseLight),
        (GLfloat)(0.006 * eclipseLight),
        1.0f
    };

    GLfloat diffuse[] =
    {
        (GLfloat)(0.18 * eclipseLight),
        (GLfloat)(0.16 * eclipseLight),
        (GLfloat)(0.08 * eclipseLight),
        1.0f
    };

    GLfloat specular[] =
    {
        (GLfloat)(0.16 * eclipseLight),
        (GLfloat)(0.14 * eclipseLight),
        (GLfloat)(0.08 * eclipseLight),
        1.0f
    };

    glEnable(GL_LIGHT1);

    glLightfv(GL_LIGHT1, GL_POSITION, lightPosition);
    glLightfv(GL_LIGHT1, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, specular);

    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.020f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.0015f);
}

void setupCam()
{
    double carAngleRad = carAng * PI / 180.0;

    double dirX = cos(carAngleRad);
    double dirY = sin(carAngleRad);

    if (camMode == 0)
    {
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        double targetX = carX;
        double targetY = carY;
        double targetZ = TP_TARGET_Z;

        sceneCamX = targetX + cam.x() * tpZoom;
        sceneCamY = targetY + cam.y() * tpZoom;
        sceneCamZ = targetZ + cam.z() * tpZoom;

        gluLookAt(
            sceneCamX, sceneCamY, sceneCamZ,
            targetX, targetY, targetZ,
            0.0, 0.0, 1.0
        );

        return;
    }

    if (camMode == 1)
    {
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        double leftX = -dirY;
        double leftY = dirX;

        double localEyeX = 0.08;
        double localEyeY = 0.0;
        double localEyeZ = 0.72;

        double eyeX = carX + (dirX * localEyeX + leftX * localEyeY) * CAR_SCL;
        double eyeY = carY + (dirY * localEyeX + leftY * localEyeY) * CAR_SCL;
        double eyeZ = localEyeZ * CAR_SCL;

        bool qPressed =
            gl.isKeyPressed('Q') ||
            ((GetAsyncKeyState('Q') & 0x8000) != 0);

        double rearViewOffsetRad = qPressed ? PI : 0.0;

        double lookYawRad = carAngleRad + fpYaw + rearViewOffsetRad;
        double lookPitchRad = fpPitch;

        double lookDirX = cos(lookPitchRad) * cos(lookYawRad);
        double lookDirY = cos(lookPitchRad) * sin(lookYawRad);
        double lookDirZ = sin(lookPitchRad);

        double centerX = eyeX + lookDirX * 5.0;
        double centerY = eyeY + lookDirY * 5.0;
        double centerZ = eyeZ + lookDirZ * 5.0;

        sceneCamX = eyeX;
        sceneCamY = eyeY;
        sceneCamZ = eyeZ;

        gluLookAt(
            eyeX, eyeY, eyeZ,
            centerX, centerY, centerZ,
            0.0, 0.0, 1.0
        );

        return;
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    double rightX = dirY;
    double rightY = -dirX;

    double backDistance = SP_BACK * spZoom;

    double eyeX = carX - dirX * backDistance + rightX * SP_RIGHT;
    double eyeY = carY - dirY * backDistance + rightY * SP_RIGHT;
    double eyeZ = SP_HEIGHT;

    double lookAhead = SP_LOOK_AHEAD * spZoom;
    double basePitchRad = atan2(SP_LOOK_Z - eyeZ, lookAhead);

    double lookYawRad = carAngleRad + spYaw;
    double lookPitchRad = basePitchRad + spPitch;

    double lookDirX = cos(lookPitchRad) * cos(lookYawRad);
    double lookDirY = cos(lookPitchRad) * sin(lookYawRad);
    double lookDirZ = sin(lookPitchRad);

    double centerX = eyeX + lookDirX * lookAhead;
    double centerY = eyeY + lookDirY * lookAhead;
    double centerZ = eyeZ + lookDirZ * lookAhead;

    sceneCamX = eyeX;
    sceneCamY = eyeY;
    sceneCamZ = eyeZ;

    gluLookAt(
        eyeX, eyeY, eyeZ,
        centerX, centerY, centerZ,
        0.0, 0.0, 1.0
    );
}
