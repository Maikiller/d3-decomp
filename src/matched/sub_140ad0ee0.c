#define P(p,n) (*(char * *)((char *)(p) + (n)))
#define Q(p,n) (*(__int64 *)((char *)(p) + (n)))
extern char * g_14180aec8;
extern void sub_140175be0(char *), sub_140175470(char *,int);
void sub_140ad0ee0(void) {
    char * p = g_14180aec8;
    if (p) {
        if (Q(p,0x10) >= 0) sub_140175be0(P(p,0));
        sub_140175470(p,0x28);
    }
}
