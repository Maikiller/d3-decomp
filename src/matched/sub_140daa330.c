extern "C" void sub_140d722e0(void *, void *);
extern "C" void sub_140daa330(char *p)
{
    void *owner = *(void **)(p + 0x38);
    *(int *)(p + 0x2c) = 0;
    if (owner) {
        void *item = *(void **)(p + 0x30);
        if (item) {
            sub_140d722e0(owner, item);
            *(void **)(p + 0x30) = 0;
        }
    }
}
