typedef unsigned __int64 u64;
typedef struct { char p[0xa350]; u64 head, pad0, count; unsigned d[6]; } R;
extern char *g;
#define W(k) ((k) >= 6 ? (k) - 6 : (k))
#define AT(i) (r->d[W(r->head + (i))])
void sub_1401c1570(unsigned *mn, unsigned *mx)
{
    R *r = *(R **)(g + 0xb28);
    u64 n = r->count, i;
    if (!n) { *mn = 0; *mx = 0; return; }
    i = 1;
    { unsigned f = AT(0); *mn = f; *mx = f; }
    for (; i < n; ++i) {
        unsigned v = AT(i);
        *mn = v < *mn ? v : *mn;
        v = AT(i);
        *mx = *mx >= v ? *mx : v;
    }
}
