extern void *sub_140175460(int);
extern void *sub_1401d3870(void *, void *);

void sub_1401d8270(char *p, void *source, int id)
{
    void *obj = sub_140175460(48);
    *(void **)(p + 32) = obj ? sub_1401d3870(obj, source) : 0;
    *(int *)(p + 40) = id;
}
