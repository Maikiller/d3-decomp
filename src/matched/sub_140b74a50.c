typedef unsigned __int64 u64;
typedef struct { char b[0x1000]; u64 r; u64 n; } Q;
void sub_140b74a50(Q *q)
{
    u64 r = q->r, i, e;
    i = r + 1; e = i + q->n;
    while (i < e) { if (q->b[i & 0xfff] == 10) break; i++; }
    if (i < e) i++;
    q->n = q->n - i + r;
    q->r = i & 0xfff;
}
