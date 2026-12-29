struct Pair { int x, y; };
void sub_14076aec0(void *, struct Pair *);

int sub_14076aff0(void *p) {
    struct Pair size;
    sub_14076aec0(p, &size);
    if (size.x <= 1) return size.y > 1;
    return 1;
}
