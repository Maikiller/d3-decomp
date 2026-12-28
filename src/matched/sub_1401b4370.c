extern void *qword_1414720c8;
extern void sub_140190700(void *);
void sub_1401b4370(void **p)
{
    if (*p) {
        if (qword_1414720c8)
            sub_140190700(p);
        *p = 0;
    }
}
