#include "ui.h"

ImVec4 const background = ImVec4(0.9725, 0.9804, 0.9882, 1.0);
ImVec4 const active_button = ImVec4(0.25f, 0.75f, 0.25f, 1.0f); 
ImVec4 const hover_button = ImVec4(0.35f, 0.85f, 0.35f, 1.0f);
ImVec4 const inactive_button = ImVec4(0.796f, 0.835f, 0.882f, 1.0f);

int const sidebar_width = 300;
int const mode_switcher_height = 48;
int const mode_switcher_spacing = 8;


char rsa_key[1024] = "-----BEGIN PUBLIC KEY-----\n...";
int mode = 0; // 0 - Encode, 1 - Decode

bool SetWindow (GLFWwindow* window);
void DrawSidebar(void);

bool InitUi(GLFWwindow*& window, const char* app_name) {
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
    ImGui::StyleColorsLight(); // Темна тема

    ImGuiStyle& style = ImGui::GetStyle();
    style.Colors[ImGuiCol_ButtonHovered] = hover_button ;
    style.FrameRounding = 6.0f;        // Закруглені кути кнопок і полів
    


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
        if(!SetWindow(window)) return false;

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

bool CloseUI(GLFWwindow* window) {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return true;
}

bool SetWindow (GLFWwindow* window) {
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

    
    //Створюємо вікно
    ImGui::PushStyleColor(ImGuiCol_WindowBg, background);
    ImGui::Begin("MainView", NULL, window_flags);
    ImGui::PopStyleColor();
    
    DrawSidebar();
    

    ImGui::End();
    return true;
}

void DrawSidebar() {
    ImGui::BeginChild("Sidebar", ImVec2(sidebar_width, 0), true);

    ImGui::SeparatorText("MODE");

    // 1. Створюємо "білий квадратик" (контейнер для кнопок)
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(1.0f, 1.0f, 1.0f, 1.0f)); 
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
    ImGui::BeginChild("ModeSwitcher", ImVec2(-mode_switcher_spacing, mode_switcher_height), true, ImGuiWindowFlags_NoScrollbar);
    ImGui::SetCursorPos(ImVec2(mode_switcher_spacing, mode_switcher_spacing)); 
    

    ImGui::PushStyleColor(ImGuiCol_Button, mode == 0 ? active_button: inactive_button);
    ImGui::PushStyleColor(ImGuiCol_Text, mode == 0? ImVec4(1,1,1,1) : ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
    if (ImGui::Button("Encode", ImVec2((sidebar_width - (mode_switcher_spacing * 6))/2, mode_switcher_height - mode_switcher_spacing*2))){
        mode = 0;
    }
    ImGui::PopStyleColor();
    ImGui::PopStyleColor();
    ImGui::SameLine();

    ImGui::PushStyleColor(ImGuiCol_Button, mode == 1 ? active_button: inactive_button);
    ImGui::PushStyleColor(ImGuiCol_Text, mode == 1? ImVec4(1,1,1,1) : ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
    if (ImGui::Button("Decode", ImVec2((sidebar_width - (mode_switcher_spacing * 6))/2, mode_switcher_height - mode_switcher_spacing*2))) {
        mode = 1;
    }
    ImGui::PopStyleColor();
    ImGui::PopStyleColor();
    
    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();

    // --- Решта елементів сайдбару ---
    ImGui::Dummy(ImVec2(0, 20));
    // ... RSA Key, Secret Data тощо ...

    ImGui::EndChild();
    ImGui::SameLine();
}