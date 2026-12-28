typedef void *(*Fn)(void *, void *, void *, void *);
void *sub_140181b40(void *a, void *b, void *c, Fn f, void *e)
{
    return f(a, c, b, e);
}
