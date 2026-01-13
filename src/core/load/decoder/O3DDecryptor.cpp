#include "O3DDecryptor.h"
#include "core/helper/O3DDecryptor.h"
#include "log/Log.h"
#include <cstdint>
#include <vector>

namespace core::load
{

bool O3DDecryptor::canDecode(const data::asset::DecoderContext& ctx,
                             const std::vector<uint8_t>&) const
{
    return ctx.file.entry.extension == "o3d";
}

bool O3DDecryptor::decode(const data::asset::DecoderContext& ctx,
                          std::vector<std::uint8_t>& data)
{
    std::vector<std::uint8_t> out;
    std::uint8_t usedKey = 0;
    std::string error;

    if (!core::helper::O3DDecryptor::decryptAuto(out, data, &usedKey, &error))
    {
        Log::warn(
            "[O3DDecryptor] Failed to decrypt '" +
            ctx.file.entry.absolutePath + "': " + error
            );
        return false;
    }

    if (usedKey != 0xFF)
    {
        Log::info(
            "[O3DDecryptor] Decrypted '" +
            ctx.file.entry.absolutePath + "' with key=" +
            std::to_string(usedKey)
            );
    }

    data.swap(out);
    return true;
}

}
