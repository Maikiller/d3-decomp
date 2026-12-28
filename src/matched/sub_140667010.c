void sub_1406670a0(void *);
void cleanup(void *);

extern "C" void sub_140667010(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406670a0(p);
}
