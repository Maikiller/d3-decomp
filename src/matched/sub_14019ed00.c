void sub_14019ed20(void *);
void cleanup(void *);

extern "C" void sub_14019ed00(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14019ed20(p);
}
