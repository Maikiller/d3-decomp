struct V { virtual void v0(); virtual void v1(); virtual int size(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void call(char *, char *, void *, void *); };
struct T { char p[0x38]; V *o; };
void sub_1406f6530(void *a, char *b, char *c, void *d, T *t)
{
    V *o = t->o;
    int *dst = (int *)(b + o->size());
    int *src = (int *)(c + o->size());
    *dst = *src;
    o->call(b, c, d, t);
}
