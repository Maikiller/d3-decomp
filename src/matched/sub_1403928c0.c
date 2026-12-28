typedef int (*VF)(void *);
extern void G(void *);
extern float g1, g2;
void sub_1403928c0(char *self, float x)
{
    int i = (*(VF **)self)[102](self);
    char *p = self + (__int64)i * 0x30a0;
    float y;
    G(p + 0x2e0);
    y = x > 0.0f ? g1 : 0.0f;
    x *= g2;
    *(float *)(p + 0x77c) = y;
    *(int *)(p + 0x774) = (int)x;
}
