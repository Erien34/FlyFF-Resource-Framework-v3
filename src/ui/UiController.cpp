#include "UiController.h"
#include "state/DataState.h"
#include "ui/DialogFirstRun.h"
#include "controller/DataController.h"
#include "log/Log.h"

using namespace ui;

// =============================================================
// Constructor + Destructor
// =============================================================
UiController::UiController() {}
UiController::~UiController() { shutdown(); }


// =============================================================
// INIT (SDL + IMGUI + OPENGL)
// =============================================================
bool UiController::initialize(const std::string& title, int width, int height)
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0)
        return false;

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    m_window = SDL_CreateWindow(
        title.c_str(),
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        width, height,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
        );

    m_glCtx = SDL_GL_CreateContext(m_window);
    SDL_GL_MakeCurrent(m_window, m_glCtx);

    // ImGui Setup
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;  // Docking bleibt aktiv

    // 🚫 Multi-Viewport komplett deaktivieren
    io.ConfigFlags &= ~ImGuiConfigFlags_ViewportsEnable;
    io.ConfigViewportsNoDecoration = true;
    io.ConfigViewportsNoTaskBarIcon = true;

    io.BackendFlags &= ~ImGuiBackendFlags_PlatformHasViewports;
    io.BackendFlags &= ~ImGuiBackendFlags_RendererHasViewports;

    ImGui_ImplSDL2_InitForOpenGL(m_window, m_glCtx);
    ImGui_ImplOpenGL3_Init("#version 330");

    m_running = true;
    pushLog("UI Initialized.");
    return true;
}


// =============================================================
// MAIN LOOP
// =============================================================

void UiController::run()
{
    m_running = true;
    SDL_Event e;

    while (m_running)
    {
        // --------------------------------------------------
        // 1) UI entscheidet anhand ProjectContext
        // --------------------------------------------------
        if (m_context && m_context->firstRunRequired)
        {
            if (!m_firstDialog)
            {
                pushLog("Opening FirstRun dialog");
                m_firstDialog = new DialogFirstRun(m_dataController);
            }
        }

        // --------------------------------------------------
        // 2) SDL Events
        // --------------------------------------------------
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                m_running = false;

            ImGui_ImplSDL2_ProcessEvent(&e);
        }

        beginFrame();
        drawDockspace();

        // --------------------------------------------------
        // 3) First Run Dialog
        // --------------------------------------------------
        if (m_firstDialog)
        {
            m_firstDialog->draw();

            if (m_firstDialog->shouldClose)
            {
                delete m_firstDialog;
                m_firstDialog = nullptr;
            }
        }

        if (m_dataController)
            m_dataController->update();
        // (Future editors here)

        endFrame();
    }
}


// =============================================================
// FRAME CONTROL
// =============================================================
void UiController::beginFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();
}

void UiController::endFrame()
{
    ImGui::Render();
    glViewport(0, 0, 1280, 720);
    glClearColor(0.13f, 0.13f, 0.13f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    SDL_GL_SwapWindow(m_window);
}


// =============================================================
// DOCKSPACE (Deine gewünschte Version)
// =============================================================
void UiController::drawDockspace()
{
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGuiID dockspace_id    = ImGui::GetID("MainDockspace");

    ImGui::DockSpaceOverViewport(
        dockspace_id,
        viewport,
        ImGuiDockNodeFlags_None,
        nullptr
        );
}

// =============================================================
// DEBUG LOG WINDOW
// =============================================================
void UiController::drawDebugConsole()
{
    ImGui::Begin("Debug Log");
    for (auto& msg : m_logBuffer)
        ImGui::TextUnformatted(msg.c_str());
    ImGui::End();
}

void UiController::pushLog(const std::string& msg)
{
    m_logBuffer.push_back(msg);
}


// =============================================================
// CONNECT TO DATA CONTROLLER
// =============================================================
void UiController::injectProjectContext(data::global::ProjectContext* ctx)
{
    m_context = ctx;
}

void UiController::injectDataController(core::DataController* dc)
{
    m_dataController = dc;
}

// =============================================================
// SHUTDOWN
// =============================================================
void UiController::shutdown()
{
    // Nur wenn ImGui existiert
    if (ImGui::GetCurrentContext())
    {
        ImGui_ImplOpenGL3_Shutdown();     // <-- Erst Renderer Backend
        ImGui_ImplSDL2_Shutdown();         // <-- Dann SDL Backend

        ImGui::DestroyPlatformWindows();   // <-- Viewport Ressourcen freigeben (keine Nebenfenster)
        ImGui::DestroyContext();           // <-- Kontext zerstören (ganz zum Schluss!)
    }

    // SDL Fenster danach beenden
    if (m_window)
        SDL_DestroyWindow(m_window);

    SDL_Quit();
}
