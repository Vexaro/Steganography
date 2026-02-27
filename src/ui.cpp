#include "ui.h"

char const * const title = "Steganography App";

ImVec4 const version_bg = ImVec4(0.92f, 0.98f, 0.88f, 1.0f); // Світло-салатовий
ImVec4 const version_text = ImVec4(0.35f, 0.65f, 0.25f, 1.0f); // Темно-зелений текст

ImVec4 const main_bg = ImVec4(0.871f, 0.871f, 0.871f, 1.0f);
ImVec4 const header_bg = ImVec4(0.9725, 0.9804, 0.9882, 1.0);
ImVec4 const sidebar_bg = header_bg;

ImVec4 const active_button = ImVec4(0.25f, 0.75f, 0.25f, 1.0f); 
ImVec4 const hover_button = ImVec4(0.35f, 0.85f, 0.35f, 1.0f);
ImVec4 const inactive_button = ImVec4(0.796f, 0.835f, 0.882f, 1.0f);

int const sidebar_width = 300;
int const mode_switcher_height = 48;
int const mode_switcher_spacing = 8;


char rsa_key[1024] = "-----BEGIN PUBLIC KEY-----\n...";
int mode = ENCODE; 

bool SetWindow (GLFWwindow* window);
void DrawHeader(void);
void DrawSidebar(void);
void DrawModeSwitcher(void);
void DrawKeyfield(void);


bool InitUi(GLFWwindow*& window, const char* app_name) {
    // 1. Ініціалізація GLFW
    if (!glfwInit()) return false;
    // Налаштування версії OpenGL (3.3 Core)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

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
        // Прибираємо рамки для всіх основних елементів
    style.WindowBorderSize = 0.0f;  // Для головних вікон
    style.ChildBorderSize  = 0.0f;  // Для BeginChild (твій сайдбар, хедер тощо)
    style.PopupBorderSize  = 0.0f;  // Для спливаючих меню
    style.FrameBorderSize  = 0.0f;  // Для кнопок, інпутів та чекбоксів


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


    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, main_bg);
    ImGui::Begin("MainView", NULL, window_flags);
    ImGui::PopStyleColor();


    DrawHeader();

    DrawSidebar();

    ImGui::PopStyleVar(2);
    ImGui::End();
    return true;
}

void DrawHeader(void) {
    float header_height = 60.0f;
    ImGui::PushStyleColor(ImGuiCol_ChildBg, header_bg);
    // Створюємо окрему зону для хедера
    ImGui::BeginChild("TopHeader", ImVec2(0, header_height), false);
    ImGui::PopStyleColor();
    // 1. Іконка та Назва (зліва)
    ImGui::SetCursorPos(ImVec2(20, 15));
    
    // Малюємо "логотип" (зелений квадратик із закругленням)
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 logo_pos = ImGui::GetCursorScreenPos();
    draw_list->AddRectFilled(logo_pos, ImVec2(logo_pos.x + 32, logo_pos.y + 32), 
                             IM_COL32(34, 197, 94, 255), 8.0f); // #22C55E
    
    // Відступ для тексту після логотипу
    ImGui::SetCursorPosX(62); 
    ImGui::SetCursorPosY(20);
    ImGui::TextColored(ImVec4(0.11f, 0.15f, 0.21f, 1.0f), "Steganography Tool");

    // 2. Мітка версії (справа)
    float version_width = 65.0f;
    ImGui::SameLine(ImGui::GetWindowWidth() - version_width - 20);
    ImGui::SetCursorPosY(18);

    ImGui::PushStyleColor(ImGuiCol_ChildBg, version_bg);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.0f);
    
    ImGui::BeginChild("VersionBadge", ImVec2(version_width, 24), true, ImGuiWindowFlags_NoScrollbar);
        ImGui::SetCursorPos(ImVec2(8, 2));
        ImGui::PushStyleColor(ImGuiCol_Text, version_text);
        ImGui::Text("v1.0.0");
        ImGui::PopStyleColor();
    ImGui::EndChild();
    
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();

    // 3. Тонка лінія розділювача знизу хедера
    ImGui::SetCursorPosY(header_height - 1);
    ImGui::PushStyleColor(ImGuiCol_Separator, ImVec4(0.9f, 0.9f, 0.9f, 1.0f));
    ImGui::Separator();
    ImGui::PopStyleColor();

    ImGui::EndChild();
}   


void DrawSidebar(void) {
    ImGui::PushStyleColor(ImGuiCol_ChildBg, sidebar_bg);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(mode_switcher_spacing, 0));

    ImGui::BeginChild("Sidebar", ImVec2(sidebar_width, 0), true);
    
    DrawModeSwitcher();

    DrawKeyfield();

    // --- Решта елементів сайдбару ---
    ImGui::Dummy(ImVec2(0, 20));
    // ... RSA Key, Secret Data тощо ...

    ImGui::EndChild();
    
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(1);
    ImGui::SameLine();
}

void DrawModeSwitcher(void) {
    ImGui::Dummy(ImVec2(0,12));
    ImGui::SeparatorText("MODE");

    ImGui::PushStyleColor(ImGuiCol_ChildBg, main_bg); 
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
    ImGui::SetCursorPosX(mode_switcher_spacing);
    ImGui::BeginChild("ModeSwitcher", ImVec2(sidebar_width - mode_switcher_spacing * 2, mode_switcher_height), true, ImGuiWindowFlags_NoScrollbar);
    ImGui::SetCursorPos(ImVec2(mode_switcher_spacing, mode_switcher_spacing)); 
    
    ImGui::PushStyleColor(ImGuiCol_Button, mode == ENCODE ? active_button: main_bg);
    ImGui::PushStyleColor(ImGuiCol_Text, mode == ENCODE? ImVec4(1,1,1,1) : ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
    
    if (ImGui::Button("Encode", ImVec2((sidebar_width - (mode_switcher_spacing * 4))/2, mode_switcher_height - mode_switcher_spacing*2))){
        mode = ENCODE;
    }
    
    ImGui::PopStyleColor(2);
    
    ImGui::SameLine();

    ImGui::PushStyleColor(ImGuiCol_Button, mode == DECODE ? active_button: main_bg);
    ImGui::PushStyleColor(ImGuiCol_Text, mode == DECODE? ImVec4(1,1,1,1) : ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
    if (ImGui::Button("Decode", ImVec2((sidebar_width - (mode_switcher_spacing * 6))/2, mode_switcher_height - mode_switcher_spacing*2))) {
        mode = DECODE;
    }
    ImGui::PopStyleColor(2);

    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}

void DrawKeyfield(void) {
    switch (mode)
    {
    case ENCODE:
        /* code */
        break;
    case DECODE:
        break;
    default:
        break;
    }
}