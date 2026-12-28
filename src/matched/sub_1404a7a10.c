extern float g_4a0, g_4a1, g_4a2, g_4a3, g_4a4, g_4a5, g_4a6;
struct S { __int64 a; int b; float f[7]; float w; };
void sub_1404a7a10(struct S *s)
{
    s->a = -1;
    s->b = -1;
    s->f[0] = g_4a0; s->f[1] = g_4a1; s->f[2] = g_4a2; s->f[3] = g_4a3;
    s->f[4] = g_4a4; s->f[5] = g_4a5; s->f[6] = g_4a6;
    s->w = 1.0f;
}
