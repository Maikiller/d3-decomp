typedef void (*Set)(void *, int, unsigned char);
void sub_14062cf00(void *p) {
    for (int i = 0; i < 6; ++i) (*(Set **)p)[0x320 / 8](p, i, 1);
}
