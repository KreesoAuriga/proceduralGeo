#pragma once

#include "common.h"
#include "userInput.h"

class SystemWindow
{
protected:
    GLFWwindow* m_window_object;

    void M_InitializeWindow();

public:
    explicit SystemWindow();
    ~SystemWindow();

    [[nodiscard]] bool isOpen() const;
    void update() const;
};