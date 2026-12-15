/* S2D, 0x80094FF8. Update map-zero actors and submit the visible ones. */
#include <persona/s2d/s2d.h>
#include <libsnd.h>
typedef struct
{
    u_char      model, enabled, pad2[2], x, y, previousX, previousY;
    signed char speed, fracX, fracY, dx, dy, direction;
    u_char      pad14[3];
    signed char turn;
    u_char      pad18[18];
} MapActor;
typedef struct
{
    short values[8];
} ActorConstants;
extern ActorConstants D_80064FE0;
extern MapActor       D_800B0FAC[96];
extern signed char*   D_800A4F00[];
extern int            D_800A4F84[], D_800A4F88[];
extern short          D_800B8FD4, D_800B8FD8;
extern u_long         g_model_objs[256];
extern void           func_800945E0(void);
extern s32            func_80095700(MapActor*);
extern int            func_80094F9C(u_short, u_short);
extern int            sound_flags __asm__("D_800A5314+0x6C");

#ifndef PERSONA_TILE_MAP
#define PERSONA_TILE_MAP ((u_char*)0x80122000)
#endif
#define ACTOR_SEQ(i) (((short*)0x801F53A0)[i])

int func_80094FF8(void)
{
    MATRIX         matrix;
    SVECTOR        rotation;
    VECTOR         translation, scale;
    ActorConstants constants;
    int            rowOffset, rowCount, stepX, stepY, row, activeCount = 0;
    S2dMapObj*     object = &g_map_objs[g_map_obj_count];

    MapActor*    actor = D_800B0FAC;
    signed char* rows;
    int          xOffset, zOffset;
    int          heading;
    int          angle;
    int          i    = 0, j, startX, mapX, mapY, width;
    u_char*      base = PERSONA_TILE_MAP;
    u_int        offset, model;
    func_800945E0();

    /* Update the occupancy bit after each actor advances its script. */
    for (; i < 96; i++, actor++)
    {
        if (actor->enabled)
        {
            func_80095700(actor);
            offset                                                                                 = *(u_int*)base;
            (*(u_short*)((offset + actor->previousY * 400 + actor->previousX * 2) + (u_int)base)) &= ~0x800;
            (*(u_short*)((offset + actor->y * 400 + actor->x * 2) + (u_int)base))                 |= 0x800;
        }
    }

    /* Map zero stores the actor lookup rows in reverse Y order. */
    heading  = g_map_xform.rot.vy;
    rows     = D_800A4F00[g_map_xform.rot.vy >> 7];
    rowCount = *rows++;
    stepX    = *(int*)((char*)D_800A4F84 + (((short)heading >> 7) & 0x18));
    stepY    = *(int*)((char*)D_800A4F88 + (((short)heading >> 7) & 0x18));
    for (row = 0; row < rowCount; row++)
    {
        startX    = (*rows++ - 1) * stepX;
        rowOffset = *rows++ * stepY;
        width     = *rows++;
        width    += 2;
        mapX      = D_800B8FD4 + startX;
        if (mapX < 0)
            mapX += 200;
        mapY = D_800B8FD8 + rowOffset;
        if (mapY < 0)
            mapY += 200;
        for (j = 0; j < width; j++)
        {
            int tx = (mapX + j * stepX) % 200, ty = (199 - mapY) % 200;
            if ((*(u_short*)(PERSONA_TILE_MAP + ((*(u_int*)PERSONA_TILE_MAP) + ty * 400 + tx * 2))) & 0x800)
            {
                i = func_80094F9C(tx, ty);
                if (i != -1)
                {
                    actor       = &D_800B0FAC[i];
                    rotation.vx = 0;
                    angle       = actor->direction * 1024 + actor->turn * 64 + 2048;
                    angle      &= 0xfff;
                    rotation.vy = angle;
                    rotation.vz = 0;
                    scale.vx    = 4096;
                    scale.vy    = 4096;
                    scale.vz    = 4096;
                    /* JP1 copies eight halfwords here, even though this path never reads them. */
                    constants = D_80064FE0;

                    xOffset        = (actor->fracX * 40) * actor->dx;
                    zOffset        = (actor->fracY * 40) * actor->dy;
                    translation.vy = 0;
                    translation.vx = (startX + j * stepX) * 640 + (short)xOffset;
                    translation.vz = rowOffset * 640 + (short)zOffset;
                    RotMatrix(&rotation, &matrix);
                    TransMatrix(&matrix, &translation);
                    ScaleMatrix(&matrix, &scale);

                    object->kind          = MAPOBJ_MAP;
                    model                 = g_model_objs[actor->model + 24];
                    object->obj.attribute = 0;
                    object->obj.coord2    = &object->coord;
                    object->obj.tmd       = (u_long*)((model & 0x3FFFFFFF) | 0x80000000);
                    object->coord.coord   = matrix;
                    object->coord.flg     = 0;
                    if (actor->speed > 0)
                        activeCount++;
                    g_map_obj_count++;
                    object++;
                    if (g_map_obj_count >= 160)
                        return -1;
                }
            }
        }
    }

    /* The second sequence accompanies groups of two or more. */
    if (ACTOR_SEQ(0) != -1)
    {
        if (activeCount > 0)
        {
            if (activeCount == 1)
            {
                if (!(sound_flags & 1))
                {
                    SsSeqSetVol(ACTOR_SEQ(0), 126, 126);
                    SsSeqPlay(ACTOR_SEQ(0), 1, 1);
                    sound_flags |= 1;
                }
                if (sound_flags & 2)
                {
                    SsSeqStop(ACTOR_SEQ(1));
                    sound_flags &= ~2;
                }
            }
            else
            {
                if (!(sound_flags & 1))
                {
                    SsSeqSetVol(ACTOR_SEQ(0), 126, 126);
                    SsSeqPlay(ACTOR_SEQ(0), 1, 1);
                    sound_flags |= 1;
                }
                if (!(sound_flags & 2))
                {
                    SsSeqSetVol(ACTOR_SEQ(1), 126, 126);
                    SsSeqPlay(ACTOR_SEQ(1), 1, 1);
                    sound_flags |= 2;
                }
            }
        }
        else
        {
            if (sound_flags & 1)
                SsSeqStop(ACTOR_SEQ(0));
            if (sound_flags & 2)
                SsSeqStop(ACTOR_SEQ(1));
            sound_flags = 0;
        }
    }
    return 1;
}
