#include "QuickTimeEvent.h"
#include <conio.h>
#include <chrono>
#include <thread>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <random>
#include <vector>
#include <algorithm>
#include <cmath>

namespace
{
    using Clock = std::chrono::steady_clock;
    int RandomInt(int low, int high)
    {
        static std::mt19937 engine(std::random_device{}());
        return std::uniform_int_distribution<int>(low, high)(engine);
    }
    // Consume complete extended key sequences, including unrelated keys.
    int ReadKey()
    {
        int key = _getch();
        if (key == 0 || key == 224) return 256 + _getch();
        return key;
    }
    int Direction(int key)
    {
        switch (key)
        {
        case 328: case 'w': case 'W': return 0;
        case 331: case 'a': case 'A': return 1;
        case 336: case 's': case 'S': return 2;
        case 333: case 'd': case 'D': return 3;
        default: return -1;
        }
    }
    void Ready()
    {
        std::cout << "\n  Press Enter when ready. Escape during a QTE forfeits it.\n";
        while (ReadKey() != 13) {}
    }
    void Frame(const std::string& text)
    {
        std::cout << '\r' << std::left << std::setw(78) << text << std::flush;
    }
    void PauseFrame() { std::this_thread::sleep_for(std::chrono::milliseconds(15)); }
}

// ========================================
// DIRECTIONAL PREPARATION
// ========================================
int QuickTimeEvent::RunDirectionalQTE(int sequenceLength, float timeLimit)
{
    if (sequenceLength <= 0 || sequenceLength > 20 || timeLimit <= 0) return 0;
    const char* names[] = { "UP", "LEFT", "DOWN", "RIGHT" };
    std::vector<int> sequence;
    for (int i = 0; i < sequenceLength; ++i) sequence.push_back(RandomInt(0, 3));
    std::cout << "\n  PREPARE INGREDIENT - Arrow keys or WASD\n";
    Ready();
    int correct = 0, mistakes = 0;
    auto start = Clock::now();
    while (correct < sequenceLength)
    {
        double elapsed = std::chrono::duration<double>(Clock::now() - start).count();
        if (elapsed >= timeLimit) break;
        std::ostringstream line;
        line << "  ";
        for (int i = 0; i < sequenceLength; ++i)
            line << (i < correct ? "[OK]" : names[sequence[i]]) << ' ';
        line << " | " << std::fixed << std::setprecision(1) << timeLimit - elapsed << "s";
        Frame(line.str());
        if (_kbhit())
        {
            int key = ReadKey();
            if (key == 27) { std::cout << '\n'; return 0; }
            int direction = Direction(key);
            if (direction == sequence[correct]) ++correct;
            else if (direction != -1) ++mistakes;
        }
        PauseFrame();
    }
    std::cout << '\n';
    return std::max(0, static_cast<int>(std::lround(100.0 * correct / sequenceLength)) - 10 * std::min(mistakes, 10));
}

// ========================================
// TIMING-BASED STIRRING
// ========================================
int QuickTimeEvent::RunTimingQTE(int targetWidth, float cursorSpeed)
{
    if (targetWidth <= 0 || targetWidth > 60 || cursorSpeed <= 0) return 0;
    const int cells = 51;
    int center = RandomInt(15, 35);
    double halfWidth = targetWidth / 4.0; // Percent converted to half-width in cells.
    std::cout << "\n  STIR POTION - Press Enter inside the target (X = perfect, = = good).\n";
    Ready();
    auto start = Clock::now();
    while (true)
    {
        double elapsed = std::chrono::duration<double>(Clock::now() - start).count();
        if (elapsed >= 5.0) { std::cout << '\n'; return 0; }
        double phase = std::fmod(elapsed * cursorSpeed / 2.0, 100.0);
        int position = static_cast<int>(std::lround(phase > 50 ? 100 - phase : phase));
        std::string bar(cells, '-');
        for (int i = 0; i < cells; ++i)
        {
            double distance = std::abs(i - center);
            if (distance <= halfWidth / 4) bar[i] = 'X';
            else if (distance <= halfWidth) bar[i] = '=';
        }
        bar[position] = '|';
        Frame("  [" + bar + "]");
        if (_kbhit())
        {
            int key = ReadKey();
            if (key == 27) { std::cout << '\n'; return 0; }
            if (key == 13)
            {
                double distance = std::abs(position - center);
                double score = distance <= halfWidth / 4 ? 100 : distance <= halfWidth ?
                    100 - 30 * (distance - halfWidth / 4) / (halfWidth * 0.75) :
                    70 - 10 * (distance - halfWidth);
                std::cout << '\n';
                return std::max(0, static_cast<int>(std::lround(score)));
            }
        }
        PauseFrame();
    }
}
