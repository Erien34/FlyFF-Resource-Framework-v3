#include "controller/DataController.h"
#include "log/Log.h"
#include "ui/UiController.h"
#include "data/global/ProjectContext.h"

int main(int argc, char** argv)
{
    (void)argc; (void)argv;

    core::Log::info("FlyFF Framework - Start");

    data::global::ProjectContext context;

    core::DataController data;
    data.initialize(".", context);

    ui::UiController ui;
    ui.injectDataController(&data);
    ui.injectProjectContext(&context);

    if (!ui.initialize("FlyFF Framework", 1280, 720))
        return 1;

    ui.run();

    core::Log::info("FlyFF Framework - Exit");
    return 0;
}
