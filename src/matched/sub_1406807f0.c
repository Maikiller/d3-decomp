extern void sub_140526d60(void*);
extern void sub_1404a0130(void*,int);
extern int g_1416f1094;

void sub_1406807f0(void *p)
{
    sub_140526d60(p);
    if (g_1416f1094) { sub_1404a0130(*(void * *)((char *)p + 0x8),g_1416f1094);
    g_1416f1094 = 0;
    };
}
