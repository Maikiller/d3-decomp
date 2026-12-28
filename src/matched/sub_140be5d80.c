struct State { void *ptr; int index; };
int sub_140be5db0(void *, void *, struct State *);
int sub_140be5d80(void *p, void *q) {
    struct State state = {0, -1};
    return sub_140be5db0(p, q, &state);
}
