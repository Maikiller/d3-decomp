void sub_1408e6100(void *, void *, float);
void sub_1408e6150(void *obj, void *value) {
    if ((*(int (***)(void *))obj)[13](obj)) {
        sub_1408e6100(obj, value, *(float *)((char *)value + 0xc));
        *(int *)((char *)value + 0x28) = 1;
    }
}
