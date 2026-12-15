/* S2D, 0x8008DA80. Collect the visible map tiles and rotating markers. */
#include <persona/s2d/s2d.h>
#include <persona/s2d/model.h>

#define MAP_BASE 0x80122000U

typedef struct
{
    u_long* vertices;
    u_long  n_vertices;
    u_long* normals;
    u_long  n_normals;
    u_long* primitives;
    u_long  n_primitives;
    long    scale;
} MapTmd;

extern SVECTOR D_80064F60;
extern s8*     D_800A4F00[];
extern int     D_800A4F84[4][2];
extern short   D_800B8FD4, D_800B8FD8;
extern u_char  D_800B8A74[];
extern u_long  g_model_objs[256];
extern u_short g_map_id;
extern int     func_80094FF8(void);
extern int     D_80122004;

int func_8008DA80(void)
{
    MATRIX  rotations[4], fast, slow;
    SVECTOR rotation      = D_80064F60;
    u_short(*cells)[200]  = (u_short(*)[200])(*(u_int*)MAP_BASE + MAP_BASE);
    u_char(*markers)[200] = (u_char(*)[200])(D_80122004 + MAP_BASE);
    S2dMapObj*   o        = g_map_objs;
    int          i, j, n;
    int          dx, dy, x, y, sx, sy, width, count;
    signed char* run;
    /* JP1 reads the previous marker in the debug overlay. Forcing that
          overlay on before the first cell can read an undefined byte.
          Both normal input layouts disable the toggle. */
    u_char  marker;
    MapTmd* t;
    g_map_xform.rot.vy &= 4095;
    for (i = 0; i < 4; i++)
    {
        rotation.vy = i * 1024;
        RotMatrix(&rotation, &rotations[i]);
    }
    rotation.vy = g_s2d_frame * 112;
    RotMatrix(&rotation, &fast);
    rotation.vy = g_s2d_frame * 16;
    RotMatrix(&rotation, &slow);
    g_map_obj_count = 0;
    /* Each view lists a count followed by signed (x, y, width) runs. */
    run   = D_800A4F00[g_map_xform.rot.vy >> 7];
    count = *run++;
    dx    = D_800A4F84[(g_map_xform.rot.vy >> 10) & 3][0];
    dy    = D_800A4F84[(g_map_xform.rot.vy >> 10) & 3][1];
    for (n = 0; n < count; n++)
    {
        sx     = (*run++ - 1) * dx;
        sy     = *run++ * dy;
        width  = *run++;
        width += 2;
        x      = D_800B8FD4 + sx;
        if (x < 0)
            x += 200;
        y = D_800B8FD8 + sy;
        if (y < 0)
            y += 200;
        for (j = 0; j < width; j++)
        {
            u_short value;
            int     col;
            if (x + j * dx < 0)
                col = x + j * dx + 200;
            else
                col = x + j * dx;
            value = cells[y % 200][col % 200];
            if (D_800A4CFC.unk04 == 1)
            {
                if (value & 0x400)
                {
                    MATRIX* transform;
                    o->kind          = 128;
                    o->obj.tmd       = (u_long*)(g_models[0].objs + (6 + 1) * 7);
                    t                = (MapTmd*)o->obj.tmd;
                    *t->primitives  &= 0xff000000;
                    t                = (MapTmd*)o->obj.tmd;
                    *t->primitives  |= t->n_primitives;
                    o->obj.attribute = 0;
                    o->obj.coord2    = &o->coord;
                    if (D_800B8A74[marker] == 1)
                        transform = &fast;
                    else
                        transform = &slow;
                    transform->t[0] = (sx + j * dx) * 640;
                    transform->t[1] = 0;
                    transform->t[2] = sy * 640;
                    o->coord.coord  = *transform;
                    o->coord.flg    = 0;
                    goto append_tile;
                }
            }
            else if ((value & 255) != 255)
            {
                u_long  model;
                MATRIX* transform;
                o->kind = value >> 15;
                model   = g_model_objs[value & 255];
                /* The high bits select the side that may display the model. */
                i = model >> 30;
                if (!(model & 0xc0000000) || g_map_side == i - 1)
                    o->obj.tmd = (u_long*)((model & 0x3fffffff) | 0x80000000);
                else
                    o->obj.tmd = (u_long*)((g_model_objs[0] & 0x3fffffff) | 0x80000000);
                o->obj.attribute = 0;
                if ((value & 255) == 177)
                    o->obj.attribute = 0x40000400;
                /* JP1 reloads and writes back the flags between the two tile tests. */
                o->obj.attribute = o->obj.attribute;
                if ((value & 255) == 193)
                    o->obj.attribute |= 0x40000000;
                o->obj.coord2   = &o->coord;
                transform       = &rotations[(value >> 8) & 3];
                transform->t[0] = (sx + j * dx) * 640;
                transform->t[1] = 0;
                transform->t[2] = sy * 640;
                o->coord.coord  = *transform;
                o->coord.flg    = 0;
            append_tile:
                o++;
                if (++g_map_obj_count >= 160)
                    return -1;
            }
            marker = markers[y % 200][col % 200];
            if (marker && D_800B8A74[marker])
            {
                MATRIX* transform;
                o->kind          = 128;
                o->obj.tmd       = (u_long*)(g_models[0].objs + 6 * 7 + D_800B8A74[marker] * 7);
                t                = (MapTmd*)o->obj.tmd;
                *t->primitives  &= 0xff000000;
                t                = (MapTmd*)o->obj.tmd;
                *t->primitives  |= t->n_primitives;
                o->obj.attribute = 0;
                o->obj.coord2    = &o->coord;
                if (D_800B8A74[marker] == 1)
                    transform = &fast;
                else
                    transform = &slow;
                transform->t[0] = (sx + j * dx) * 640;
                transform->t[1] = 0;
                transform->t[2] = sy * 640;
                o->coord.coord  = *transform;
                o->coord.flg    = 0;
                o++;
                if (++g_map_obj_count >= 160)
                    return -1;
            }
        }
    }
    {
        int result = g_map_id;
        if (result == 0)
            result = func_80094FF8();
        return result;
    }
}
