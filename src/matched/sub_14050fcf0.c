void sub_1401ec0f0(void*);
int sub_1401d5fe0(void*, int);
void* sub_1401d5f30(void*, int);
void sub_1401e2ce0(void*, void**);
void sub_14050fcf0(char* o, void* b, void* c)
{
    void* s;
    sub_1401ec0f0(o);
    *(int*)(o + 0x9f8) = sub_1401d5fe0(c, 0x99);
    *(int*)(o + 0x9fc) = sub_1401d5fe0(c, 0x9a);
    *(float*)(o + 0xa00) = (float)sub_1401d5fe0(c, 0x9b);
    s = sub_1401d5f30(c, 0xa4);
    sub_1401e2ce0(o + 0xa04, &s);
    sub_1401e2ce0(o + 0xa08, &s);
    sub_1401e2ce0(o + 0xa0c, &s);
    sub_1401e2ce0(o + 0xa10, &s);
}
