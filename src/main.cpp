
#include <stdio.h>
#include "ui.h"

const char* app_name = "SteganographyApp";

int main() {

    GLFWwindow* window;
    if(!initUi(window,app_name)) return 1;

    // Головний цикл
    while (!glfwWindowShouldClose(window)) {

        if(!UIUpdate(window)) break;

    }  

    closeUI(window);

    return 0;
}

