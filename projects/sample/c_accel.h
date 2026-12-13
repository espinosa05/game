#ifndef __C_ACCEL_H__
#define __C_ACCEL_H__

#include <core/math.h>
#include <core/memory_macros.h>

typedef struct {
    MM_ARRAY_MEMBERS(Vec3);
} Vec3s;

void cmp_accel_init(NttComponentHeader accel_cmps);
void cmp_accel_update(NttComponentHeader accel_cmps);
void cmp_accel_cleanup(NttComponentHeader accel_cmps);

void cmp_dir_init(NttComponentHeader dir_cmps);
void cmp_dir_update(NttComponentHeader dir_cmps);
void cmp_dir_cleanup(NttComponentHeader dir_cmps);



void cmp_pos_init(NttComponentHeader pos_cmps);
void cmp_pos_update(NttComponentHeader pos_cmps);
void cmp_pos_cleanup(NttComponentHeader pos_cmps);



#endif /* __C_ACCEL_H__ */
