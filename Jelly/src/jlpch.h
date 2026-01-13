//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_JLPCH_H
#define JELLY_JLPCH_H

#include <memory>
#include <utility>
#include <functional>
#include <cstdint>

#include <iostream>
#include <sstream>

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include <algorithm>
#include <thread>

#ifdef JEL_PLATFORM_LINUX
    #include <glad/glad.h>
    #include <GLFW/glfw3.h> // must be after glad
#endif
#include <glm/glm.hpp>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "Log.h" //TODO: fix pch for adding own headers
#include "Asserts.h"

#ifdef JEL_PLATFORM_WINDOWS
    #define NOMINMAX // Prevent windows.h from defining min and max macros that conflict with std::min and std::max
    #include <Windows.h>
#endif

#endif //JELLY_JLPCH_H
