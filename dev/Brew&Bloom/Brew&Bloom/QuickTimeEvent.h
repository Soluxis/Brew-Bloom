#pragma once

// Real-time minigames. Neither advances the simulated shop clock.
class QuickTimeEvent
{
public:
    static int RunDirectionalQTE(int sequenceLength, float timeLimit);
    static int RunTimingQTE(int targetWidth, float cursorSpeed);
};
