typedef struct { int v; char p[0x14]; } E;
typedef struct { char a[0x10]; char b[8]; char c[8]; char d[8]; char e[8]; } C;
typedef struct { char p[0x10]; C ch[2]; } B;
typedef struct { char p[0x10]; unsigned char flags; char q[0x87]; E e[2]; char r[0xd0]; B* b; } O;
extern void sub_1401b8d00(void*, void*, int);
extern void sub_1401b85f0(void*, void*, int);
extern void sub_1401b8990(void*, void*, void*, void*);
void sub_1401b8eb0(O* o)
{
    int i;
    for (i = 0; i < 2; i++) {
        C* c = &o->b->ch[i];
        if (o->e[i].v) {
            sub_1401b8d00(c->a, &o->e[i], 4);
            sub_1401b85f0(c->b, &o->e[i], 5);
            if (!(o->flags & 1))
                sub_1401b8990(c->c, c->d, c->e, &o->e[i]);
        }
    }
}
