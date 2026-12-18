#pragma once
#include <string>
#include <cstddef>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

// Small, header-only console helpers. ANSI sequences are captured along
// with text, so the horizontal renderer can preserve color and alignment.
namespace ConsoleStyle
{
    inline bool& Enabled()
    {
        static bool enabled = false;
        return enabled;
    }

    inline void Initialize()
    {
#ifdef _WIN32
        HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (output != INVALID_HANDLE_VALUE && output != nullptr &&
            GetConsoleMode(output, &mode))
        {
            Enabled() = SetConsoleMode(output,
                mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
        }
#endif
    }

    inline const char* Code(const char* sequence)
    {
        return Enabled() ? sequence : "";
    }

    inline const char* Reset() { return Code("\033[0m"); }
    inline const char* Cyan() { return Code("\033[96m"); }
    inline const char* Green() { return Code("\033[92m"); }
    inline const char* Gold() { return Code("\033[93m"); }
    inline const char* Red() { return Code("\033[91m"); }
    inline const char* Purple() { return Code("\033[95m"); }
    inline const char* Dim() { return Code("\033[90m"); }

    inline std::string Paint(const std::string& text, const char* color)
    {
        return std::string(color) + text + Reset();
    }

    // Ignore ANSI color codes when measuring visible ASCII panel width.
    inline std::size_t VisibleWidth(const std::string& text)
    {
        std::size_t width = 0;
        for (std::size_t i = 0; i < text.size(); ++i)
        {
            if (text[i] == '\033' && i + 1 < text.size() && text[i + 1] == '[')
            {
                std::size_t end = text.find('m', i + 2);
                if (end != std::string::npos)
                {
                    i = end;
                    continue;
                }
            }
            ++width;
        }
        return width;
    }
}
