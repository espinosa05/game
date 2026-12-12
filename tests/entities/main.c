#include <ntt/ntt.h>
#include <core/cli.h>
#include <core/os.h>

struct context {
    struct m_arena arena;
    NttComponentDescriptionList cmp_desc_list;
};

void context_init(struct context *ctx);

int main(int argvc, char **argv)
{
    struct context ctx = {0};

    return OS_EXIT_SUCCESS;
}

u8 mem_buffer[MB_SIZE * 100] = {0};
void context_init(struct context *ctx)
{
    struct m_arena_info info = {0};
    info.external = TRUE;
    info.mem_size = sizeof(mem_buffer);
    info.buffer = mem_buffer;
    m_arena_init(&ctx->arena, info);


}
