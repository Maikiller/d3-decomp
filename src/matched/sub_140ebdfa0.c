struct V { float a, b; };
struct B { char p[0xc]; int c; int x10; int x14; float x18; float x1c; float x20; };
void sub_140175490(void *, int);
void sub_14057d810(void *, void *);
extern char g_1416cfed0[];
void sub_140ebdfa0(void *a, B *b)
{
    sub_140175490(b, 0x88);
    b->x10 = 0x3c;
    b->c = 0;
    b->x14 = 0x1e;
    b->x18 = 20.0f;
    b->x1c = 40.0f;
    b->x20 = 0.0f;
    sub_14057d810((char *)b + 0x58, g_1416cfed0);
    sub_14057d810((char *)b + 0x28, g_1416cfed0);
}
