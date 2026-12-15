#include <persona/s2d/s2d.h>
#include <libetc.h>

typedef struct
{
    short    angles[120];
    POLY_FT4 poly;
    SVECTOR  vertices[4];
} MapLeaveScratch;
extern int       D_800A4D1C, D_800A4D20, g_draw_side;
extern DRAWENV   g_s2d_drawenv;
extern POLY_FT4* D_800A50A4;
extern void      S2dDraw(void), S2dMsgClose(void), S2dBeginFrame(int), func_80089F5C(int);
typedef struct
{
    unsigned char bytes[sizeof(POLY_FT4)];
} MapLeavePacket;

#define STRIPS ((MapLeaveScratch*)scratchBase)

/* Collapse the captured map horizontally in two-pixel strips. */
void func_8009182C(void)
{
    MATRIX         matrix;
    SVECTOR        rotation;
    VECTOR         translation, scale;
    RECT           clip;
    long           oldX, oldY, temp;
    int            frontier;
    POLY_FT4**     pool;
    int            i, angle, rowY, rowBottom, texX, columnX;
    int            top, bottom;
    unsigned char* scratchBase = (unsigned char*)0x1F800000;
    short*         p;
    D_800A4D1C = 0;
    D_800A4D20 = 0;
    S2dDraw();
    DrawSync(0);
    S2dMsgClose();
    PreloadS2d();
    clip   = g_s2d_drawenv.clip;
    clip.x = 512 - clip.x;
    MoveImage(&clip, 128, 256);
    SetPolyFT4(&STRIPS->poly);
    SetSemiTrans(&STRIPS->poly, 0);
    SetShadeTex(&STRIPS->poly, 0);
    {
        long fullAngle = 4096;
        for (i = 119; i >= 0; i--)
            STRIPS->angles[i] = fullAngle;
    }
    ReadGeomOffset(&oldX, &oldY);

    /* Advance outwards from the middle in mirrored pairs of rows. */
    frontier    = 60;
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    while (STRIPS->angles[0] != 0)
    {
        S2dBeginFrame(1);
        D_800A50A4 = (POLY_FT4*)(g_draw_side * 0x5000 + 0x800E0000);
        for (i = 60; i < 120; i++)
        {
            if (frontier >= i)
            {
                angle = STRIPS->angles[i] - 512;
                if (angle < 0)
                    angle = 0;
                STRIPS->angles[i]       = angle;
                STRIPS->angles[119 - i] = angle;
                if (STRIPS->angles[i] == 3072)
                    frontier++;
            }
        }

        /* Each strip covers four texture pages. */
        rowBottom = 2;
        rowY      = 0;
        p         = STRIPS->angles;
        do
        {
            if (*p != 0)
            {
                SetGeomOffset(256, 0);
                top            = rowY;
                bottom         = rowBottom;
                texX           = 128;
                columnX        = 0;
                translation.vx = 0;
                translation.vy = 0;
                translation.vz = 640;
                scale.vx       = rsin(*p >> 2);
                scale.vy       = 4096;
                scale.vz       = 4096;
                RotMatrix(&rotation, &matrix);
                TransMatrix(&matrix, &translation);
                ScaleMatrix(&matrix, &scale);
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                do
                {
                    pool = &D_800A50A4;
                    temp = 0;
                    do
                    {
                        STRIPS->vertices[temp].vx = columnX + (short)((temp & 1) * 128 - 512);
                        STRIPS->vertices[temp].vy = top + (short)((temp / 2) * 2 - 120);
                        STRIPS->vertices[temp].vz = 0;
                        temp++;
                    } while (temp < 4);
                    RotTransPers4(&STRIPS->vertices[0], &STRIPS->vertices[1], &STRIPS->vertices[2], &STRIPS->vertices[3],
                                  (long*)&STRIPS->poly.x0, (long*)&STRIPS->poly.x1, (long*)&STRIPS->poly.x2, (long*)&STRIPS->poly.x3, &temp, &temp);

                    /* Two pixels per row make the top V coordinate the byte offset of its angle. */
                    temp = (128 * *(short*)(top + (unsigned int)scratchBase)) >> 12;

                    STRIPS->poly.r0 = temp;
                    STRIPS->poly.g0 = temp;
                    STRIPS->poly.b0 = temp;
                    STRIPS->poly.u0 = 0;
                    STRIPS->poly.v0 = top;

                    STRIPS->poly.u1         = 128;
                    STRIPS->poly.v1         = top;
                    STRIPS->poly.u2         = 0;
                    STRIPS->poly.v2         = bottom;
                    STRIPS->poly.u3         = 128;
                    STRIPS->poly.v3         = bottom;
                    STRIPS->poly.tpage      = GetTPage(2, 0, texX, 256);
                    *(MapLeavePacket*)*pool = *(MapLeavePacket*)&STRIPS->poly;
                    AddPrim(g_ot_back[g_draw_side].tag, D_800A50A4);
                    texX    += 128;
                    columnX += 128;
                    (*pool)++;
                } while (columnX < 512);
            }
            rowBottom += 2;
            p++;
            rowY += 2;
        } while ((int)p < (int)(STRIPS->angles + 120));
        SetGeomOffset(oldX, oldY);
        g_fade.rgb[0] = 0;
        g_fade.rgb[1] = 0;
        g_fade.rgb[2] = 0;
        func_80089F5C(2);
    }
    SetDispMask(0);
}
