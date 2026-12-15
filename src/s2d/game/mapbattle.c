/* S2D, 0x8009224C. Spin the captured map away before battle. */
#include <persona/s2d/s2d.h>
#include <libetc.h>
#include <libsnd.h>
/* The transition breaks the 320 x 240 capture into 20 x 15 tiles. */
typedef struct
{
    SVECTOR rotation;
    short   x, y, sx, sy;
    int     phase, active, distance, speed, unused;
} BattleTile;
typedef struct
{
    BattleTile tile[300];
    SVECTOR    vertex[4];
    POLY_FT4   poly;
} BattleScratch;
typedef struct
{
    GsOT     ot[2];
    GsOT_TAG tags[2][4];
} BattleWorkspace;
extern int abs(int);
extern BattleWorkspace* D_800B85BC;
extern int              D_800A4D1C, D_800A4D20;
extern short            g_compass_x, g_compass_y;
extern void             func_8008AEA8(void), S2dDraw(void), S2dBeginFrame(int), S2dDrawCompass(void);
extern void             S2dDrawParty(GsOT*, int), S2dDrawMapObjs(void), func_800971D4(void), func_800937FC(void), func_8008AC10(void), S2dMsgClose(void);
extern void             func_8009929C(int, GsOT*, int, int, int, int, int), func_80095E34(void), S2dLeaveToBattle(void);
extern int              IntPow(int, int), rand(void);

void func_8009224C(void)
{
    MATRIX local, world, result;
    /* The two transform layouts are inferred from the matrix calls.
       Each tile supplies its own rotation, so only position and scale
       are used in the second transform. */
    S2dXform         scene, piece;
    RECT             rect;
    long             oldX, oldY, value;
    BattleScratch*   scratch = (BattleScratch*)0x800E0000;
    BattleWorkspace* work    = D_800B85BC;
    BattleTile*      tile;
    int              i, maximum, x, y, absY, textureY;
    int              row;

    /* Capture the last map frame in the lower half of VRAM. */
    D_800A4D1C = 0;
    D_800A4D20 = 0;
    GsSetAmbient(0x555, 0x555, 0x555);
    g_fade.rgb[0] = 96;
    g_fade.rgb[1] = 96;
    g_fade.rgb[2] = 96;
    for (i = 0; i < 4; i++)
    {
        func_8008AEA8();
        S2dDraw();
    }
    S2dBeginFrame(0);
    func_8009929C(g_s2d_frame, &g_ot_back[g_draw_side], 0, g_compass_x, g_compass_y, *(u_char*)0x801F2B30, g_s2d_facing);
    S2dDrawCompass();
    S2dDrawParty(&g_ot_map[g_draw_side], 3);
    S2dDrawMapObjs();
    func_800971D4();
    func_800937FC();
    func_8008AC10();
    S2dMsgClose();
    for (i = 0; i < 2; i++)
    {
        work->ot[i].length = 2;
        work->ot[i].org    = work->tags[i];
    }
    rect = g_s2d_drawenv.clip;
    MoveImage(&rect, 0, 256);
    DrawSync(0);
    func_80095E34();
    for (i = 0; i < 4; i++)
    {
        scratch->vertex[i].vx = (i & 1) * 16 - 8;
        scratch->vertex[i].vy = (i >> 1) * 16 - 8;
        scratch->vertex[i].vz = 0;
    }
    SetPolyFT4(&scratch->poly);
    SetSemiTrans(&scratch->poly, 0);
    SetShadeTex(&scratch->poly, 0);
    scratch->poly.r0 = 128;
    scratch->poly.g0 = 128;
    scratch->poly.b0 = 128;
    ReadGeomOffset(&oldX, &oldY);
    SetGeomOffset(-96, 0);

    /* Start at the outermost tiles and move the threshold inward. */
    maximum = 0;
    for (i = 0; i < 300; i++)
    {
        tile              = &scratch->tile[i];
        tile->rotation.vx = 0;
        tile->rotation.vy = 0;
        tile->rotation.vz = 0;
        tile->sx          = 4096;
        tile->sy          = 4096;
        row               = i / 20;
        tile->x           = (i % 20) * 16 - 152;
        tile->y           = row * 16 - 112;
        absY              = abs(tile->y);
        x                 = abs(tile->x);
        y                 = IntPow(x, 2) + IntPow(absY, 2);
        tile->distance    = y;
        if (y >= maximum)
            maximum = y;
        tile->active = 0;
        tile->phase  = 4096;
        tile->speed  = rand() % 32 + 8;
    }
    scene.rot.vx   = 0;
    scene.rot.vy   = 0;
    scene.rot.vz   = 0;
    scene.trans.vx = 0;
    scene.trans.vy = 0;
    scene.trans.vz = 0;
    scene.scale.vx = 4096;
    scene.scale.vy = 4096;
    scene.scale.vz = 4096;

    S2dLeaveToBattle();
    maximum    -= 2000;
    g_s2d_frame = 0;
    SsSeqStop(*(short*)0x801F537C);
    SsSetNck(*(short*)0x801F537C);
    SsSeqSetVol(*(short*)0x801F5382, 126, 126);
    SsSeqPlay(*(short*)0x801F5382, 1, 1);
    SsSeqSetDecrescendo(*(short*)0x801F5382, 126, 240);
    do
    {
        RotMatrix(&scene.rot, &world);
        TransMatrix(&world, &scene.trans);
        ScaleMatrix(&world, &scene.scale);
        g_draw_side = GsGetActiveBuff();
        GsSetWorkBase((PACKET*)(0x80100000 + (g_draw_side << 16)));
        GsClearOt(0, 0, &work->ot[g_draw_side]);
        for (i = 0; i < 300; i++)
        {
            tile = &scratch->tile[i];
            if (maximum < tile->distance)
                tile->active = 1;
            if (tile->active == 1)
            {
                tile->rotation.vx += tile->speed;
                tile->rotation.vy += tile->speed * 2;
                tile->rotation.vz += tile->speed * 3;
                tile->phase       -= 128;
                if (tile->phase < 0)
                    tile->phase = 0;
                tile->sx = rsin(tile->phase >> 2) * 2;
                tile->sy = tile->sx;
            }
        }
        for (i = 0; i < 300; i++)
        {
            tile           = &scratch->tile[i];
            piece.trans.vx = tile->x;
            piece.trans.vy = tile->y;
            piece.trans.vz = 640;
            piece.scale.vx = tile->sx;
            piece.scale.vy = tile->sy;
            piece.scale.vz = 0;
            RotMatrix(&tile->rotation, &local);
            TransMatrix(&local, &piece.trans);
            ScaleMatrix(&local, &piece.scale);
            CompMatrix(&world, &local, &result);
            SetRotMatrix(&result);
            SetTransMatrix(&result);

            /* U is relative to a 64-pixel page in the captured frame. */
            y                   = i / 20;
            x                   = (i % 20) * 16;
            value               = x % 64;
            textureY            = y * 16;
            scratch->poly.v0    = textureY;
            scratch->poly.v1    = textureY;
            scratch->poly.v2    = textureY + 16;
            scratch->poly.v3    = textureY + 16;
            scratch->poly.u0    = value;
            scratch->poly.u1    = value + 16;
            scratch->poly.u2    = value;
            scratch->poly.u3    = value + 16;
            value               = (rsin(tile->phase >> 2) * 127) >> 12;
            scratch->poly.r0    = value;
            scratch->poly.g0    = value;
            scratch->poly.b0    = value;
            scratch->poly.tpage = GetTPage(2, 0, x, textureY + 256);
            /* The depth cue and flags share scratch space and are discarded. */
            RotTransPers4(&scratch->vertex[0], &scratch->vertex[1], &scratch->vertex[2], &scratch->vertex[3],
                          (long*)&scratch->poly.x0, (long*)&scratch->poly.x1, (long*)&scratch->poly.x2, (long*)&scratch->poly.x3, &value, &value);
            GsSortPoly(&scratch->poly, &work->ot[g_draw_side], 0);
        }
        g_fade.rgb[0] = 0;
        g_fade.rgb[1] = 0;
        g_fade.rgb[2] = 0;
        maximum      -= g_s2d_frame * 2 + 800;
        DrawSync(0);
        VSync(0);
        ResetGraph(1);
        GsSwapDispBuff();
        GsSortClear(g_fade.rgb[0], g_fade.rgb[1], g_fade.rgb[2], &work->ot[g_draw_side]);
        GsDrawOt(&work->ot[g_draw_side]);
        for (i = 0, tile = scratch->tile; i < 300; i++, tile++)
            if (tile->phase != 0)
                break;
    } while (i != 300);
    SetGeomOffset(oldX, oldY);
}