char *sub_14017dce0(void *);
extern char format[];
int sub_14013df90(const char *, const char *, ...);
int sub_14018bf80(int *out, char *src)
{
    sub_14013df90(format, sub_14017dce0(src + 8), out, out + 1, out + 2, out + 3);
    return 1;
}
