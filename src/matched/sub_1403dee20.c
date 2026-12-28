extern void *g_1413efec0;
extern char *g_1416f5250;
typedef struct P { int a, b; } P;
extern P *g_14167d978;
extern char g_1413efe20[];
extern int g_141059f78;
int sub_14019cd20(void*);
int sub_140701fe0(int);
void sub_1403c8a20(int, void*);
void *sub_140197c20(void*);
void sub_1404bb820(void*, int);
static __inline void Set(int d, int a)
{
    P *p = g_14167d978;
    p->a = d;
    p->b = a;
}
void sub_1403dee20(int a)
{
    if (sub_14019cd20(g_1413efec0)) {
        int d = *(int*)(g_1416f5250 + 0x54);
        Set(d, a);
        sub_1403c8a20(sub_140701fe0(0xec), g_1413efe20);
        sub_1404bb820(sub_140197c20(g_1413efec0), g_141059f78);
    }
}
