extern char *state;
int sub_140113ee0(void);
typedef struct { float v[4];
} Vec;
void sub_140190e00(Vec *p)
{
    *(Vec *)(state + 0x4008LL * sub_140113ee0() + 0x4ac) = *p;
}
