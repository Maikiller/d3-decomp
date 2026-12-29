void sub_1405055b0(char *);
void sub_140505fd0(char *, int);

void sub_140505580(char *p)
{
    sub_1405055b0(p + 0xa70);
    sub_140505fd0(p, 0);
    *(int *)(p + 0xa60) = -1;
}
