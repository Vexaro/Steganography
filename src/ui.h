#ifndef INC_UI_H
#define INC_UI_H

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h> 

bool initUi(GLFWwindow*& window, const char* app_name);
bool UIUpdate(GLFWwindow* window);
bool closeUI(GLFWwindow* window);

#endif