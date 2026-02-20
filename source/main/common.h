#pragma once

#include <chrono>
#include <fstream>
#include <glew.h>
#include <glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <string>
#include <unordered_map>

#include "commonMacros.h"
#include "GLMacros.h"
#include "HeapBuffer.h"
#include "systemConstants.h"
#include "systemVariables.h"

const char* fileToHeap(const char* file_path, unsigned int num_chars_reserve, bool null_terminated); // NOLINT(readability-redundant-declaration)