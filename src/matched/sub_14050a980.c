typedef int (*F0)(void *);
typedef void *(*F1t)(void *, int);
void F(void *p);
void sub_14050a980(char *o)
{
    int i;
    *(int *)(o + 0x4ac) = 3;
    for (i = 0; i < (*(F0 **)o)[36](o); i++) F((*(F1t **)o)[41](o, i));
}
