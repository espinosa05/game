#ifndef __BE_BE_COMPONENTS_H__
#define __BE_BE_COMPONENTS_H__

typedef struct {
    void (*init) (void *);
    void (*update) (void *);
    void (*cleanup) (void *);
    usz cmp_stride;
    usz max_cmp_count;
} BeComponentDescription;

#endif /* __BE_BE_COMPONENTS_H__ */
