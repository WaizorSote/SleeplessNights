#include "GameState.h"

void wheelGroundPos(double wheelPos[4][3])
{
    double angleRad = carAng * PI / 180.0;

    double dirX = cos(angleRad);
    double dirY = sin(angleRad);

    double leftX = -dirY;
    double leftY = dirX;

    const double localWheelX[4] = { 0.58, 0.58, -0.58, -0.58 };
    const double localWheelY[4] = { 0.52, -0.52, 0.52, -0.52 };

    for (int i = 0; i < 4; ++i)
    {
        double lx = localWheelX[i];
        double ly = localWheelY[i];

        wheelPos[i][0] = carX + (dirX * lx + leftX * ly) * CAR_SCL;
        wheelPos[i][1] = carY + (dirY * lx + leftY * ly) * CAR_SCL;
        wheelPos[i][2] = FIRE_Z;
    }
}

void emitFire()
{
    double wheelPos[4][3];
    wheelGroundPos(wheelPos);

    for (int i = 0; i < 4; ++i)
    {
        FireMark mark;
        mark.x = wheelPos[i][0];
        mark.y = wheelPos[i][1];
        mark.z = wheelPos[i][2];
        mark.birthTime = tFull;
        mark.size = FIRE_SIZE;

        fireMarks.push_back(mark);
    }

    if (fireMarks.size() > 3000)
    {
        fireMarks.erase(fireMarks.begin(), fireMarks.begin() + 1000);
    }
}

void updFire(double delta_time)
{
    std::vector<FireMark> aliveMarks;
    aliveMarks.reserve(fireMarks.size());

    for (size_t i = 0; i < fireMarks.size(); ++i)
    {
        double age = tFull - fireMarks[i].birthTime;

        if (age <= FIRE_LIFE)
        {
            aliveMarks.push_back(fireMarks[i]);
        }
    }

    fireMarks = aliveMarks;

    if (carAccel && carMove > 0.00001 && !gameEnd && !paused)
    {
        fireAcc += delta_time;

        while (fireAcc >= FIRE_EMIT_TIME)
        {
            emitFire();
            fireAcc -= FIRE_EMIT_TIME;
        }
    }
    else
    {
        fireAcc = 0.0;
    }
}

void emitGhost()
{
    CarGhost mark;
    mark.x = carX;
    mark.y = carY;
    mark.z = 0.0;
    mark.angleDeg = carAng;
    mark.birthTime = tFull;

    carGhosts.push_back(mark);

    while ((int)carGhosts.size() > GHOST_MAX_CNT)
    {
        carGhosts.erase(carGhosts.begin());
    }
}

void updGhosts(double delta_time)
{
    std::vector<CarGhost> aliveImages;
    aliveImages.reserve(carGhosts.size());

    for (size_t i = 0; i < carGhosts.size(); ++i)
    {
        double age = tFull - carGhosts[i].birthTime;

        if (age <= GHOST_LIFE)
        {
            aliveImages.push_back(carGhosts[i]);
        }
    }

    carGhosts = aliveImages;

    if (inv && carMove > 0.00001 && !gameEnd && !paused)
    {
        ghostAcc += delta_time;

        while (ghostAcc >= GHOST_EMIT_TIME)
        {
            emitGhost();
            ghostAcc -= GHOST_EMIT_TIME;
        }
    }
    else
    {
        ghostAcc = 0.0;
    }
}

void spawnBoom(double x, double y, double z)
{
    for (int i = 0; i < BOOM_STAR_CNT; ++i)
    {
        EnemyBoomStar star;

        double angle = rndD(0.0, 2.0 * PI);
        double speed = rndD(1.8, 5.2);

        star.x = x;
        star.y = y;
        star.z = z;
        star.vx = cos(angle) * speed;
        star.vy = sin(angle) * speed;
        star.vz = rndD(0.4, 1.5);
        star.size = rndD(0.08, 0.19);
        star.birthTime = tFull;
        star.rotationDeg = rndD(0.0, 360.0);
        star.spinDegPerSecond = rndD(-360.0, 360.0);

        int colorType = rand() % 3;

        if (colorType == 0)
        {
            star.r = 1.0;
            star.g = 0.15;
            star.b = 0.02;
        }
        else if (colorType == 1)
        {
            star.r = 1.0;
            star.g = 0.45;
            star.b = 0.04;
        }
        else
        {
            star.r = 1.0;
            star.g = 0.88;
            star.b = 0.14;
        }

        boomStars.push_back(star);
    }

    if (boomStars.size() > 3000)
    {
        boomStars.erase(boomStars.begin(), boomStars.begin() + 1000);
    }
}

void updBooms()
{
    std::vector<EnemyBoomStar> aliveStars;
    aliveStars.reserve(boomStars.size());

    for (size_t i = 0; i < boomStars.size(); ++i)
    {
        double age = tFull - boomStars[i].birthTime;

        if (age <= BOOM_LIFE)
        {
            aliveStars.push_back(boomStars[i]);
        }
    }

    boomStars = aliveStars;
}

void spawnEnemy()
{
    EnemyCar enemy;

    int side = rand() % 4;

    enemy.speed = rndD(ENEMY_MIN_SPD, ENEMY_MAX_SPD);
    enemy.wheelDeg = rndD(0.0, 360.0);

    bool blue = (rand() % 2) == 0;

    if (blue)
    {
        enemy.r = 0.05;
        enemy.g = 0.16;
        enemy.b = 0.95;
    }
    else
    {
        enemy.r = 0.95;
        enemy.g = 0.82;
        enemy.b = 0.05;
    }

    double targetX = ROOM_CX;
    double targetY = ROOM_CY;

    if (side == 0)
    {
        enemy.x = ROOM_MIN - ENEMY_SPAWN_PAD;
        enemy.y = rndD(ROOM_MIN + 2.0, ROOM_YMAX - 2.0);

        targetX = ROOM_XMAX + ENEMY_DEL_PAD;
        targetY = rndD(ROOM_MIN + 2.0, ROOM_YMAX - 2.0);
    }
    else if (side == 1)
    {
        enemy.x = ROOM_XMAX + ENEMY_SPAWN_PAD;
        enemy.y = rndD(ROOM_MIN + 2.0, ROOM_YMAX - 2.0);

        targetX = ROOM_MIN - ENEMY_DEL_PAD;
        targetY = rndD(ROOM_MIN + 2.0, ROOM_YMAX - 2.0);
    }
    else if (side == 2)
    {
        enemy.x = rndD(ROOM_MIN + 2.0, ROOM_XMAX - 2.0);
        enemy.y = ROOM_MIN - ENEMY_SPAWN_PAD;

        targetX = rndD(ROOM_MIN + 2.0, ROOM_XMAX - 2.0);
        targetY = ROOM_YMAX + ENEMY_DEL_PAD;
    }
    else
    {
        enemy.x = rndD(ROOM_MIN + 2.0, ROOM_XMAX - 2.0);
        enemy.y = ROOM_YMAX + ENEMY_SPAWN_PAD;

        targetX = rndD(ROOM_MIN + 2.0, ROOM_XMAX - 2.0);
        targetY = ROOM_MIN - ENEMY_DEL_PAD;
    }

    enemy.angleDeg = atan2(targetY - enemy.y, targetX - enemy.x) * 180.0 / PI;

    enemyCars.push_back(enemy);

    if ((int)enemyCars.size() > ENEMY_MAX_CNT)
    {
        enemyCars.erase(enemyCars.begin());
    }
}

bool enemyOut(const EnemyCar& enemy)
{
    if (enemy.x < ROOM_MIN - ENEMY_DEL_PAD)
    {
        return true;
    }

    if (enemy.x > ROOM_XMAX + ENEMY_DEL_PAD)
    {
        return true;
    }

    if (enemy.y < ROOM_MIN - ENEMY_DEL_PAD)
    {
        return true;
    }

    if (enemy.y > ROOM_YMAX + ENEMY_DEL_PAD)
    {
        return true;
    }

    return false;
}

void updEnemies(double delta_time)
{
    if (gameEnd || paused)
    {
        return;
    }

    enemySpawnAcc += enemyRateNow() * delta_time;

    while (enemySpawnAcc >= 1.0)
    {
        spawnEnemy();
        enemySpawnAcc -= 1.0;
    }

    std::vector<EnemyCar> aliveCars;
    aliveCars.reserve(enemyCars.size());

    for (size_t i = 0; i < enemyCars.size(); ++i)
    {
        EnemyCar enemy = enemyCars[i];

        double angleRad = enemy.angleDeg * PI / 180.0;

        double dirX = cos(angleRad);
        double dirY = sin(angleRad);

        double currentNpcSpeed = min(enemy.speed + enemySpdBonus(), ENEMY_SPD_LIMIT);
        double distance = currentNpcSpeed * delta_time;

        enemy.x += dirX * distance;
        enemy.y += dirY * distance;

        const double wheelWorldRadius = 0.20 * CAR_SCL;

        if (wheelWorldRadius > 0.0001)
        {
            double spinDeltaRad = distance / wheelWorldRadius;
            double spinDeltaDeg = spinDeltaRad * 180.0 / PI;
            enemy.wheelDeg += spinDeltaDeg;
        }

        if (!enemyOut(enemy))
        {
            aliveCars.push_back(enemy);
        }
    }

    enemyCars = aliveCars;
}

void spawnMonkeRing(double x, double y, double z)
{
    MonkeRing effect;
    effect.x = x;
    effect.y = y;
    effect.z = z;
    effect.birthTime = tFull;

    monkeRings.push_back(effect);

    if (monkeRings.size() > 120)
    {
        monkeRings.erase(monkeRings.begin(), monkeRings.begin() + 40);
    }
}

void updMonkeRings()
{
    std::vector<MonkeRing> aliveEffects;
    aliveEffects.reserve(monkeRings.size());

    for (size_t i = 0; i < monkeRings.size(); ++i)
    {
        double age = tFull - monkeRings[i].birthTime;

        if (age <= MONKE_RING_LIFE)
        {
            aliveEffects.push_back(monkeRings[i]);
        }
    }

    monkeRings = aliveEffects;
}

void spawnGoldMonke()
{
    GoldMonke monke;

    int gridX = ROOM_MIN + 2 + rand() % (ROOM_XMAX - ROOM_MIN - 3);
    int gridY = ROOM_MIN + 2 + rand() % (ROOM_YMAX - ROOM_MIN - 3);

    monke.x = gridX + 0.5;
    monke.y = gridY + 0.5;
    monke.z = MONKE_Z;
    monke.birthTime = tFull;
    monke.angleDeg = rndD(0.0, 360.0);

    goldMonkes.push_back(monke);

    if ((int)goldMonkes.size() > MONKE_MAX_CNT)
    {
        goldMonkes.erase(goldMonkes.begin());
    }
}

void updGoldMonkes(double delta_time)
{
    if (gameEnd || paused)
    {
        return;
    }

    monkeSpawnAcc += delta_time;

    while (monkeSpawnAcc >= MONKE_SPAWN_TIME)
    {
        spawnGoldMonke();
        monkeSpawnAcc -= MONKE_SPAWN_TIME;
    }

    std::vector<GoldMonke> aliveMonkeys;
    aliveMonkeys.reserve(goldMonkes.size());

    for (size_t i = 0; i < goldMonkes.size(); ++i)
    {
        double age = tFull - goldMonkes[i].birthTime;

        if (age <= MONKE_LIFE)
        {
            aliveMonkeys.push_back(goldMonkes[i]);
        }
    }

    goldMonkes = aliveMonkeys;
}

void addScore(int points)
{
    if (points <= 0)
    {
        return;
    }

    score += points;
}

void startMonkeInv()
{
    inv = true;
    monkeInvOn = true;
    invTime = 15.0;
}

void addMonkes(int count)
{
    if (count <= 0)
    {
        return;
    }

    int previousCount = monkeCnt;

    monkeCnt += count;
    addScore(count * 200);

    int previousMilestone = previousCount / 20;
    int currentMilestone = monkeCnt / 20;
    int passedMilestones = currentMilestone - previousMilestone;

    if (passedMilestones > 0)
    {
        addScore(passedMilestones * 1500);
        startMonkeInv();
    }
}

void keyAddMonkes()
{
    bool oKey =
        gl.isKeyPressed('O') ||
        ((GetAsyncKeyState('O') & 0x8000) != 0);

    if (oKey && !oPrev && !gameEnd)
    {
        addMonkes(9);
    }

    oPrev = oKey;
}

void takeMonkes()
{
    if (gameEnd || paused)
    {
        return;
    }

    std::vector<GoldMonke> remainingMonkeys;
    remainingMonkeys.reserve(goldMonkes.size());

    for (size_t i = 0; i < goldMonkes.size(); ++i)
    {
        double dx = carX - goldMonkes[i].x;
        double dy = carY - goldMonkes[i].y;
        double distanceToMonkey = sqrt(dx * dx + dy * dy);

        if (distanceToMonkey <= 0.9)
        {
            addMonkes(1);
            spawnMonkeRing(goldMonkes[i].x, goldMonkes[i].y, ROOM_MIN + 0.03);
        }
        else
        {
            remainingMonkeys.push_back(goldMonkes[i]);
        }
    }

    goldMonkes = remainingMonkeys;
}

void checkEnemyHit()
{
    if (gameEnd || paused)
    {
        return;
    }

    std::vector<EnemyCar> aliveCars;
    aliveCars.reserve(enemyCars.size());

    bool killedEnemyCar = false;

    for (size_t i = 0; i < enemyCars.size(); ++i)
    {
        double dx = enemyCars[i].x - carX;
        double dy = enemyCars[i].y - carY;

        double dist = sqrt(dx * dx + dy * dy);

        if (dist <= ENEMY_HIT_R)
        {
            if (inv)
            {
                killedEnemyCar = true;
                addScore(100);
                spawnBoom(enemyCars[i].x, enemyCars[i].y, 0.45 * CAR_SCL);
                continue;
            }

            setGameEnd();
            return;
        }

        aliveCars.push_back(enemyCars[i]);
    }

    if (killedEnemyCar)
    {
        enemyCars = aliveCars;
    }
}
