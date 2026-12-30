#define P(p,n) (*(char * *)((char *)(p) + (n)))
extern char * sub_14077d6f0(int);
struct sub_14017dac0 {
    char * data[3];
    sub_14017dac0(char *);
    ~sub_14017dac0();
};
sub_14017dac0 sub_140779e30(int id) {
    return sub_14017dac0(P(sub_14077d6f0(id),0x28));
}
