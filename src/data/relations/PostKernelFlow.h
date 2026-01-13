#pragma once
#include <string>
#include <vector>
#include <unordered_set>
#include "RuntimeFlow.h" // RuntimeObjectKind

namespace data::relations
{
enum class PostKernelRole
{
    Unknown,
    Attach,
    Use,
    Registry,
    Create,
    Load,
    Spawn,
    Destroy,
    Update,
    Resolve
};

struct PostKernelNode
{
    std::string function;
    std::vector<std::string> callees;

    PostKernelRole role = PostKernelRole::Unknown;

    // warum dieser role? (Tokens/Patterns)
    std::vector<std::string> evidence;
};

struct PostKernelFlow
{
    RuntimeObjectKind objectKind = RuntimeObjectKind::Unknown;
    std::string startFunction;     // sinkFunction aus Kernel
    std::vector<PostKernelNode> nodes;
};
}
