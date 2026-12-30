void sub_140b7f9f0(char *, void *);
void sub_140b7e300(char **ctx, void *obj) {
    if (*(char *)((char *)obj + 0x9b) == 1) {
        void *entry = *(void * *)((char *)obj + 0x48);
        if (entry && entry != *(void * *)((char *)obj + 0x50)) {
            sub_140b7f9f0(*ctx + 0x928, entry);
            *(void * *)((char *)obj + 0x48) = 0;
        }
    }
}
