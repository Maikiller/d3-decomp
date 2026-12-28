extern float f_140fcd918;
float __cdecl fabsf(float);
typedef void *P;
P sub_140778f40(void);
int sub_14083a550(float a, float b, float c, float *t)
{
    float d = b - a;
    float x = d < 0 ? -d : d;
    if (x >= f_140fcd918) {
        float r = (c - a) / d;
        *t = r;
        return r >= 0.0f;
    }
    return 0;
}
