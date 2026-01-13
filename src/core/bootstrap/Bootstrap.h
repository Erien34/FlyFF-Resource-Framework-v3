#pragma once

#include "project/ProjectData.h"
#include <string>

namespace core::bootstrap
{
    class Bootstrap
    {
    public:
        static void run(ProjectData& project);
    };
}
