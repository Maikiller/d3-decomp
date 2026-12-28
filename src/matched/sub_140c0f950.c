extern "C" bool sub_140be3830(void *, void *);
extern "C" void *sub_140c0f950(void *a, void *b, void *c) {
    if (sub_140be3830(a, b)) {
        if (sub_140be3830(b, c))
            return b;
        else if (sub_140be3830(a, c))
            return c;
        else
            return a;
    } else if (sub_140be3830(a, c))
        return a;
    else if (sub_140be3830(b, c))
        return c;
    else
        return b;
}
