extern "C" void sub_14017db80(void *);
struct Str;
extern "C" void *sub_14017dce0(Str *);
struct Str {
    char d[0x20];
    ~Str() { sub_14017db80(this); }
};
struct Src { Str sub_14054f120(); };
extern "C" char *sub_140198140();
extern "C" void *sub_140197ef0(void *);
extern "C" Src *sub_1401e64d0(void *);
struct Widget {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36(void *, int);
};
void sub_14054f7b0()
{
    char *w = sub_140198140();
    Src *s = sub_1401e64d0(sub_140197ef0(w + 0x238));
    if (s) {
        Str t = s->sub_14054f120();
        ((Widget *)w)->v36(sub_14017dce0(&t), 0);
    }
}
