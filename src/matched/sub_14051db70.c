void sub_14051db90(void *);
void cleanup(void *);

extern "C" void sub_14051db70(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14051db90(p);
}
