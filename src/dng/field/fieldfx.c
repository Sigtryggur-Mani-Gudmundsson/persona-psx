/* Persona 1 (JP) - getting the field ready for a battle transition.
 * DNG only.
 *   0x800712B8 FieldFxBegin
 *   0x80071368 FieldFxRun
 *   0x800713B0 FieldFxStep
 *   0x8007192C FieldFxSetup
 */
#include <decomp/types.h>
#include <decomp/include_asm.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include <rand.h>
#include <persona/dng/field.h>

/* Redraws until the first display buffer is the one being drawn, hands the
   scene's objects to the transition, and lets three frames pass on the
   clocks while it sets up. The display then covers 256 lines. */
void FieldFxBegin(void)
{
    FieldFrame();
    do {
        FieldFrame();
    } while (g_draw_buf != 0);
    g_fx_tiles = (POLY_FT4 *)g_scene->objs;
    g_fx_pos = (SVECTOR *)g_scene->coords;
    g_fx_rots = g_scene->rots;
    FieldFxSetup();
    VSync(3);
    FieldClockTick(3);
    GsDefDispBuff(320, 256, 0, 240);
    g_fx_shift.vx = g_fx_shift.vy = g_fx_shift.vz = 0;
}

/* Sixty-four frames of transition `kind`. */
void FieldFxRun(int kind)
{
    int i;

    for (i = 0; i < 64; i++) {
        FieldFxStep(kind);
    }
}

/* `a` moved `d` further from 0, `d` held in n. */
#define AWAY(a, d) (n = (d), (a) < 0 ? (a) - n : (a) + n)

extern const SVECTOR D_80064418, D_80064420;

static __inline__ void FieldFxFall(SVECTOR *position, int speed)
{
    short height = position->vy;
    short delta = (speed * speed) >> 16;

    height += speed < 0 ? -delta : delta;
    position->vy = height;
}

/* One frame of the shattering: every tile darkens; once its delay has run
   out it tumbles and drifts off at random, falling faster and faster
   (kind 0) or drifting up and down as well; before that it only backs
   away. Kind 1 also spins the whole screen. The bottom row's tiles are
   half height. */
void FieldFxStep(int kind)
{
    MATRIX    m;
    MATRIX    tm;
    SVECTOR   bottom_left = D_80064418;
    SVECTOR   bottom_right = D_80064420;
    long      flag;
    long      p;
    long      otz;
    POLY_FT4 *tile;
    int       i;
    int       n;
    int       shift;

    tile = g_fx_tiles;
    g_draw_buf = GsGetActiveBuff();
    GsSetWorkBase(g_scene->packets[g_draw_buf]);
    GsClearOt(0, 0, &g_scene->world_ot[g_draw_buf]);
    if (kind == 1) {
        g_fx_shift.vz += 55;
    }
    for (i = 0; i < FX_TILES; i++) {
        tile->r0 -= 2;
        tile->g0 -= 2;
        tile->b0 -= 2;
        tile++;
        if (g_wave_delay[i] == 0) {
            g_fx_rots[i].vx += 32 + (rand() & 0x3F);
            g_fx_rots[i].vy += 32 + (rand() & 0x3F);
            g_fx_rots[i].vz += 32 + (rand() & 0x3F);
            g_fx_pos[i].vx = AWAY(g_fx_pos[i].vx, rand() % 6 + 1);
            g_fx_pos[i].vz -= rand() % 4 + 1;
            if (kind == 0) {
                g_wave_speed[i] += 0x40;
                FieldFxFall(&g_fx_pos[i], g_wave_speed[i]);
            } else {
                g_fx_pos[i].vy = AWAY(g_fx_pos[i].vy, rand() % 6 + 1);
            }
        } else {
            g_wave_delay[i]--;
            g_fx_pos[i].vz += 6;
        }
        RotMatrix(&g_fx_shift, &m);
        TransMatrix(&m, &g_fx_depth);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        RotTrans(&g_fx_pos[i], (VECTOR *)tm.t, &flag);
        RotMatrix(&g_fx_rots[i], &tm);
        MulMatrix(&tm, &m);
        SetRotMatrix(&tm);
        SetTransMatrix(&tm);
        if (i == 70) {
            bottom_left.vy = bottom_right.vy = 0;
        }
        if (RotNclip4(&g_fx_top_left, &g_fx_top_right, &bottom_left, &bottom_right,
                      (long *)&g_fx_tiles[i].x0, (long *)&g_fx_tiles[i].x1,
                      (long *)&g_fx_tiles[i].x2, (long *)&g_fx_tiles[i].x3,
                      &p, &otz, &flag) >= 0) {
            shift = 27 - Lzc(otz);
            if (shift < 0) {
                shift = 0;
            }
            GsSortPoly(&g_fx_tiles[i], &g_scene->world_ot[g_draw_buf], (u_short)(otz >> shift));
        }
    }
    VSync(2);
    FieldClockTick(2);
    GsSwapDispBuff();
    GsSortClear(0, 0, 0, &g_scene->world_ot[g_draw_buf]);
    GsDrawOt(&g_scene->world_ot[g_draw_buf]);
}

/* Cuts the screen into tiles 32 pixels square (the bottom row 16 high),
   each textured from its own part of the display, and gives each a random
   delay and fall speed. */
void FieldFxSetup(void)
{
    POLY_FT4 *tile;
    SVECTOR  *pos;
    SVECTOR  *rot;
    int      *delay = g_wave_delay;
    int      *speed = g_wave_speed;
    int       row, row_v;
    /* The row's Y is saved as a word in a doubleword slot. Each tile
       takes the low halfword from that little-endian snapshot. */
    union {
        long long alignment;
        int       word;
        u_short   half[4];
    } row_y;
    int y, v;
    int col, u;
    int right, edge;
    int ub, vb;
    int next;

    tile = g_fx_tiles;
    y = -0x68;
    pos = g_fx_pos;
    rot = g_fx_rots;
    v = 0;
    row = 0;
    do {
        /* Keep the bottom edge on this texture page when the byte wraps.
           The last row only covers the remaining 16 scanlines. */
        do {
            if (row == FX_ROWS - 1) {
                next = v + 16;
            } else {
                next = (u_char)(v + 32);
                vb = (u_char)next;
                if (next) {
                    break;
                }
                next = v + 31;
            }
            vb = (u_char)next;
        } while (0);

        row_v = v;
        row_y.word = y;
        for (col = 0, u = 0, edge = 31, right = 32; col < FX_COLS;) {
            int pageMask = ~0xFF;

            SetPolyFT4(tile);
            tile->tpage = GetTPage(2, 0, u & pageMask, row_v & pageMask);
            ub = right & 255;
            right += 32;
            if (!ub) {
                ub = edge & 255;
            }
            tile->u1 = ub;
            tile->u3 = ub;
            tile->u0 = u;
            tile->v0 = v;
            tile->v1 = v;
            tile->u2 = u;
            tile->v2 = vb;
            tile->v3 = vb;
            ub = 0x80;
            tile->r0 = ub;
            tile->g0 = ub;
            tile->b0 = ub;
            *delay = rand() & 0x1F;
            pos->vx = u - 0x90;
            pos->vy = row_y.half[0];
            pos->vz = 0;
            rot->vz = 0;
            rot->vy = 0;
            rot->vx = 0;
            *speed = -((rand() % 3 + 2) << 8);
            speed++;
            delay++;
            rot++;
            pos++;
            tile++;
            u += 32;
            edge += 32;
            col++;
        }
        v += 32;
        y += 32;
        row++;
    } while (row < FX_ROWS);
}
