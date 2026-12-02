#pragma once

#include <string>

class ShopRenderer
{
public:
    void ClearScreen() const;
    void ShowMainMenu() const;
    void ShowMessage(const std::string& message) const;
};