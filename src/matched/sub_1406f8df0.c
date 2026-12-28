struct E;
struct S;
struct W;
struct L;
struct O {
    virtual void v0();
    virtual void v1();
    virtual int size();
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
    virtual int m(char*, S*, W*);
};
struct S { char p[0x38]; O* obj; int x; int count; };
struct W { char p[0x10]; unsigned __int64 end; unsigned __int64 pos; };
extern "C" void sub_14018a2a0(W*, int);
extern "C" void sub_14018a060(W*, unsigned __int64);
extern "C" int sub_1406f8df0(void* u, char* p, S* s, W* c)
{
    unsigned __int64 old = c->pos;
    if (old == c->end)
        return 0;
    O* o = s->obj;
    __int64 sz = o->size();
    sub_14018a2a0(c, *(int*)(p + sz));
    if (*(int*)(p + sz)) {
        if (!o->m(p, s, c)) {
            sub_14018a060(c, old);
            return 0;
        }
    }
    return 1;
}
