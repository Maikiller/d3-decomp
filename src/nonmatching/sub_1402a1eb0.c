struct sub_14017b820 {
    char data[48];
    sub_14017b820(void *, void *);
    ~sub_14017b820();
};
struct Source { void *fields[10]; };
extern void sub_1402aa0a0(Source *, sub_14017b820 *, void *, void *);

void sub_1402a1eb0(Source *src, void *arg)
{
    sub_14017b820 tmp(src->fields[5], src->fields[6]);
    sub_1402aa0a0(src, &tmp, src + 1, arg);
}
