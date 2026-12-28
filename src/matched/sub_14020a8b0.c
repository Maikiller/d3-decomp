extern void sub_14017b820(void *, void *, void *);

void sub_14020a8b0(void (**fn)(void *, void *), void **pair, void *arg)
{
    void (*callback)(void *, void *) = *fn;
    char tmp[48];
    sub_14017b820(tmp, pair[0], pair[1]);
    callback(tmp, arg);
}
