#ifndef __NTT_NTT_H__
#define __NTT_NTT_H__

#include <core/types.h>
#include <core/memory.h>
#include <core/memory_macros.h>
#include <core/memory_arena.h>

#define EACH_NTT_COMPONENT_HEADER_NODE(e, l) NttComponentHeaderListNode *e = (l).first; e->next; e = e->next

typedef struct {
    MM_ARRAY_MEMBERS(void);
} NttComponentGenericArray;

typedef void (*NttComponentBehaviour) (NttComponentGenericArray array);
typedef struct {
    NttComponentBehaviour init_behaviour;
    NttComponentBehaviour update_behaviour;
    NttComponentBehaviour cleanup_behaviour;
    NttComponentGenericArray array;
} NttComponentHeader;

typedef struct _NttComponentHeaderListNode {
    struct _NttComponentHeaderListNode *next;
    struct _NttComponentHeaderListNode *prev;
    NttComponentHeader header;
} NttComponentHeaderListNode;

typedef struct {
    NttComponentHeaderListNode *first;
    NttComponentHeaderListNode *last;
    MM_SPARSE_SET_MEMBERS(NttComponentHeaderListNode); /* buffer containing all the entries */
} NttComponentHeaderList;

void ntt_component_header_list_init_ar(NttComponentHeaderList *list, usz cap, struct m_arena *arena);
void ntt_component_header_list_append(NttComponentHeaderList *list, NttComponentHeader header);
void ntt_component_header_list_remove(NttComponentHeaderList *list, NttComponentHeaderListNode *node_ref);
void ntt_component_header_list_get_node(NttComponentHeaderList *list, usz index, NttComponentHeaderListNode *node_ref);

typedef struct {
    NttComponentBehaviour init_behaviour;
    NttComponentBehaviour update_behaviour;
    NttComponentBehaviour cleanup_behaviour;
} NttComponentDescription;

#endif /* __NTT_NTT_H__ */
