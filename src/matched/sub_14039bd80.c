typedef struct { char p[0x1c]; int a, b, c, d; } S;
extern float g_min, g_max;
#define conv(x, mn, mx) ((int)(!((x) >= (mn)) ? (mn) : ((x) < (mx) ? (x) : (mx))))
void sub_14039bd80(S *s, float *v)
{
    float mn = g_min, mx = g_max;
    s->a = conv(v[0] * 1000.0f, mn, mx);
    s->c = conv(v[2] * 1000.0f, mn, mx);
    s->b = conv(v[1] * 1000.0f, mn, mx);
    s->d = conv(v[3] * 1000.0f, mn, mx);
}
