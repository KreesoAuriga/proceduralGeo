#include "userInput.h"

void cursorPosCallback(GLFWwindow* window, const double x_pos, const double y_pos)
{
    g_mouse_position_x_px = x_pos;
    g_mouse_position_y_px = y_pos;
}

void mouseButtonCallback(GLFWwindow* window, const int button, const int action, const int mods) {}