void sub_140ae3ac0(void *);
void cleanup(void *);

extern "C" void sub_140ae3cf0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140ae3ac0(p);
}
