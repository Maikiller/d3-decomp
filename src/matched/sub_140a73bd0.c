void * sub_140116000(void *);
int sub_140a73bd0(char *p) {
    void *q = sub_140116000(p + 0x358);
    return (*(int (**)(void *))((char *)*(void **)q + 0x40))(q);
}
