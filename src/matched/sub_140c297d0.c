struct state;
struct strm { char pad0[0x28]; struct state *st; char *a; char *f; };
struct state { struct strm *strm; int mode; char pad[0x28]; unsigned wsize, whave, wnext; };
static int sub_140c29930(struct strm *s);
extern int sub_140c298a0(struct strm *s);
int sub_140c297d0(struct strm *s)
{
    struct state *st;
    if (sub_140c29930(s)) return -2;
    st = s->st;
    st->wsize = 0;
    st->whave = 0;
    st->wnext = 0;
    return sub_140c298a0(s);
}
#pragma code_seg(".text$zz")
__declspec(noinline) static int sub_140c29930(struct strm *s)
{
    struct state *st;
    if (!s || !s->a || !s->f) return 1;
    st = s->st;
    if (!st || st->strm != s || (unsigned)(st->mode - 0x3f34) > 0x1f) return 1;
    return 0;
}
