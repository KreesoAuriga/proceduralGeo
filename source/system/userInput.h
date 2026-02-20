#pragma once

#include "common.h"

void windowSizeCallback(GLFWwindow* window, int width, int height);
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
void cursorPosCallback(GLFWwindow* window, double x_pos, double y_pos);
void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);