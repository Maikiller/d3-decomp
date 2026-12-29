void sub_14082d390(int);
void sub_14071de10(int *, int);

void sub_14071d8f0(int *p) {
    if (*p == 1) {
        *p = 0;
        sub_14082d390(0);
        sub_14071de10(p, 0);
    }
}
