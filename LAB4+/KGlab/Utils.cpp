#include "GameState.h"

double clampD(double value, double minValue, double maxValue)
{
    if (value < minValue)
    {
        return minValue;
    }

    if (value > maxValue)
    {
        return maxValue;
    }

    return value;
}


double modelAlpha()
{
    if (modelAlphaOverride >= 0.0)
    {
        return clampD(modelAlphaOverride, 0.0, 1.0);
    }

    return alphaOn ? 0.42 : 1.0;
}

double rndD(double minValue, double maxValue)
{
    double t = (double)rand() / (double)RAND_MAX;
    return minValue + (maxValue - minValue) * t;
}

double moveToD(double current, double target, double maxStep)
{
    double delta = target - current;

    if (fabs(delta) <= maxStep)
    {
        return target;
    }

    if (delta > 0.0)
    {
        return current + maxStep;
    }

    return current - maxStep;
}

std::wstring fmtTime(double timeSeconds)
{
    int totalCentiseconds = (int)(timeSeconds * 100.0);
    int totalSeconds = totalCentiseconds / 100;
    int centiseconds = totalCentiseconds % 100;
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;

    std::wstringstream timeStream;

    timeStream
        << minutes
        << L":"
        << std::setw(2) << std::setfill(L'0') << seconds
        << L"."
        << std::setw(2) << std::setfill(L'0') << centiseconds;

    return timeStream.str();
}

void loadRec()
{
    std::ifstream recordFile(REC_FILE);

    int loadedScore = 0;

    if (recordFile.is_open() && (recordFile >> loadedScore) && loadedScore >= 0)
    {
        bestScore = loadedScore;
        recLoaded = true;
    }
    else
    {
        bestScore = 0;
        recLoaded = false;
    }
}

void saveRec()
{
    std::ofstream recordFile(REC_FILE);

    if (recordFile.is_open())
    {
        recordFile << bestScore << std::endl;
    }
}

void saveScoreRec()
{
    if (recSaved)
    {
        return;
    }

    recSaved = true;

    if (!recLoaded || score > bestScore)
    {
        bestScore = score;
        recLoaded = true;
        saveRec();
    }
}
