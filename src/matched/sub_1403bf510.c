typedef struct { float c[4]; } C4;
typedef struct { float x, y, z; } V3;
typedef struct { C4 c; V3 v; } D;
extern void sub_1403be4b0(void *self, int a, int b);
extern int sub_1404d2890(int z, int id, D *d, int z2, int n);
extern C4 g_1413e0b70;
extern float g_141470d60, g_141470d64, g_141470d68;

void sub_1403bf510(char *self)
{
    D d;
    int b = *(int *)(self + 0xb60);
    if (b != -1)
        sub_1403be4b0(self, *(int *)(self + 0xb68), b);
    if (*(int *)(self + 0xb64) != -1) {
        d.c = g_1413e0b70;
        d.v.x = g_141470d60;
        d.v.y = g_141470d64;
        d.v.z = g_141470d68;
        *(int *)(self + 0xb3c) = sub_1404d2890(0, *(int *)(self + 0xb64), &d, 0, *(int *)(self + 0xb68));
    }
}
