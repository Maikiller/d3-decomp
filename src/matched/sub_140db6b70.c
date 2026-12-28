void sub_140db66d0(void *);
void sub_140d722e0(void *, void *);
void sub_140db6b70(char *p)
{
    void *item = *(void **)(p + 0x10);
    void *owner = *(void **)(p + 0x30);
    if (item) {
        sub_140db66d0(item);
        sub_140d722e0(owner, item);
        *(void **)(p + 0x10) = 0;
    }
}
