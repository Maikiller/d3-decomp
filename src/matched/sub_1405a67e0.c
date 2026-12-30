int sub_1404038f0(int);
void sub_1405a67c0(void *, int, int);
void sub_1405a67e0(void *p) {
    for (int i = 0; i < 4; ++i) sub_1405a67c0(p, i, sub_1404038f0(i) != -1); 
}
