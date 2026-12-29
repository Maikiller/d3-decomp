extern "C" {
void sub_14092f390(void *);
void sub_14092f430(void *);
void sub_1408fd2b0(void *, void *);
void sub_140f42b80(void *);
void sub_140f42c50(void *);
void *sub_140df1350(void *, void *);
}
struct Temp {
    char data[0x28];
    Temp() { sub_14092f390(this); }
    ~Temp() { sub_14092f430(this); }
};
struct Lock {
    void *ptr;
    bool held;
    Lock(void *p) : ptr(p), held(true) { sub_140f42b80(ptr); }
    ~Lock() { if (held) sub_140f42c50(ptr); }
};
bool sub_140dedf30(char *p, void *q) {
    Temp temp;
    sub_1408fd2b0(q, &temp);
    Lock lock(p + 0x78);
    return sub_140df1350(p + 0x58, &temp) != 0;
}
