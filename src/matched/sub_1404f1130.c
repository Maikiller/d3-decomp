void sub_1404f1150(void *);
void cleanup(void *);

extern "C" void sub_1404f1130(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1404f1150(p);
}
