#include "GameState.h"

Light light;
Camera cam;

GuiTextRectangle helpText;
GuiTextRectangle hudHintText;
GuiTextRectangle hudTimerText;
GuiTextRectangle hudGameOverText;

std::wstring helpStr;
std::wstring hudStr;

GLuint tex;
ObjModel monkeyObj;

Shader cassiniSh;
Shader phongSh;

Texture vbTex;
Texture monkeyTex;

bool texOn = true;
bool lightOn = true;
bool alphaOn = false;

bool playerCassiniOn = false;
bool fullCassiniOn = false;

const double PI = 3.14159265358979323846;

const int ROOM_MIN = 0;
const int ROOM_XMAX = 80;
const int ROOM_YMAX = 80;
const int ROOM_ZMAX = 20;

const double ROOM_CX = 40.0;
const double ROOM_CY = 40.0;
const double ROOM_FLOOR_Z = 0.0;

const double BOX_PAD_XY = 4.0;
const double BOX_PAD_BOT = 4.0;
const double BOX_PAD_TOP = 4.0;

double carX = ROOM_CX;
double carY = ROOM_CY;
double carAng = 180.0;

double steerDeg = 0.0;
double wheelDeg = 0.0;
double carSpd = 0.0;

double carMove = 0.0;
bool carAccel = false;

bool gameEnd = false;
bool rPrev = false;

bool paused = false;
bool pPrev = false;

bool inv = false;
bool iPrev = false;
bool oPrev = false;

bool monkeInvOn = false;
double invTime = 0.0;

double gameTime = 0.0;
int bestScore = 0;
int monkeCnt = 0;
int score = 0;
double scoreSec = 0.0;
bool recSaved = false;
bool recLoaded = false;

const char* REC_FILE = "record.txt";

int camMode = 0;
bool cPrev = false;

bool helpOn = false;
bool hPrev = false;

double eclipseLight = 0.0;
double eclipseLightTgt = 0.0;

const double LIGHT_FADE = 2.5;

bool fpMouseReady = false;
int fpLastX = 0;
int fpLastY = 0;

double fpYaw = 0.0;
double fpPitch = 0.0;

bool spMouseReady = false;
int spLastX = 0;
int spLastY = 0;

double spYaw = 0.0;
double spPitch = 0.0;

bool tpMidReady = false;
int tpLastY = 0;
double tpZoom = 1.0;

double spZoom = 1.0;

double sceneCamX = 0.0;
double sceneCamY = 0.0;
double sceneCamZ = 0.0;

float viewMat[16];
double tFull = 0;
int loc = 0;

const double CAR_SCL = 0.576;

const double CAR_SPD = 4.0;
const double CAR_ACC = 14.0;
const double CAR_BRAKE = 12.0;
const double CAR_ROLL = 7.0;

const double REV_MUL = 0.5;

const double BOOST_MIN = 2.0;
const double BOOST_MAX = 5.0;
const double BOOST_STEP = 0.25;

double boostMul = BOOST_MIN;

bool boostCamReady = false;
double prevCamX = 0.0;
double prevCamY = 0.0;
double prevCamZ = 0.0;

const double CAR_TURN = 150.0;
const double STEER_MAX = 38.0;

const double GRID_R = 13.0;
const double GRID_R_END = 200.0;
const double GRID_R_GROW = 35.0;

double gridRad = GRID_R;

const double FP_SENS = 0.004;
const double SP_SENS = 0.004;

const double FP_YAW_MAX = 15.0 * PI / 180.0;
const double FP_PITCH_MAX = 15.0 * PI / 180.0;

const double SP_YAW_MAX = 15.0 * PI / 180.0;
const double SP_PITCH_DOWN = 15.0 * PI / 180.0;
const double SP_PITCH_UP = 30.0 * PI / 180.0;

const double TP_ZOOM_SPD = 0.006;
const double TP_ZOOM_MIN = 0.25;
const double TP_ZOOM_MAX = 3.0;

const double SP_ZOOM_MIN = 0.45;
const double SP_ZOOM_MAX = 2.50;
const double SP_ZOOM_STEP = 0.10;

const double SP_BACK = 5.6;
const double SP_RIGHT = 2.0;
const double SP_HEIGHT = 3.05;
const double SP_LOOK_AHEAD = 5.5;
const double SP_LOOK_Z = 0.55;

const double TP_TARGET_Z = 0.35;

const int HELP_W = 500;
const int HELP_H = 490;

const int HUD_W = 260;
const int TOP_HINT_H = 28;
const int TIMER_H = 30;

const double TEXT_BG_A = 0.72;

const double TEXT_R = 0.0;
const double TEXT_G = 0.65;
const double TEXT_B = 1.0;
const double TEXT_A = 1.0;

const double ECLIPSE_L_Z = 3.2;

double eclipseX = ROOM_CX;
double eclipseY = ROOM_CY;
double eclipseZ = ECLIPSE_L_Z;

const double ENEMY_RATE = 1.0;
const double ENEMY_RATE_UP_TIME = 120.0;
const double ENEMY_RATE_STEP = 1.0;

const double ENEMY_SPAWN_PAD = 6.0;
const double ENEMY_DEL_PAD = 8.0;
const double ENEMY_MIN_SPD = 2.1;
const double ENEMY_MAX_SPD = 3.6;
const double ENEMY_SPD_LIMIT = 15.0;
const double ENEMY_SPD_UP_TIME = 30.0;
const double ENEMY_SPD_STEP = 0.1;

const double ENEMY_HIT_R = 0.90;
const int ENEMY_MAX_CNT = 140;

const double MONKE_SPAWN_TIME = 7.0;
const double MONKE_LIFE = 24.0;
const int MONKE_MAX_CNT = 12;
const double MONKE_SCL = 0.0825;
const double MONKE_Z = 0.58;

double enemySpawnAcc = 0.0;
double monkeSpawnAcc = 0.0;

std::vector<FireMark> fireMarks;
std::vector<EnemyCar> enemyCars;
std::vector<GoldMonke> goldMonkes;
std::vector<CarGhost> carGhosts;
std::vector<EnemyBoomStar> boomStars;
std::vector<MonkeRing> monkeRings;

const double FIRE_LIFE = 2.0;
const double FIRE_EMIT_TIME = 0.045;
const double FIRE_SIZE = 0.12;
const double FIRE_Z = 0.03;

const double GHOST_LIFE = 0.55;
const double GHOST_EMIT_TIME = 0.18;
const int GHOST_MAX_CNT = 2;

const double BOOM_LIFE = 1.0;
const int BOOM_STAR_CNT = 18;

const double MONKE_RING_LIFE = 0.90;
const double MONKE_RING_R0 = 0.18;
const double MONKE_RING_R1 = 1.30;

double fireAcc = 0.0;
double ghostAcc = 0.0;

double modelAlphaOverride = -1.0;
