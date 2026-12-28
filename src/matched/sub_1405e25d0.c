void sub_1405e2730(void *);
void cleanup(void *);

extern "C" void sub_1405e25d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405e2730(p);
}
