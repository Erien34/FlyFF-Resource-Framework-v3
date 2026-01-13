#pragma once
#include <string>
#include <vector>

#include <SDL.h>
#include <SDL_opengl.h>

#include "imgui.h"
#include "backends/imgui_impl_sdl2.h"
#include "backends/imgui_impl_opengl3.h"

namespace core { class DataController; }
namespace data::global { struct ProjectContext; }
namespace ui { class DialogFirstRun; }

namespace ui
{

class UiController
{
public:
    UiController();
    ~UiController();

    bool initialize(const std::string& title, int width, int height);
    void run();
    void shutdown();

    // Dependency Injection
    void injectDataController(core::DataController* dc);
    void injectProjectContext(data::global::ProjectContext* ctx);

    void pushLog(const std::string& msg);

private:
    void beginFrame();
    void endFrame();
    void drawDockspace();
    void drawDebugConsole();

private:
    SDL_Window*   m_window = nullptr;
    SDL_GLContext m_glCtx  = nullptr;
    bool m_running = false;

    std::vector<std::string> m_logBuffer;

    DialogFirstRun* m_firstDialog = nullptr;

    core::DataController* m_dataController = nullptr;
    data::global::ProjectContext* m_context = nullptr;
};

} // namespace ui
