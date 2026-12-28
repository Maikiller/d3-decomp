struct E { int type; };
int sub_140517a30(void *a, E *b, void *c);
int sub_140517a60(void *a, void *p, int n);
void sub_1401ebca0(void *, E *, void *);
void sub_1405179c0(char *a, E *b, void *c)
{
    if (b->type == 0 && *(int *)(a + 0xae4) && *(int *)(a + 0xae0) != -1 && !sub_140517a30(a, b, c))
        sub_140517a60(a, a + 0xa60, *(int *)(a + 0xae8));
    sub_1401ebca0(a, b, c);
}
