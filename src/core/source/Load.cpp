#include "Load.h"
#include <fstream>
#include <sstream>

namespace core::source
{

bool Load::loadImpl(const data::global::ClassifiedFile& cf,
                    data::global::LoadedFile& out)
{
    if (cf.domain != data::global::ClassifyDomain::Source)
        return false;

    std::ifstream in(cf.entry.absolutePath);
    if (!in.is_open())
        return false;

    std::ostringstream ss;
    ss << in.rdbuf();
    const std::string text = ss.str();

    out.rawData.assign(text.begin(), text.end());
    return true;
}

}
