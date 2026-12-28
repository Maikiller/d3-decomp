extern "C" bool sub_140175c50(void *, void *);
extern "C" void *sub_140a7edb0(void *a, void *b, void *c) {
    if (sub_140175c50(a, b)) {
        if (sub_140175c50(b, c))
            return b;
        else if (sub_140175c50(a, c))
            return c;
        else
            return a;
    } else if (sub_140175c50(a, c))
        return a;
    else if (sub_140175c50(b, c))
        return c;
    else
        return b;
}
