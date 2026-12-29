extern void *g_141707b00;
extern void sub_14071def0(void *, int*);
extern void sub_14082def0(int*);

void sub_14071deb0(int *p) {
    if (g_141707b00)
        sub_14071def0(g_141707b00, p);
    if (*p == 0x30)
        sub_14082def0(p);
}
