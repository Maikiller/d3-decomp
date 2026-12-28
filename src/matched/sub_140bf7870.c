extern "C" bool sub_140bfa4d0(void *, void *);
extern "C" void *sub_140bf7870(void *a, void *b, void *c) {
    if (sub_140bfa4d0(a, b)) {
        if (sub_140bfa4d0(b, c))
            return b;
        else if (sub_140bfa4d0(a, c))
            return c;
        else
            return a;
    } else if (sub_140bfa4d0(a, c))
        return a;
    else if (sub_140bfa4d0(b, c))
        return c;
    else
        return b;
}
