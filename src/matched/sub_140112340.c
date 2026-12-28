typedef struct { char pad[0x38]; void *p; } S;
S *sub_140112320(void);
void sub_140113470(void *);
void sub_140112340(void)
{
    S *s = sub_140112320();
    if (s && s->p) sub_140113470(s->p);
}
