extern int sub_14019cd20(void *);
extern void *sub_140197ef0(void *);
extern void *sub_1405003a0(void *);
extern void sub_140542370(void *, unsigned char);
void sub_140542500(void *p)
{
    if (sub_14019cd20(p)) {
        void *target = sub_1405003a0(sub_140197ef0(p));
        sub_140542370(target,0);
    }
}
