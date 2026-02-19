#include "ui.h"

bool setWindow (GLFWwindow* window);

bool initUi(GLFWwindow*& window, const char* app_name) {
    // 1. Ініціалізація GLFW
    if (!glfwInit()) return false;
    // Налаштування версії OpenGL (3.3 Core)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Створення вікна
    window = glfwCreateWindow(1280, 720, app_name, NULL, NULL);
    if (window == NULL) return 1;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Вмикаємо V-Sync

    // 2. Ініціалізація ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark(); // Темна тема

    // Налаштування шрифтів
    const char* font_path = "./res/fonts/SNPro-Regular.ttf";
    ImFontConfig config;
    config.MergeMode = false;
    ImFont* font = io.Fonts->AddFontFromFileTTF(font_path, 18.0f, &config, io.Fonts->GetGlyphRangesCyrillic());

    if (font == NULL) {
        return false;
    }

    // Налаштування платформи та рендерера
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");
    return true;

}
   
bool UIUpdate(GLFWwindow* window) {
            

        glfwPollEvents();

        // Початок нового кадру ImGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        
        // Побудова інтерфейсу
        if(!setWindow(window)) return false;

        // Рендеринг
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        return true;
}

bool closeUI(GLFWwindow* window) {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return true;
}

bool setWindow (GLFWwindow* window) {
    //Отримуємо розмір вікна GLFW
    int width, height;
    glfwGetWindowSize(window, &width, &height);

    //Встановлюємо позицію (0,0) та розмір вікна ImGui
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2((float)width, (float)height));

    //Додаємо прапорці, щоб прибрати зайві елементи керування
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoTitleBar | 
                                    ImGuiWindowFlags_NoResize | 
                                    ImGuiWindowFlags_NoMove | 
                                    ImGuiWindowFlags_NoCollapse;

    // 4. Створюємо вікно
    ImGui::Begin("MainView", NULL, window_flags);

    ImGui::Text("Це корінне вікно!");

    if (ImGui::Button("Вихід")) return false;
    ImGui::End();

    return true;
}