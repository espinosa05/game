#include <ntt/ntt.h>

/* static function declaration start */
static void header_list_node_init(NttComponentHeaderListNode *node, NttComponentHeaderListNode *prev, NttComponentHeaderListNode *next);
/* static function declaration end */

void ntt_component_header_list_init_ar(NttComponentHeaderList *list, usz cap, struct m_arena *arena)
{
    mm_sparse_set_init_ar(list, cap, cap, arena);
    list->first = &mm_sparse_set_get(list, 0);
    list->last = &mm_sparse_set_get(list, 0);
    header_list_node_init(list->first, NULL, list->last);
    header_list_node_init(list->last, list->first, NULL);
}

void ntt_component_header_list_append(NttComponentHeaderList *list, NttComponentHeader header)
{
    UNUSED(list);
    UNUSED(header);
}

void ntt_component_header_list_remove(NttComponentHeaderList *list, NttComponentHeaderListNode *node_ref)
{
    UNUSED(list);
    UNUSED(node_ref);
}

void ntt_component_header_list_get_node(NttComponentHeaderList *list, usz index, NttComponentHeaderListNode *node_ref)
{
    UNUSED(list);
    UNUSED(index);
    UNUSED(node_ref);
}

static void header_list_node_init(NttComponentHeaderListNode *node, NttComponentHeaderListNode *prev, NttComponentHeaderListNode *next)
{
    node->prev = prev;
    node->next = next;
    node->header = (NttComponentHeader) {0};
}


