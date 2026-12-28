void sub_1409a6ab0(void *);
void sub_140175470(void *, unsigned long long);
typedef struct { char p[0x10]; char *q; } S;
void sub_140663060(S *s)
{
    char *volatile_q = s->q;
    char *volatile v = volatile_q;
    if (volatile_q) {
        sub_1409a6ab0(volatile_q + 8);
        sub_140175470(volatile_q, 0x38);
    }
}
