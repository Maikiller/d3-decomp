extern char *Glob;
extern int K1, K2;
void *G(void *mgr, int id);
void *sub_1401db330(int id)
{
    if (id != -1) {
        void *m = *(void **)(Glob + 0xa20);
        if (m) {
            if (id == K1)
                id = K2;
            return G(m, id);
        }
    }
    return 0;
}
