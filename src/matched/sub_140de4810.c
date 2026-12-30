void sub_140175be0(void *);
void sub_140175470(void *, int);
void sub_140de4810(void ***slot) {
    void **obj = *slot;
    if (obj) {
        if (*(__int64 *)((char *)obj + 0x10) >= 0) {
            sub_140175be0(*obj);
            *obj = 0;
        }
        sub_140175470(obj, 0x18);
    }
}
