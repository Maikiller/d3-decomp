#define P(p,n) (*(char * *)((char *)(p) + (n)))
typedef int (*Query)(char *);
int sub_1409292b0(char * p) {
    char * q = P(p,0x70);
    if (q && (*(Query *)(P(q,0)+0x20))(q) == 4) return 0x578;
    char * fallback = P(p,0x80);
    return (*(Query *)(P(fallback,0)+0x10))(fallback);
}
