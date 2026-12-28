int sub_14091bbd0(void *p) {
    void *q = *(void **)((char *)p + 0x8);
    return (*(int (**)(void *, int, char))((char *)*(void **)q + 0x68))(q, 0, 1) ? 0x3ff : 0;
}
