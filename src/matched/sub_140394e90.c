typedef struct { __int64 fields[8]; } Temp;
extern void sub_140394f00(Temp *);
extern void sub_1401b14a0(void *, Temp *);

void sub_140394e90(void *p, int *flag) {
    if (*flag) {
        Temp tmp;
        sub_140394f00(&tmp);
        sub_1401b14a0(p, &tmp);
    }
}
