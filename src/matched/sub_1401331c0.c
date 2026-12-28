typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
struct State { char p0[0x10]; i64 len; u32 flags; char p1[0x1d]; char p39[1]; };
struct Src { virtual void v0(); virtual bool Read(void *a, void *b); };
struct Obj {
    virtual void v0();
    virtual void v8();
    virtual void v10();
    virtual void v18();
    virtual bool v20();
    virtual void v28();
    Src *src;
    struct State *st;
    i64 pos;
    i64 left;
};
void sub_1401331c0(Obj *o)
{
    if (((char *)o->st)[0x39]) { o->v8(); return; }
    if (!o->pos && o->left == o->st->len) { o->v10(); return; }
    if (o->st->flags & 0xff00) {
        if (o->src->Read(&o->pos, &o->left)) goto done;
        if (o->v20()) goto done;
        return;
    } else {
        i64 n = o->st->len;
        if (o->pos >= n) { o->v18(); return; }
        n -= o->pos;
        if (n < o->left) o->left = n;
    }
done:
    o->v28();
}
