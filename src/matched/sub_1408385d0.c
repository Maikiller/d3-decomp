struct S { int a, id; };
void *sub_1407744b0(int);
void sub_140838600(void *, struct S *);
void sub_1408385d0(struct S *s)
{
    void *t = sub_1407744b0(s->id);
    sub_140838600(t, s);
}
