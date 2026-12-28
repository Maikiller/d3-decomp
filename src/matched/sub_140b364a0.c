typedef void (*Method)(void *, void *);
void *sub_140b364a0(char *p, void *out) {
    Method **obj = *(Method ***)(p + 0xc90);
    (*obj)[3](obj, out);
    return out;
}
