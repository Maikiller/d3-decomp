struct sub_14017b820 {
    char data[48];
    sub_14017b820(void *, void *);
    ~sub_14017b820();
};
struct Source { void *fields[10]; };
extern void sub_1402aa490(sub_14017b820 *, void *);

void sub_1402a1e50(Source *src, void *arg)
{
    sub_14017b820 tmp(src->fields[0], src->fields[1]);
    sub_1402aa490(&tmp, arg);
}
