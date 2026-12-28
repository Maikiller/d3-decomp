char *sub_14017dce0(void *);
__declspec(dllimport) int compare(char *, char *);
int sub_14018c080(char *a, char *b)
{
    char *rhs = sub_14017dce0(b + 8);
    return compare(sub_14017dce0(a + 8), rhs) == 0;
}
