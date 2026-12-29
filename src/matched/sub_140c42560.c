void *sub_140c445d0(void *, int);

int sub_140c42560(void *p, int code, void **out) {
    if (code != 0x50002c)
        return 0x30;
    *out = sub_140c445d0(p, 0);
    return 0;
}
