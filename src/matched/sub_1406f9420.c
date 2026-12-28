extern char *sub_14017dce0(void *);
typedef int (*F)(const char *);
typedef struct { char p[0x68]; F f; } T;
typedef struct { char p[0x20]; T *t; } S;
int sub_1406f9420(void *a, S *s, void *c, int *d)
{
    F f = s->t->f;
    *d = f(sub_14017dce0(c));
    return 1;
}
