struct Object { virtual void first() = 0; virtual bool ready() = 0; };
extern void sub_140939120(char *, char *);
void sub_140e11610(char * p, char * q) {
    if (!(*(Object **)(p + 0x8))->ready())
        sub_140939120(p + 0x5f8, q);
}
