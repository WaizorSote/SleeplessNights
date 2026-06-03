#pragma once

#include "Render.h"
#include "GUItextRectangle.h"
#include "MyShaders.h"
#include "ObjLoader.h"
#include "Texture.h"

#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <iomanip>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <vector>
#include <cstdlib>
#include <ctime>

#include "debout.h"

#include "MyOGL.h"
extern OpenGL gl;

#include "Light.h"
#include "Camera.h"

extern Light light;
extern Camera cam;

extern GuiTextRectangle helpText;
extern GuiTextRectangle hudHintText;
extern GuiTextRectangle hudTimerText;
extern GuiTextRectangle hudGameOverText;

extern std::wstring helpStr;
extern std::wstring hudStr;

extern GLuint tex;
extern ObjModel monkeyObj;

extern Shader cassiniSh;
extern Shader phongSh;

extern Texture vbTex;
extern Texture monkeyTex;

extern bool texOn;
extern bool lightOn;
extern bool alphaOn;

extern bool playerCassiniOn;
extern bool fullCassiniOn;

extern const double PI;

extern const int ROOM_MIN;
extern const int ROOM_XMAX;
extern const int ROOM_YMAX;
extern const int ROOM_ZMAX;

extern const double ROOM_CX;
extern const double ROOM_CY;
extern const double ROOM_FLOOR_Z;

extern const double BOX_PAD_XY;
extern const double BOX_PAD_BOT;
extern const double BOX_PAD_TOP;

extern double carX;
extern double carY;
extern double carAng;

extern double steerDeg;
extern double wheelDeg;
extern double carSpd;

extern double carMove;
extern bool carAccel;

extern bool gameEnd;
extern bool rPrev;

extern bool paused;
extern bool pPrev;

extern bool inv;
extern bool iPrev;
extern bool oPrev;

extern bool monkeInvOn;
extern double invTime;

extern double gameTime;
extern int bestScore;
extern int monkeCnt;
extern int score;
extern double scoreSec;
extern bool recSaved;
extern bool recLoaded;

extern const char* REC_FILE;

extern int camMode;
extern bool cPrev;

extern bool helpOn;
extern bool hPrev;

extern double eclipseLight;
extern double eclipseLightTgt;

extern const double LIGHT_FADE;

extern bool fpMouseReady;
extern int fpLastX;
extern int fpLastY;

extern double fpYaw;
extern double fpPitch;

extern bool spMouseReady;
extern int spLastX;
extern int spLastY;

extern double spYaw;
extern double spPitch;

extern bool tpMidReady;
extern int tpLastY;
extern double tpZoom;

extern double spZoom;

extern double sceneCamX;
extern double sceneCamY;
extern double sceneCamZ;

extern float viewMat[16];
extern double tFull;
extern int loc;

extern const double CAR_SCL;

extern const double CAR_SPD;
extern const double CAR_ACC;
extern const double CAR_BRAKE;
extern const double CAR_ROLL;

extern const double REV_MUL;

extern const double BOOST_MIN;
extern const double BOOST_MAX;
extern const double BOOST_STEP;

extern double boostMul;

extern bool boostCamReady;
extern double prevCamX;
extern double prevCamY;
extern double prevCamZ;

extern const double CAR_TURN;
extern const double STEER_MAX;

extern const double GRID_R;
extern const double GRID_R_END;
extern const double GRID_R_GROW;

extern double gridRad;

extern const double FP_SENS;
extern const double SP_SENS;

extern const double FP_YAW_MAX;
extern const double FP_PITCH_MAX;

extern const double SP_YAW_MAX;
extern const double SP_PITCH_DOWN;
extern const double SP_PITCH_UP;

extern const double TP_ZOOM_SPD;
extern const double TP_ZOOM_MIN;
extern const double TP_ZOOM_MAX;

extern const double SP_ZOOM_MIN;
extern const double SP_ZOOM_MAX;
extern const double SP_ZOOM_STEP;

extern const double SP_BACK;
extern const double SP_RIGHT;
extern const double SP_HEIGHT;
extern const double SP_LOOK_AHEAD;
extern const double SP_LOOK_Z;

extern const double TP_TARGET_Z;

extern const int HELP_W;
extern const int HELP_H;

extern const int HUD_W;
extern const int TOP_HINT_H;
extern const int TIMER_H;

extern const double TEXT_BG_A;

extern const double TEXT_R;
extern const double TEXT_G;
extern const double TEXT_B;
extern const double TEXT_A;

extern const double ECLIPSE_L_Z;

extern double eclipseX;
extern double eclipseY;
extern double eclipseZ;

extern const double ENEMY_RATE;
extern const double ENEMY_RATE_UP_TIME;
extern const double ENEMY_RATE_STEP;

extern const double ENEMY_SPAWN_PAD;
extern const double ENEMY_DEL_PAD;
extern const double ENEMY_MIN_SPD;
extern const double ENEMY_MAX_SPD;
extern const double ENEMY_SPD_LIMIT;
extern const double ENEMY_SPD_UP_TIME;
extern const double ENEMY_SPD_STEP;

extern const double ENEMY_HIT_R;
extern const int ENEMY_MAX_CNT;

extern const double MONKE_SPAWN_TIME;
extern const double MONKE_LIFE;
extern const int MONKE_MAX_CNT;
extern const double MONKE_SCL;
extern const double MONKE_Z;

extern double enemySpawnAcc;
extern double monkeSpawnAcc;

struct FireMark
{
    double x;
    double y;
    double z;
    double birthTime;
    double size;
};

struct EnemyCar
{
    double x;
    double y;
    double angleDeg;
    double speed;
    double wheelDeg;
    double r;
    double g;
    double b;
};

struct GoldMonke
{
    double x;
    double y;
    double z;
    double birthTime;
    double angleDeg;
};

struct CarGhost
{
    double x;
    double y;
    double z;
    double angleDeg;
    double birthTime;
};

struct EnemyBoomStar
{
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double size;
    double birthTime;
    double rotationDeg;
    double spinDegPerSecond;
    double r;
    double g;
    double b;
};

struct MonkeRing
{
    double x;
    double y;
    double z;
    double birthTime;
};

extern std::vector<FireMark> fireMarks;
extern std::vector<EnemyCar> enemyCars;
extern std::vector<GoldMonke> goldMonkes;
extern std::vector<CarGhost> carGhosts;
extern std::vector<EnemyBoomStar> boomStars;
extern std::vector<MonkeRing> monkeRings;

extern const double FIRE_LIFE;
extern const double FIRE_EMIT_TIME;
extern const double FIRE_SIZE;
extern const double FIRE_Z;

extern const double GHOST_LIFE;
extern const double GHOST_EMIT_TIME;
extern const int GHOST_MAX_CNT;

extern const double BOOM_LIFE;
extern const int BOOM_STAR_CNT;

extern const double MONKE_RING_LIFE;
extern const double MONKE_RING_R0;
extern const double MONKE_RING_R1;

extern double fireAcc;
extern double ghostAcc;

extern double modelAlphaOverride;

double clampD(double value, double minValue, double maxValue);
double modelAlpha();
double rndD(double minValue, double maxValue);
double moveToD(double current, double target, double maxStep);
std::wstring fmtTime(double timeSeconds);
void loadRec();
void saveRec();
void saveScoreRec();

bool isG();
bool isShift();
bool isMMB();
void setGameEnd();
void resetRun();
void keyRestart();
void keyPause();
void keyInv();
void keySwitch(OpenGL* sender, KeyEventArg arg);

void updInvBonus(double delta_time);
void updGameTime(double delta_time);
void updScoreTime(double delta_time);
void updLightFade(double delta_time);
void updEndGrid(double delta_time);
double enemySpdBonus();
double enemyMinSpdNow();
double enemyRateNow();
bool isGridVisible(double x1, double y1, double z1, double x2, double y2, double z2);
void gridLineIf(double x1, double y1, double z1, double x2, double y2, double z2);
void gridLine(double x1, double y1, double z1, double x2, double y2, double z2);
void setGridCol();

void drawTextBg(int x, int y, int w, int h);
void drawRect2D(int x, int y, int w, int h, double r, double g, double b, double a);
void drawHud();

void keyCamMode();
void keyHelp();
void keyBoostWheel();
void lookFP();
void lookSP();
void zoomTP();

void wheelGroundPos(double wheelPos[4][3]);
void emitFire();
void updFire(double delta_time);
void emitGhost();
void updGhosts(double delta_time);
void spawnBoom(double x, double y, double z);
void updBooms();
void spawnEnemy();
bool enemyOut(const EnemyCar& enemy);
void updEnemies(double delta_time);
void spawnMonkeRing(double x, double y, double z);
void updMonkeRings();
void spawnGoldMonke();
void updGoldMonkes(double delta_time);
void addScore(int points);
void startMonkeInv();
void addMonkes(int count);
void keyAddMonkes();
void takeMonkes();
void checkEnemyHit();

void drawStar(double radiusOuter, double radiusInner, double alphaValue);
void drawGhosts();
void drawBooms();
void drawRing(double innerRadius, double outerRadius, int segments);
void drawMonkeRings();
void drawFireDisk(double cx, double cy, double cz, double radius, double alphaValue);
void drawFire();

void moveCar(double delta_time);
void updCarLight();
void setupEclipseLight();
void setupCam();

template <typename T, int M1, int N1, int M2, int N2>
void matMul(const T* a, const T* b, T* c)
{
    for (int i = 0; i < M1; ++i)
    {
        for (int j = 0; j < N2; ++j)
        {
            c[i * N2 + j] = T(0);

            for (int k = 0; k < N1; ++k)
            {
                c[i * N2 + j] += a[i * N1 + k] * b[k * N2 + j];
            }
        }
    }
}

void drawGrid();
void drawBox(double sx, double sy, double sz);
void drawBoxTex(double sx, double sy, double sz);
void drawBodyBox(double sx, double sy, double sz, bool useTexture);
void drawOuterBox();
void drawLightMark(double x, double y, double z);

void drawCylY(double radius, double width, int segments);
void drawWheelMark(double radius, double width);
void drawWheel(double radius, double width, bool steer, bool drawSpinMarkFlag);
void drawGlow(double x, double y, double z, double sx, double sy, double sz, double r, double g, double b, double a);
void drawEnemyDriver();
void drawDriverMonke();
void drawMonkeCells();
void drawGoldMonkes();
void useCarPhong();
void drawPlayerCar();
void drawEnemies();

void setupCarMat();
void setEmit(double r, double g, double b);
void resetEmit();
void drawCarColor(double bodyR, double bodyG, double bodyB, bool useBodyTexture);

void initRender();
void Render(double delta_time);
