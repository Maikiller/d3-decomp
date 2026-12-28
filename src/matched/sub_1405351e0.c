void sub_140535070(void *);
void cleanup(void *);

extern "C" void sub_1405351e0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140535070(p);
}
