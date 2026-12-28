extern void sub_140b2a070(void *, int);

bool sub_140b2f6f0(char *p, double value) {
    char *queue = p + 0x20;
    if (*(char **)(queue + 0x20) - *(char **)(queue + 0x18) < 0x10)
        sub_140b2a070(queue, 1);
    char *entry = *(char **)(queue + 0x18);
    *(char **)(queue + 0x18) = entry + 0x10;
    struct Pair { __int64 x, y; } zero = {0};
    *(struct Pair *)entry = zero;
    *(short *)(entry + 0xe) = 0x216;
    *(double *)entry = value;
    return true;
}
