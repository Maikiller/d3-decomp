struct Cmp { void *s; bool sub_140bd6370(void *, void *); };
void *sub_140bd5b90(void *a, void *b, void *c, Cmp pred) {
    if (pred.sub_140bd6370(a, b)) {
        if (pred.sub_140bd6370(b, c))
            return b;
        else if (pred.sub_140bd6370(a, c))
            return c;
        else
            return a;
    } else if (pred.sub_140bd6370(a, c))
        return a;
    else if (pred.sub_140bd6370(b, c))
        return c;
    else
        return b;
}
