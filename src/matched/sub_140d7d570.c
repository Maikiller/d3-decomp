int f(int u, int x, int y) { if (x >= 0) { int r = x + y; if (x == 0 || r >= 0) return r; return 0; } x -= y; return x > 0 ? 0 : x; }
