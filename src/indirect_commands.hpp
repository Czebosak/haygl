#pragma once
#include <utils.hpp>

struct DrawElementsIndirectCommand {
    u32 count;
    u32 instance_count;
    u32 first_index;
    u32 base_vertex;
    u32 base_instance;
};
