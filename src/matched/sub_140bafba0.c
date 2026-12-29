struct Cmp { void *s; bool sub_140bb1350(void *, void *); };
void *sub_140bafba0(void *a, void *b, void *c, Cmp pred) {
    if (pred.sub_140bb1350(a, b)) {
        if (pred.sub_140bb1350(b, c))
            return b;
        else if (pred.sub_140bb1350(a, c))
            return c;
        else
            return a;
    } else if (pred.sub_140bb1350(a, c))
        return a;
    else if (pred.sub_140bb1350(b, c))
        return c;
    else
        return b;
}
