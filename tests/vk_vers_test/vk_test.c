#include <core/vulkan.h>
#include <core/glslang.h>
#include <core/log.h>

int main(int argc, char **argv)
{
    INFO_LOG("GL_VK_VERSION:"STR_TABU64_X_FMT, GLSLANG_TARGET_VULKAN_1_4);
    INFO_LOG("NATIVE_VK_VERSION: "U64_X_FMT, VK_MAKE_VERSION(1, 4, 0));
    return 0;
}
