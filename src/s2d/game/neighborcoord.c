/* Compute a neighbor on the wrapping 200 by 200 field. */
#include <decomp/types.h>

s16 *func_80094E68(void *position, s16 distance, s16 *out)
{
    u8 directions[4] = { 0xFF, 1, 1, 0xFF };
    u8 *record = position;
    u16 *axis;
    int direction;
    u16 value;
    s16 bound;
    u8 step;

    out[0] = record[4];
    out[1] = record[5];
    direction = record[13];
    axis = (u16 *)&out[1 - (direction & 1)];
    /* Keep the unsigned byte read separate from its signed promotion. */
    step = ((const volatile u8 *)directions)[(s8)direction];
    value = *axis + (s8)step * distance;
    *axis = value;
    if ((s16)value < 0)
        *axis = value + 200;
    bound = (s16)*axis;
    if (bound >= 200)
        *axis = bound - 200;
    return out;
}
