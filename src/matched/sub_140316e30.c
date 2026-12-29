extern void *g_14166efd8;
void *sub_140197cc0(void);
int sub_1402689f0(void *);
void sub_1403186f0(int);

void sub_140316e30(void) {
    if (g_14166efd8) {
        int n = sub_1402689f0(sub_140197cc0());
        if (n != -1)
            sub_1403186f0(n);
    }
}
