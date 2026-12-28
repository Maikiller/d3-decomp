void sub_1405e2090(void *);
void cleanup(void *);

extern "C" void sub_1405e2810(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405e2090(p);
}
