#include "GameState.h"

void initRender()
{
    srand((unsigned int)time(NULL));

    loadRec();

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    cassiniSh.VshaderFileName = "shaders/v.vert";
    cassiniSh.FshaderFileName = "shaders/cassini.frag";
    cassiniSh.LoadShaderFromFile();
    cassiniSh.Compile();

    phongSh.VshaderFileName = "shaders/v.vert";
    phongSh.FshaderFileName = "shaders/light.frag";
    phongSh.LoadShaderFromFile();
    phongSh.Compile();

    vbTex.LoadTexture("textures/vb.png");
    monkeyTex.LoadTexture("textures/monkey.png");

    monkeyObj.LoadModel("models//monkey.obj_m");

    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

    cam.caclulateCameraPos();

    gl.WheelEvent.reaction(&cam, &Camera::Zoom);
    gl.MouseMovieEvent.reaction(&cam, &Camera::MouseMovie);
    gl.MouseLeaveEvent.reaction(&cam, &Camera::MouseLeave);
    gl.MouseLdownEvent.reaction(&cam, &Camera::MouseStartDrag);
    gl.MouseLupEvent.reaction(&cam, &Camera::MouseStopDrag);

    gl.KeyDownEvent.reaction(keySwitch);

    helpText.setSize(HELP_W, HELP_H);
    hudHintText.setSize(HUD_W, 156);
    hudTimerText.setSize(HUD_W, TIMER_H);
    hudGameOverText.setSize(HUD_W, TIMER_H);

    cam.setPosition(25.0, 25.0, 18.0);

}

void Render(double delta_time)
{
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    keyRestart();
    keyPause();
    keyInv();
    keyAddMonkes();

    double simulationDelta = paused ? 0.0 : delta_time;

    tFull += simulationDelta;
    updGameTime(delta_time);
    updScoreTime(delta_time);
    updLightFade(delta_time);

    keyCamMode();
    keyHelp();

    lookFP();
    lookSP();
    zoomTP();
    keyBoostWheel();

    moveCar(simulationDelta);
    updEnemies(simulationDelta);
    updGoldMonkes(simulationDelta);
    takeMonkes();
    updInvBonus(simulationDelta);
    checkEnemyHit();
    updEndGrid(simulationDelta);
    updFire(simulationDelta);
    updGhosts(simulationDelta);
    updBooms();
    updMonkeRings();

    setupCam();

    updCarLight();

    glGetFloatv(GL_MODELVIEW_MATRIX, viewMat);

    light.SetUpLight();
    setupEclipseLight();

    glBindTexture(GL_TEXTURE_2D, 0);

    glEnable(GL_NORMALIZE);

    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);

    GLfloat globalAmbient[] = { 0.04f, 0.04f, 0.04f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);

    if (lightOn)
    {
        glEnable(GL_LIGHTING);

        if (eclipseLight > 0.001)
        {
            glEnable(GL_LIGHT1);
        }
        else
        {
            glDisable(GL_LIGHT1);
        }
    }
    else
    {
        glDisable(GL_LIGHTING);
        glDisable(GL_LIGHT1);
    }

    if (texOn)
    {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    if (alphaOn)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    float amb[] = { 0.2f, 0.2f, 0.1f, 1.0f };
    float dif[] = { 0.4f, 0.65f, 0.5f, 1.0f };
    float spec[] = { 0.9f, 0.8f, 0.3f, 1.0f };
    float sh = 0.2f * 256.0f;

    glMaterialfv(GL_FRONT, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, dif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, spec);
    glMaterialf(GL_FRONT, GL_SHININESS, sh);

    glShadeModel(GL_SMOOTH);

    Shader::DontUseShaders();
    glDisable(GL_TEXTURE_2D);

    drawOuterBox();
    drawGrid();
    drawMonkeCells();
    drawMonkeRings();
    drawFire();
    gl.DrawAxes();

    GLboolean lightingWasEnabledBeforeCar = glIsEnabled(GL_LIGHTING);
    GLboolean colorMaterialWasEnabledBeforeCar = glIsEnabled(GL_COLOR_MATERIAL);
    GLboolean blendWasEnabledBeforeCar = glIsEnabled(GL_BLEND);
    GLboolean depthMaskWasEnabledBeforeCar = GL_TRUE;

    glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMaskWasEnabledBeforeCar);

    if (alphaOn)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
    }

    if (lightOn)
    {
        glEnable(GL_LIGHTING);

        if (eclipseLight > 0.001)
        {
            glEnable(GL_LIGHT1);
        }
        else
        {
            glDisable(GL_LIGHT1);
        }
    }
    else
    {
        glDisable(GL_LIGHTING);
        glDisable(GL_LIGHT1);
    }

    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);

    setupCarMat();

    drawGoldMonkes();

    setupCarMat();

    useCarPhong();
    drawEnemies();

    Shader::DontUseShaders();
    drawBooms();

    glEnable(GL_COLOR_MATERIAL);
    setupCarMat();
    drawGhosts();
    useCarPhong();

    glPushMatrix();
    glTranslated(carX, carY, 0.0);
    glRotated(carAng, 0.0, 0.0, 1.0);
    glScaled(CAR_SCL, CAR_SCL, CAR_SCL);
    drawPlayerCar();
    drawDriverMonke();
    glPopMatrix();

    Shader::DontUseShaders();

    if (alphaOn)
    {
        glDepthMask(depthMaskWasEnabledBeforeCar);

        if (blendWasEnabledBeforeCar)
        {
            glEnable(GL_BLEND);
        }
        else
        {
            glDisable(GL_BLEND);
        }
    }

    if (!colorMaterialWasEnabledBeforeCar)
    {
        glDisable(GL_COLOR_MATERIAL);
    }

    if (lightingWasEnabledBeforeCar)
    {
        glEnable(GL_LIGHTING);
    }
    else
    {
        glDisable(GL_LIGHTING);
    }

    if (lightOn)
    {
        if (eclipseLight > 0.001)
        {
            glEnable(GL_LIGHT1);
        }
        else
        {
            glDisable(GL_LIGHT1);
        }
    }
    else
    {
        glDisable(GL_LIGHT1);
    }

    glColor4d(1.0, 1.0, 1.0, 1.0);
    Shader::DontUseShaders();

    drawLightMark(light.x(), light.y(), light.z());

    if (eclipseLight > 0.001)
    {
        drawLightMark(eclipseX, eclipseY, eclipseZ);
    }

    if (helpOn)
    {
        glActiveTexture(GL_TEXTURE0);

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

        std::wstringstream ss;

        ss << std::fixed << std::setprecision(3)
            << L"T - " << (texOn ? L"[вкл]выкл" : L"вкл[выкл]") << L" текстур\n"
            << L"L - " << (lightOn ? L"[вкл]выкл" : L"вкл[выкл]") << L" все источники света\n"
            << L"P - " << (paused ? L"[вкл]выкл" : L"вкл[выкл]") << L" пауза\n"
            << L"W/S - движение вперёд/назад\n"
            << L"A/D - поворот маши\n"
            << L"С - смена лица\n"
            << L"R - рестарт\n"
            << L"Q(1е лицо) - смотреть назад\n"
            << L"Q(другое) - " << (alphaOn ? L"[вкл]выкл" : L"вкл[выкл]") << L" альфа наложение\n"
            << L"shift - ускорение\n"
            << L"shift + скм - увеличение/уменьшение ускорения\n"
            << L"Частота маш сейчас: " << enemyRateNow() << L" маш/сек\n"
            << L"Скорость маш сейчас: " << enemyMinSpdNow() << L"\n"
            << L"Активных иаш машинок: " << enemyCars.size() << L"\n"
            << L"time: " << std::setprecision(2) << tFull << L"\n"
            << L"Цель: Наберите как можно больше очков\n"
            << L"Каждая пережитая секунда - +20 очков\n"
            << L"Каждый подобранный монке - +200 очков\n"
            << L"Каждый 20й подобранный монке - +1500 очков\n"
            << L"Каждая ликвидированная машинка - +100 очков\n\n"
            << L"Текущая скорость машинки: " << carSpd << L"\n\n"
            << L"Вы не сдали сессию Вадиму Борисовичу...\n"
            << L"Монке это очки...\n"
            << L"Вуз переполнен...\n" << std::endl;


        int textX = 1;
        int textY = gl.getHeight() - 10 - HELP_H;

        drawTextBg(textX, textY, HELP_W, HELP_H);

        helpStr = ss.str();

        helpText.setPosition(textX, textY);
        helpText.setText(helpStr.c_str());

        glColor4d(TEXT_R, TEXT_G, TEXT_B, TEXT_A);
        helpText.Draw();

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
    }

    drawHud();
}
