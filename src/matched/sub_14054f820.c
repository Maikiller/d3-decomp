struct V { char d[0x210]; };
extern "C" void sub_1401ba430(V *, void *, const char *);
extern "C" int sub_14019cd20(V *);
extern "C" void *sub_140197c40(V *);
extern "C" const char g_141060d38[];
extern "C" void sub_14054f820(char *self, int v)
{
    V b;
    sub_1401ba430(&b, self + 0x8, g_141060d38);
    if (sub_14019cd20(&b)) {
        void *o = sub_140197c40(&b);
        (*(void (**)(void *, int))(*(char **)o + 0x128))(o, v);
    }
}
