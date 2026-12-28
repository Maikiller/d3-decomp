extern void sub_14076f520(__int64 *);
extern void * sub_140197c40(void *);
extern void sub_14022a7e0(void *, __int64 *);

int sub_1402904e0(char *self)
{
    __int64 id = -1;
    sub_14076f520(&id);
    sub_14022a7e0(sub_140197c40(self), &id);
    return (int)id != -1;
}
