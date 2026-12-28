typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { i64 off; i64 len; int gran; int kind; } R;
typedef struct { i64 end; i64 rem; } L;
void sub_1401328f0(R *r, i64 off, i64 len, L *l)
{
    i64 n, t, a, e;
    r->kind = 0;
    r->off = off;
    r->len = len;
    e = l->end;
    if (off < e) {
        r->kind = 1;
        t = l->end - off;
        r->len = len < t ? len : t;
        return;
    }
    if (off == e && l->rem == 0) {
        r->kind = 1;
        return;
    }
    n = l->rem - off;
    e += n;
    len = e < len ? e : len;
    if (off % r->gran == 0 && len >= r->gran) {
        r->kind = 2;
        r->len = len - len % r->gran;
        return;
    }
    r->kind = 3;
    a = off + r->gran;
    t = a - a % r->gran;
    t -= off;
    r->len = t < len ? t : len;
}
