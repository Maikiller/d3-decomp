unsigned sub_140aa0520(void *);
void sub_140c158d0(void *);
void sub_140a8dc30(char *p) {
    unsigned long long n = sub_140aa0520(p);
    if (n != *(unsigned long long *)(p + 0x10)) {
        sub_140c158d0(p + 0x8);
        *(unsigned long long *)(p + 0x10) = n;
    }
}
