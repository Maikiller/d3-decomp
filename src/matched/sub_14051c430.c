extern void *G;
void f(void*, int, int, int, int, int);
void sub_14051c430(char *p) {
    if (*(int*)(p + 0xc68) != -1) {
        f(G, *(int*)(p + 0xc68), 0, 0, 0, 0);
        *(int*)(p + 0xc68) = -1;
    }
}
