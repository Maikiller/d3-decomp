typedef struct C { __int64 q0; void (*fn)(void *); long cnt; } C;
typedef struct { C *p0; __int64 q8; char *p10; __int64 n18; __int64 n20; } S;
struct Tag {};
extern int dword_14166ef70;
extern void sub_14029fdd0(char *a, char *b, Tag t);
extern void sub_140175be0(void *p);
extern int sub_140120230(void *p);
extern void sub_140175470(void *p);

void sub_1402e4580(S *a)
{
    Tag t;
    dword_14166ef70++;
    sub_14029fdd0(a->p10, a->p10 + a->n18 * 0x178, t);
    if (a->n20 >= 0) {
        sub_140175be0(a->p10);
        a->p10 = 0;
    }
    if (a->p0) {
        if (!sub_140120230((char *)a->p0 + 0x10)) {
            C *c = a->p0;
            c->fn((char *)c + 0x18);
            sub_140175470(c);
        }
        a->p0 = 0;
    }
}
