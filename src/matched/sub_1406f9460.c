char *sub_14017dce0(void *);
extern "C" __declspec(dllimport) int atoi(const char *);
extern "C" __declspec(dllimport) long strtol(const char *, char **, int);
struct T { char p[0x30]; unsigned f; };
struct B { char p[0x20]; T *t; };
int sub_1406f9460(void *a, B *b, void *c, unsigned short *d)
{
    if (b->t->f & 0x80000) { *d = (unsigned short)strtol(sub_14017dce0(c), 0, 2); return 1; }
    *d = (unsigned short)atoi(sub_14017dce0(c));
    return 1;
}
