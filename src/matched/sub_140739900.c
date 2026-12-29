int sub_140739f70(void *, int);
void sub_14076f410(int, int, int);

void sub_140739900(char *p, int n) {
    int value = sub_140739f70(p, 0);
    sub_14076f410(*(int *)(p + 0x90), value, n);
}
