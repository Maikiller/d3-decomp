extern char *g_1416f5250;
extern int sub_1401e80c0(void *self, float t);
extern void sub_1401e8dd0(void *self);
extern void sub_1401e64e0(void *self, int *ev, void *a);
typedef struct { char pad[0x10]; void (*fn)(void *); } Cb;

void sub_1401e8a50(char *self, int *ev, void *a)
{
    if (*ev == 0) {
        float t = *(float *)(g_1416f5250 + 0x30);
        Cb *c = *(Cb **)(self + 8);
        if (c && c->fn)
            c->fn(self + 0x30);
        if (*(int *)(self + 0x480) && !sub_1401e80c0(self, t))
            sub_1401e8dd0(self);
    }
    sub_1401e64e0(self, ev, a);
}
