typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int width, height, hbx, hby, hadv, vbx, vby, vadv; } S;
void sub_140d72800(S *m, int advance)
{
    int bearing = m->hby;
    int height = m->height;
    if (bearing < 0) {
        if (height < bearing)
            height = bearing;
    } else if (bearing > 0)
        height -= bearing;
    if (!advance)
        advance = height * 12 / 10;
    m->vbx = m->hbx - m->hadv / 2;
    m->vby = (advance - height) / 2;
    m->vadv = advance;
}
