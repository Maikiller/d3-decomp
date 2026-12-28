struct Pair { __int64 x, y; };
extern Pair empty, *sub_14014ed50(void *);
bool f(void *a, Pair *b) {
    *b = *sub_14014ed50(a);
    return b->x != empty.x || b->y != empty.y;
}
