#define P(p,n) (*(char * *)((char *)(p) + (n)))
typedef void (*Release)(char *,char *);
int sub_1408fb1b0(char * p) {
    if (!p) return -2;
    if (P(p,0x28)) {
        (*(Release *)(p + 0x38))(P(p,0x40),P(p,0x28));
        P(p,0x28) = 0;
    }
    return 0;
}
