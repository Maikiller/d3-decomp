extern bool sub_140d1f820(void *, int);
extern void *sub_140d1f810(void);
typedef int (*Run)(void *);
int sub_140cc3f20(void *p, int n)
{
    if (n == 1 && sub_140d1f820(p, n)) {
        void *obj = sub_140d1f810();
        return (*(Run **)obj)[10](obj);
}
    return 0;
}
