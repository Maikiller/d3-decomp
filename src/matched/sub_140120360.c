extern "C" int (*g_140fc1920)(void *, int);
extern "C" void **sub_140120360(int n, void **p)
{
    int ok = g_140fc1920(*p, n);
    return !ok ? p : (void **)0;
}
