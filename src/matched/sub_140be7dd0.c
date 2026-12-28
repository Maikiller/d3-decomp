extern void sub_140be74d0(void *, void *);

void sub_140be7dd0(void ****p) {
    void ***item = *p;
    if (item) {
        sub_140be74d0(**item, item);
        *p = 0;
    }
}
