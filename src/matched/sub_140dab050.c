int sub_140dafbb0(void *, void *, int, void *);
int sub_140db0400(void *, int, int, int);
int sub_140dab050(void *p, int a, int b, void *arg4, void *arg5, void *unused, void *arg) {
    char state[0x50];
    int result = sub_140dafbb0(state, p, a, arg);
    if (result) return result;
    return sub_140db0400(state, b, 0, 0);
}
