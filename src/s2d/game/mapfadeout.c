#include <persona/s2d/s2d.h>
#include <libetc.h>

extern int D_800A4D1C, D_800A4D20;
extern void S2dDraw(void), S2dMsgClose(void), S2dLeaveToAdv(void);
extern void S2dBeginFrame(int), func_80089F5C(int);

/* Preserve the capture workspace's byte addressing during strip setup. */
#define STRIP(i) ((POLY_FT4 *)((i) * sizeof(POLY_FT4) + (u_char *)&work + sizeof(RECT)))

/* Copy the field to VRAM, then darken four textured strips together. */
void func_80092A08(int leave)
{
    struct {
        RECT rect;
        POLY_FT4 strips[4];
        /* The original frame reserves 32 more bytes after the strips.
         * No accesses identify the contents of this tail. */
        u_char reserved[32];
    } work;
    POLY_FT4 *strips;
    POLY_FT4 *poly;
    int i;
    u_char *cursor;

    D_800A4D1C = 0;
    D_800A4D20 = 0;
    S2dDraw();
    DrawSync(0);
    S2dMsgClose();
    if (leave)
        S2dLeaveToAdv();
    work.rect = g_s2d_drawenv.clip;
    work.rect.x = 512 - work.rect.x;
    MoveImage(&work.rect, 0, 256);

    strips = work.strips;
    for (i = 0; i < 4; i++) {
        poly = &strips[i];
        SetPolyFT4(poly);
        SetSemiTrans(poly, 0);
        SetShadeTex(poly, 0);
        STRIP(i)->r0 = 128;
        STRIP(i)->g0 = 128;
        STRIP(i)->b0 = 128;
        STRIP(i)->x0 = (i - 2) * 128;
        STRIP(i)->y0 = -120;
        STRIP(i)->x1 = (i - 1) * 128;
        STRIP(i)->y1 = -120;
        STRIP(i)->x2 = (i - 2) * 128;
        STRIP(i)->y2 = 120;
        STRIP(i)->x3 = (i - 1) * 128;
        STRIP(i)->y3 = 120;
        STRIP(i)->u0 = 0;
        STRIP(i)->v0 = 0;
        STRIP(i)->u1 = 128;
        STRIP(i)->v1 = 0;
        STRIP(i)->u2 = 0;
        STRIP(i)->v2 = 240;
        STRIP(i)->u3 = 128;
        STRIP(i)->v3 = 240;
        poly->tpage = GetTPage(2, 0, i * 128, 256);
    }
    while (work.strips[0].r0 >= 5) {
        S2dBeginFrame(1);
        for (i = 0; i < 4; i++) {
            cursor = (u_char *)work.strips;
            cursor += i * sizeof(POLY_FT4);
            poly = (POLY_FT4 *)cursor;
            poly->r0 -= 3;
            poly->g0 -= 3;
            poly->b0 -= 3;
            GsSortPoly(poly, &g_ot_back[g_draw_side], 1);
        }
        g_fade.rgb[0] = 0;
        g_fade.rgb[1] = 0;
        g_fade.rgb[2] = 0;
        func_80089F5C(0);
    }
    SetDispMask(0);
}
#undef STRIP
