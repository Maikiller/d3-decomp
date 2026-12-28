typedef struct Obj { struct VT { void *p[9]; void (*f48)(struct Obj*, int); } *vt; } Obj;
typedef struct B { unsigned long long id; char s[0x200]; } B;
int sub_1406ed110(void);
char *sub_14034a3f0(int);
void sub_1401ba4e0(B*, void*, void*);
unsigned long long *sub_1401ba3b0(void);
Obj *sub_140197c20(B*);
void sub_1404bb820(Obj*, int);
void sub_140346db0(int a)
{
    B b;
    if (!sub_1406ed110()) {
        char *p = sub_14034a3f0(a);
        sub_1401ba4e0(&b, *(void**)p, p + 8);
        if (b.id != *sub_1401ba3b0()) {
            Obj *o = sub_140197c20(&b);
            sub_1404bb820(o, 0x12c);
            o->vt->f48(o, 1);
        }
    }
}
