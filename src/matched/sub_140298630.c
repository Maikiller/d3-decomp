struct Vec { float values[4]; };
extern void sub_1401e2d90(struct Vec *, float);
extern float g_140fcd9d0;

struct Vec * sub_140298630(struct Vec *out, struct Vec *src)
{
    sub_1401e2d90(src, g_140fcd9d0);
    *out = *src;
    return out;
}
