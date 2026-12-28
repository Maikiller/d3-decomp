struct A { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(void *, void *, char **); };
extern char s_140fc6ead[];
int sub_14017dcd0(char **, const char *);
int sub_140181a60(A *a, void *b, void *c, void *d, char **e)
{
    a->v4(b, d, e);
    return sub_14017dcd0(e, s_140fc6ead) == 0;
}
