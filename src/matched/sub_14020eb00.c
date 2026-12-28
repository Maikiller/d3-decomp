struct P { void m(int a, int b); };
extern void *qword_141497288;
extern char byte_1415ed890[];
extern int sub_14019cd20(void *p);
extern void sub_1401959b0(void);
extern P *sub_140197c90(void *p);

void sub_14020eb00(void)
{
    if (qword_141497288 && sub_14019cd20(qword_141497288)) {
        sub_1401959b0();
        return;
    }
    if (sub_14019cd20(byte_1415ed890))
        sub_140197c90(byte_1415ed890)->m(0, 0);
}
