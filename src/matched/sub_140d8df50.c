void sub_140d8f110(void *,int);
unsigned __int64 sub_140d8df50(char *p,unsigned __int64 size) {
    if (size > 0x60) {
        sub_140d8f110(*(void **)p,0x12);
        return 0;
    }
    *(unsigned __int64 *)(p+0x10) = size;
    *(unsigned __int64 *)(p+0x18) = (size+7)>>3;
    p[8] = p[9] = 1;
    return size;
}
