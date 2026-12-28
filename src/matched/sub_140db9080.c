void sub_140db8d90(void *);
void sub_140d722e0(void *, void *);
void sub_140db9080(char *p)
{
    void *item = *(void **)(p + 0x10);
    void *owner = *(void **)(p + 0x30);
    if (item) {
        sub_140db8d90(item);
        sub_140d722e0(owner, item);
        *(void **)(p + 0x10) = 0;
    }
}
