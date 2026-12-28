typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
struct Src { virtual void v0(); virtual bool Read(void *a, void *b); };
struct State { virtual void v0(); virtual void v8(); virtual void v10(); virtual void v18(); virtual bool v20(); virtual bool v28(); Src *src; char p[8]; char pos[8]; char left[8]; };
struct Sig { char p[8]; u8 f; };
void sub_14013b480(Sig *s);
struct __declspec(code_seg(".text$zz")) H {
    Sig *p;
    __forceinline void Set(u8 f) { if (p) p->f = f; }
    __forceinline void Go(u8 f) { if (p) { if (!f) p->f = f; sub_14013b480(p); } }
    __forceinline void Go2() { if (p) sub_14013b480(p); }
};
struct Obj { virtual ~Obj(); u8 flag; State *st; H sig; };
void sub_140131ab0(Obj *o)
{
    o->sig.Set(o->flag);
    if (o->flag) {
        u8 f = o->st->src->Read(o->st->pos, o->st->left);
        o->flag = f;
        if (f) { f = o->st->v28(); o->flag = f; }
        o->sig.Go(f);
    } else {
        o->sig.Go2();
    }
    delete o;
}
