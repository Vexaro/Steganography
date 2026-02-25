
#include <stdio.h>
#include "ui.h"

const char* app_name = "SteganographyApp";

int main() {

    GLFWwindow* window;
    if(!InitUi(window,app_name)) return 1;

    // Головний цикл
    while (!glfwWindowShouldClose(window)) {

        if(!UIUpdate(window)) break;

    }  

    CloseUI(window);

    return 0;
}

