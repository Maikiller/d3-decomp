extern "C" void sub_1402189f0();
extern "C" void sub_140214070();
extern "C" char g_14153bc60, g_1415ca160;
extern "C" int sub_14019cd20(void *);
extern "C" void *sub_1401983c0(void *);
void sub_14031e110(int v)
{
    if (v)
        sub_1402189f0();
    else
        sub_140214070();
    if (sub_14019cd20(&g_14153bc60)) {
        void *o = sub_1401983c0(&g_14153bc60);
        (*(void (**)(void *, int))(*(char **)o + 0x48))(o, v);
    }
    if (sub_14019cd20(&g_1415ca160)) {
        void *o = sub_1401983c0(&g_1415ca160);
        (*(void (**)(void *, int))(*(char **)o + 0x48))(o, v);
    }
}
