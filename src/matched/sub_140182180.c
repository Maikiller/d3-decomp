typedef struct { unsigned off, size; } S;
void sub_140182180(S *out, unsigned *cur, int align)
{
    out->off = *cur;
    if (align != 1)
        out->off = (out->off - 1 + align) & -align;
    *cur = out->off + out->size;
}
