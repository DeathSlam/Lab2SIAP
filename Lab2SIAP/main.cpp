#include <iostream>
#include <iomanip>
#include <cmath>
#include <ctime>

using namespace std;

#define N 5

void processMatrix(float m[N][N]);
void minMaxMatrix(float m[N][N], float& min, float& max);
void minMaxTriangle(float m[N][N], bool lower, float& min, float& max);
void minMaxMainDiag(float m[N][N], float& min, float& max);
void minMaxSecDiag(float m[N][N], float& min, float& max);
float averageMatrix(float m[N][N]);
float averageTriangle(float m[N][N], bool lower);
void rowsInfo(float m[N][N]);
void colsInfo(float m[N][N]);
float closestToAverage(float m[N][N]);

int main()
{
    srand(time(0));

    float m[N][N];

    int i, j;

    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            m[i][j] = rand() % 100 / 10.0f;

    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
            cout << setw(8) << fixed << setprecision(2) << m[i][j];
        cout << endl;
    }

    processMatrix(m);

    return 0;
}

void processMatrix(float m[N][N])
{
    float min, max;

    minMaxMatrix(m, min, max);
    cout << "\n\nMatrix min: " << min << " max: " << max;

    minMaxTriangle(m, true, min, max);
    cout << "\nLower triangle min: " << min << " max: " << max;

    minMaxTriangle(m, false, min, max);
    cout << "\nUpper triangle min: " << min << " max: " << max;

    minMaxMainDiag(m, min, max);
    cout << "\nMain diagonal min: " << min << " max: " << max;

    minMaxSecDiag(m, min, max);
    cout << "\nSecondary diagonal min: " << min << " max: " << max;

    cout << "\nAverage matrix: " << averageMatrix(m);
    cout << "\nAverage lower: " << averageTriangle(m, true);
    cout << "\nAverage upper: " << averageTriangle(m, false);

    cout << "\nClosest to average: " << closestToAverage(m) << endl;

    rowsInfo(m);
    colsInfo(m);
}

void minMaxMatrix(float m[N][N], float& min, float& max)
{
    min = max = m[0][0];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        {
            if (m[i][j] < min) min = m[i][j];
            if (m[i][j] > max) max = m[i][j];
        }
}

void minMaxTriangle(float m[N][N], bool lower, float& min, float& max)
{
    bool initialized = false;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if ((lower && i >= j) || (!lower && i <= j))
            {
                if (!initialized)
                {
                    min = max = m[i][j];
                    initialized = true;
                }
                if (m[i][j] < min) min = m[i][j];
                if (m[i][j] > max) max = m[i][j];
            }
}

void minMaxMainDiag(float m[N][N], float& min, float& max)
{
    min = max = m[0][0];
    for (int i = 0; i < N; i++)
    {
        if (m[i][i] < min) min = m[i][i];
        if (m[i][i] > max) max = m[i][i];
    }
}

void minMaxSecDiag(float m[N][N], float& min, float& max)
{
    min = max = m[0][N - 1];
    for (int i = 0; i < N; i++)
    {
        if (m[i][N - 1 - i] < min) min = m[i][N - 1 - i];
        if (m[i][N - 1 - i] > max) max = m[i][N - 1 - i];
    }
}

float averageMatrix(float m[N][N])
{
    float sum = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            sum += m[i][j];
    return sum / (N * N);
}

float averageTriangle(float m[N][N], bool lower)
{
    float sum = 0;
    int count = 0;

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if ((lower && i >= j) || (!lower && i <= j))
            {
                sum += m[i][j];
                count++;
            }
    return sum / count;
}

void rowsInfo(float m[N][N])
{
    cout << "\n\nRows info:\n";
    for (int i = 0; i < N; i++)
    {
        float sum = 0, min = m[i][0], max = m[i][0];
        for (int j = 0; j < N; j++)
        {
            sum += m[i][j];
            if (m[i][j] < min) min = m[i][j];
            if (m[i][j] > max) max = m[i][j];
        }
        cout << "Row " << i + 1
            << " sum=" << sum
            << " min=" << min
            << " max=" << max << endl;
    }
}

void colsInfo(float m[N][N])
{
    cout << "\nColumns info:\n";
    for (int j = 0; j < N; j++)
    {
        float sum = 0, min = m[0][j], max = m[0][j];
        for (int i = 0; i < N; i++)
        {
            sum += m[i][j];
            if (m[i][j] < min) min = m[i][j];
            if (m[i][j] > max) max = m[i][j];
        }
        cout << "Column " << j + 1
            << " sum=" << sum
            << " min=" << min
            << " max=" << max << endl;
    }
}

float closestToAverage(float m[N][N])
{
    float avg = averageMatrix(m);
    float closest = m[0][0];
    float minDiff = fabsf(m[0][0] - avg);

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        {
            float diff = fabsf(m[i][j] - avg);
            if (diff < minDiff)
            {
                minDiff = diff;
                closest = m[i][j];
            }
        }
    return closest;
}