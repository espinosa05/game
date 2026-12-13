#include <be/be_app_entry.h>
#include <be/be_window.h>
#include <be/be_layer.h>
#include <be/be_engine.h>
#include <be/be_core.h>

#include <core/cstr.h>
#include <core/utils.h>
#include <core/wm.h>
#include <core/wm_utils.h>
#include <core/log.h>

static struct wm_window_info *window_settings_on_attach(BeEngine *be);
static void window_settings_on_detach(BeEngine *be, struct wm_window_info *info);

static BeCoreInfo * core_info_on_attach(BeEngine *be);
static void core_info_on_detach(BeEngine *be, BeCoreInfo *info);

static void *be_sample_on_attach(BeEngine *be);
static void be_sample_on_update(BeEngine *be, void *ctx);
static void be_sample_on_suspend(BeEngine *be, void *ctx);
static void be_sample_on_activate(BeEngine *be, void *ctx);
static void be_sample_on_detach(BeEngine *be, void *ctx);

void be_app_init(BeEngine *be)
{
    be_push_layer(be, BE_LAYER_CONTEXT_ONLY(window_settings));
    be_push_layer(be, BE_LAYER_CONTEXT_ONLY(core_info));
}

void be_app_entry(BeEngine *be, struct cli_args args)
{
    UNUSED(args);
    be_push_layer(be, BE_LAYER_SPEC(be_sample));
}

static struct wm_window_info *window_settings_on_attach(BeEngine *be)
{
    struct wm_window_info *info = be_alloc_tran(be, sizeof(*info), 1);
    info->title     = "sample project";
    info->width     = 1200;
    info->height    = 720;
    info->x_pos     = X_POS_CENTERED;
    info->y_pos     = Y_POS_CENTERED;
    info->force_size = TRUE;

    return info;
}

static void window_settings_on_detach(BeEngine *be, struct wm_window_info *info)
{
    UNUSED(be);
    UNUSED(info);
}

static BeCoreInfo *core_info_on_attach(BeEngine *be)
{
    BeCoreInfo *core_info = be_alloc_tran(be, sizeof(*core_info), 1);
    core_info->max_cmp_types = 512;

    return core_info;
}

static void core_info_on_detach(BeEngine *be, BeCoreInfo *info)
{
    UNUSED(be);
    UNUSED(info);
}

enum cmp_ids {
    CMP_ID_DIR, /* direction */
    CMP_ID_ACC, /* acceleration */
    CMP_ID_POS, /* position */
    CMP_ID_ROT, /* rotation */
    CMP_ID_INR, /* inertia */
    CMP_ID_AST, /* agent state */
};

enum entity_ids {
    ENTITY_ID_MOVER,
    ENTITY_ID_GRAVITY,
    ENTITY_ID_INERTIA,

    ENTITY_ID_BLOCK,
    ENTITY_ID_AGENT,
};

#define MAX_CMP_ID USZ(4096)
static void *be_sample_on_attach(BeEngine *be)
{
    BeLayer *core_layer = be_get_layer_by_name(be, "be_core");
    BeCore *core = core_layer->context;

    BeComponentDescription cmp_descs[] = {
        BE_CMP_DESC_INIT(CMP_ID_DIR, Vec3f, MAX_CMP_ID),
        BE_CMP_DESC_INIT(CMP_ID_ACC, f32,   MAX_CMP_ID),
        BE_CMP_DESC_INIT(CMP_ID_POS, Vec3f, MAX_CMP_ID),
        BE_CMP_DESC_INIT(CMP_ID_ROT, Vec3f, MAX_CMP_ID),
        BE_CMP_DESC_INIT(CMP_ID_INR, f32,   MAX_CMP_ID),
        BE_CMP_DESC_INIT(CMP_ID_MSH, f32,   MAX_CMP_ID),
        BE_CMP_DESC_INIT(CMP_ID_AST, u64,   MAX_CMP_ID),
    };

    BeEntityDescription entity_descs[] = {
        /* positional and physics entities */
        BE_ENTITY_DESC_INIT(ENTITY_ID_MOVER,    mover,      BE_CMP_IDS(CMP_ID_ACC, CMP_ID_DIR, CMP_ID_POS, CMP_ID_ROT)),
        BE_ENTITY_DESC_INIT(ENTITY_ID_GRAVITY,  garvity,    BE_CMP_IDS(CMP_ID_ACC, CMP_ID_DIR)),
        BE_ENTITY_DESC_INIT(ENTITY_ID_INERTIA,  inertia,    BE_CMP_IDS(CMP_ID_ACC)),

        BE_ENTITY_DESC_INIT(ENTITY_ID_BLOCK,    block,      BE_CMP_IDS(CMP_ID_ACC, CMP_ID_DIR, CMP_ID_POS, CMP_ID_ROT)),
        BE_ENTITY_DESC_INIT(ENTITY_ID_AGENT,    agent,      BE_CMP_IDS(CMP_ID_AST)),
    };

    for (usz i = 0; i < ARRAY_SIZE(cmp_descs); ++i) {
        be_core_ad_component_type(be, core, cmp_descs[i]);
    }


    return NULL;
}

static void be_sample_on_update(BeEngine *be, void *ctx)
{
    UNUSED(ctx);
    BeLayer *win_layer = be_get_layer_by_name(be, "be_window");
    BeWindow *win = win_layer->context;

    if (win->input.esc || win->input.q)
        be->run = FALSE;
}

static void be_sample_on_suspend(BeEngine *be, void *ctx)
{
    UNUSED(be);
    UNUSED(ctx);
}

static void be_sample_on_activate(BeEngine *be, void *ctx)
{
    UNUSED(be);
    UNUSED(ctx);
}

static void be_sample_on_detach(BeEngine *be, void *ctx)
{
    UNUSED(be);
    UNUSED(ctx);
}

