void sub_1406c0f40(void *);
void cleanup(void *);

extern "C" void sub_1406c1090(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406c0f40(p);
}
