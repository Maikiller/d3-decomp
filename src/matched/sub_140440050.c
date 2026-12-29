struct W { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void show(int); };
struct Path { char d[0x208]; };
extern "C" void sub_1401ba430(Path *, void *, const char *);
extern "C" int sub_14019cd20(Path *);
extern "C" W *sub_1401983c0(Path *);
extern "C" void sub_140440050(char *self, int state)
{
    Path p;
    sub_1401ba430(&p, self + 0x30, "SubListItemOver");
    if (sub_14019cd20(&p))
        sub_1401983c0(&p)->show(state == 0x1);
}
