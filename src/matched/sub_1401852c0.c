int sub_14017d940(int);
struct S;
struct O { virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35(S *); };
struct S { char p[0x30]; unsigned char fl; char q[7]; O *o; char r[4]; int n; char s[6]; unsigned short w; };
void sub_1401852c0(void *a, S *s)
{
    int n = 0;
    if (s->fl & 8) n = sub_14017d940(s->n) + 1;
    s->w = n;
    s->o->v35(s);
}
