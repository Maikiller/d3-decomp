extern void sub_1404bf520(int *, int);
void sub_1404c0830(char *p, char *e) {
    unsigned short idx;
    int id;
    sub_1404bf520((int *)e, 0);
    id = *(int *)e;
    idx = *(unsigned short *)e;
    if (id != -1) {
        *(int *)e = -1;
        *(unsigned short *)(e + 0x4) = *(unsigned short *)(p + 0x112);
        ++*(int *)(p + 0x114);
        *(unsigned short *)(p + 0x112) = idx;
        if (idx == *(unsigned short *)(p + 0x108)) {
            do {
                --*(unsigned short *)(p + 0x108);
                e -= 0x7b8;
            } while (*(unsigned short *)(p + 0x108) != 0xffff && *(int *)e == -1);
        }
        --*(int *)(p + 0x10c);
    }
}
