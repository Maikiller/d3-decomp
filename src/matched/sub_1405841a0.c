typedef struct { char p[0x20]; float out, scale; } S;
void sub_1405841a0(S *s, float x)
{
    float v = 0.0f;
    if (x >= 0.0f) v = x < 1.0f ? x : 1.0f;
    s->out = v * s->scale;
}
