extern void sub_1401f9e10(void *a, float *v);
extern int sub_14019cd20(void *p);
extern char *sub_1401983c0(void *p);
#define I(o) (*(int *)(a + (o)))

void sub_14022a080(char *a, float *v)
{
    sub_1401f9e10(a, v);
    if (sub_14019cd20(a + 0xd50) && I(0xd2c)) {
        float w = *(float *)(sub_1401983c0(a + 0xd50) + 0x504);
        int t = I(0xcd8);
        if (t == 1) {
            v[2] -= (float)I(0xcdc) + w;
        } else if (t == 0) {
            v[0] = (float)I(0xcdc) + w + v[0];
        }
    }
}
