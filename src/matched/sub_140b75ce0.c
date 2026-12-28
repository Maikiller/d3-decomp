extern int (*g_140fc1930)(int,int,void *,int,void *,int);
int sub_140b75ce0(void *src, void *dst, int size) {
    return g_140fc1930(0xfde9, 0, src, -1, dst, size);
}
