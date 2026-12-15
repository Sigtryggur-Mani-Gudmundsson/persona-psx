#include <persona/s2d/s2d.h>
#include <libetc.h>

extern void  S2dBeginFrame(int), S2dDrawParty(GsOT*, int), S2dDrawMapObjs(void);
extern void  S2dLoadLtsAsync(void), func_800937FC(void), func_80089F5C(int), func_800971D4(void);
extern void* memmove(void*, const void*, unsigned int);

typedef struct
{
    POLY_FT4 strips[4];
} MapCapture;

typedef struct
{
    RECT       rect;
    POLY_F4    fade[2];
    MapCapture capture[2];
} MapOpenWorkspace;

/* Address each packet from the start of the capture workspace. */
#define STRIP(i)      ((POLY_FT4*)((i) * sizeof(POLY_FT4) + (u_char*)&work + sizeof(RECT) + sizeof(work.fade)))
#define FADE_AT(base) ((POLY_F4*)(g_draw_side * sizeof(POLY_F4) + (base) + sizeof(RECT)))

/* Capture the scene as four texture pages, then fade in the double-buffered map. */
void func_80091320(void)
{
    MapOpenWorkspace work;
    POLY_F4 *initial, *fades;
    u_char *packets, *frame, *rgb;
    int i, offset;
    POLY_FT4 *first, *strip;
    short alpha;

    SetDispMask(0);
    S2dBeginFrame(0);

    S2dDrawParty(&g_ot_map[g_draw_side], 3);
    S2dDrawMapObjs();
    func_800937FC();
    func_80089F5C(4);
    DrawSync(0);
    S2dLoadLtsAsync();

    work.rect   = g_s2d_drawenv.clip;
    work.rect.x = 512 - work.rect.x;
    MoveImage(&work.rect, 0, 256);
    DrawSync(0);

    SetPolyF4(&work.fade[0]);
    SetSemiTrans(&work.fade[0], 0);
    SetShadeTex(&work.fade[0], 0);
    work.fade[0].x0 = -256;
    work.fade[0].y0 = -120;
    work.fade[0].x1 = 256;
    work.fade[0].y1 = -120;
    work.fade[0].x2 = -256;
    work.fade[0].y2 = 120;
    work.fade[0].x3 = 256;
    work.fade[0].y3 = 120;
    memmove(&work.fade[1], &work.fade[0], sizeof(POLY_F4));

    i     = 0;
    first = work.capture[0].strips;
    do
    {
        strip = first + i;
        SetPolyFT4(strip);
        SetSemiTrans(strip, 0);
        SetShadeTex(strip, 0);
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

        strip->tpage = GetTPage(2, 0, i * 128, 256);
        i++;
    } while (i < 4);
    work.capture[1] = work.capture[0];

    /* Draw black once before enabling the translucent overlay. */
    alpha                       = 254;
    FADE_AT((u_char*)&work)->r0 = 0;
    initial                     = work.fade;
    frame                       = (u_char*)&work;
    FADE_AT(frame)->g0          = 0;
    FADE_AT((u_char*)&work)->b0 = 0;
    DrawPrim(&initial[g_draw_side]);
    SetSemiTrans(&work.fade[0], 1);
    SetSemiTrans(&work.fade[1], 1);
    fades = work.fade;
    SetDrawMode(&g_menu_drmode[0], 0, 1, 64, 0);
    g_menu_drmode[1] = g_menu_drmode[0];
    SetDispMask(1);

    packets = (u_char*)&work.capture;
    do
    {
        S2dBeginFrame(1);
        alpha             -= 8;
        FADE_AT(frame)->r0 = alpha;
        FADE_AT(frame)->g0 = alpha;
        i                  = 0;
        FADE_AT(frame)->b0 = alpha;
        offset             = 0;
        AddPrim(g_ot_back[g_draw_side].org, &fades[g_draw_side]);
        do
        {
            i++;
            AddPrim(g_ot_map[g_draw_side].org, packets + g_draw_side * sizeof(MapCapture) + offset);
            offset += sizeof(POLY_FT4);
        } while (i < 4);
        func_800971D4();
        rgb    = g_fade.rgb;
        rgb[0] = 0;
        rgb[1] = 0;
        rgb[2] = 0;
        func_80089F5C(2);
    } while (alpha >= 17);

    work.rect   = g_s2d_drawenv.clip;
    work.rect.x = 512 - work.rect.x;
    MoveImage(&work.rect, 0, 256);
    DrawSync(0);
    SetDrawMode(&g_menu_drmode[0], 0, 1, 0, 0);
    g_menu_drmode[1] = g_menu_drmode[0];
}

#undef FADE_AT
#undef STRIP
