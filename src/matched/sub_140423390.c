extern void *sub_1401da580(void);
extern int sub_140134650(void *);
extern void sub_1401db370(void *, int);
extern void sub_1401db400(void *);

void sub_140423390(void) {
    void *p = sub_1401da580();
    if (sub_140134650(p) == 0xe) sub_1401db370(p, 0);
    else sub_1401db400(p);
}
