typedef struct { char p[0xdc]; float k; } B;
typedef struct { char p[0x18]; float v; } C;
void sub_1403aa3f0(const float *a, const B *b, C *c)
{
    float t = *a;
    if (t > 1e-06f) c->v -= b->k * 1.2f * t;
}
