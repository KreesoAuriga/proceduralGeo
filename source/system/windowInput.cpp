#include "userInput.h"

void windowSizeCallback(GLFWwindow* window, const int width, const int height)
{
    GLCall( glViewport(0, 0, width, height) )
    g_window_width_px = width;
    g_window_height_px = height;
    updatePeriodicSystemVariables();
}