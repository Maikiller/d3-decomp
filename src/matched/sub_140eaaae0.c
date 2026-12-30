void *sub_140eab050(void *);
void sub_140eaaae0(void *obj, int amount) {
    if (obj) {
        void *state = sub_140eab050(obj);
        if (*(int *)((char *)state + 0x4)) *(float *)((char *)obj + 0x50) += (float)amount;
    }
}
