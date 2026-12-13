
#include <be/be_core.h>
#include <ntt/ntt.h>

/* static function declaration start */
static void update_components(NttComponentHeaderList headers);
/* static function declaration end */
#define COMPONENT_HEADER_LIST_LENGTH 128

BeCore *be_core_on_attach(BeEngine *be)
{
    BeCore *core = be_alloc_perm(be, sizeof(*core), 1);

    BeLayer *core_info_layer = be_get_layer_by_name(be, "core_info");
    BeCoreInfo *core_info = core_info_layer->context;

    TODO("figure out if BE should just use the m_arena API to avoid stupid conversions like followed");
    struct m_arena init_arena = {0};
    struct m_arena_info init_arena_info = {0};
    init_arena_info.buffer      = be_alloc_perm(be, sizeof(NttComponentHeaderListNode), core_info->max_cmp_types);
    init_arena_info.mem_size    = sizeof(NttComponentHeaderListNode) * core_info->max_cmp_types;
    init_arena_info.external    = TRUE;
    m_arena_init(&init_arena, init_arena_info);

    ntt_component_header_list_init_ar(&core->cmp_headers, COMPONENT_HEADER_LIST_LENGTH, &init_arena);
    INFO_LOG(M_ARENA_FMT, M_ARENA_FMT_ARG(init_arena));

    be_detach_layer_by_name(be, "core_info");
    return core;
}

void be_core_on_update(BeEngine *be, BeCore *core)
{
    UNUSED(be);
    update_components(core->cmp_headers);
}

void be_core_on_event(BeEngine *be, BeCore *core)
{
    UNUSED(be);
    UNUSED(core);
}

void be_core_on_suspend(BeEngine *be, BeCore *core)
{
    UNUSED(be);
    UNUSED(core);
}

void be_core_on_activate(BeEngine *be, BeCore *core)
{
    UNUSED(be);
    UNUSED(core);
}

void be_core_on_detach(BeEngine *be, BeCore *core)
{
    UNUSED(be);
    UNUSED(core);
}

void be_core_add_component_type(BeEngine *be, BeCore *core, BeComponentDescription desc)
{
    void *cmp_array_buff = be_alloc_perm(be, desc.cmp_stride, desc.max_cmp_count);

    NttComponentHeader cmp_header = {0};
    cmp_header.init_behaviour = desc.init;
    cmp_header.update_behaviour = desc.update;
    cmp_header.cleanup_behaviour = desc.cleanup;
    mm_array_init_ext(&cmp_header.array, cmp_array_buff, desc.max_cmp_count);
    ntt_component_header_list_append(&core->cmp_headers, cmp_header);
}

static void update_components(NttComponentHeaderList headers)
{
    for (EACH_NTT_COMPONENT_HEADER_NODE(header_node, headers)) {
        NttComponentBehaviour cmp_update_behaviour = header_node->header.update_behaviour;
        NttComponentGenericArray cmp_array = header_node->header.array;
        cmp_update_behaviour(cmp_array);
    }
}
