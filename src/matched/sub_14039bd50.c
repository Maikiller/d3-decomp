typedef struct { char p[0x18]; int v; } S;
extern float g_min, g_max;
void sub_14039bd50(S *s, float x)
{
    x *= 100.0f;
    s->v = (int)(!(x >= g_min) ? g_min : (x < g_max ? x : g_max));
}
