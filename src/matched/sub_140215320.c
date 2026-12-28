extern char g_14149a410;
extern int sub_14019cd20(void *);
extern void *sub_140197c80(void *);
extern void sub_1405051c0(void *);
extern void sub_1402174f0(void);
extern void sub_14021ba60(void);

void sub_140215320(void *p)
{
    if (sub_14019cd20(p) && sub_14019cd20(&g_14149a410)) {
        sub_1405051c0(sub_140197c80(&g_14149a410));
        sub_1402174f0();
        sub_14021ba60();
    }
}
