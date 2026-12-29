int sub_140406490(void *);
void sub_1403d9e60(int);
void sub_1404064c0(int);
void sub_140406350(void);

void sub_140406170(void *p, int skip) {
    if (!skip)
        sub_1403d9e60(sub_140406490(p));
    for (int i = 0; i < 5; ++i)
        sub_1404064c0(i);
    sub_140406350();
}
