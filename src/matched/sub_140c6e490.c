extern __int64 sub_140c6e4c0(void **,int,void *,void *);
void *sub_140c6e490(int n, void *a, void *b) {
    void *out;
    return sub_140c6e4c0(&out, n, a, b) < 0 ? 0 : out;
}
