extern int sub_14019cd20(void *);
extern void *sub_140197ef0(void *);
extern void *sub_1405003a0(void *);
extern void sub_140542370(void *, int);
static __inline void on(void *p, int v) { sub_140542370(p, v); }
void sub_1405424c0(void *p) {
    if (sub_14019cd20(p)) on(sub_1405003a0(sub_140197ef0(p)), 1);
}
