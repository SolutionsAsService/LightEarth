// pyEarth's math in WASM: LLH -> ECEF (WGS84, like pyproj "geocent", /1e6) and the glRotated(rx) glRotated(ry) glRotated(rz) stack.
// JS fills I (lon,lat degrees), calls ecef(n) once, then rot(n, rx, ry, rz) per frame and reads O (x,y,z).
double sin(double), cos(double), sqrt(double);
double I[2*90000], E[3*90000], O[3*90000];
void ecef(int n) {
  for (int i = 0; i < n; i++) {
    double lo = I[2*i]*.017453292519943295, la = I[2*i+1]*.017453292519943295, s = sin(la), N = 6378137/sqrt(1-.0066943799901413165*s*s);
    E[3*i] = N*cos(la)*cos(lo)/1e6; E[3*i+1] = N*cos(la)*sin(lo)/1e6; E[3*i+2] = N*(1-.0066943799901413165)*s/1e6;
  }
}
void rot(int n, double rx, double ry, double rz) {
  double a = rx*.017453292519943295, b = ry*.017453292519943295, c = rz*.017453292519943295, ca = cos(a), sa = sin(a), cb = cos(b), sb = sin(b), cc = cos(c), sc = sin(c);
  for (int i = 0; i < n; i++) {
    double x = E[3*i], y = E[3*i+1], z = E[3*i+2], x1 = x*cc-y*sc, y1 = x*sc+y*cc, x2 = x1*cb+z*sb, z2 = z*cb-x1*sb;   // Rz, then Ry
    O[3*i] = x2; O[3*i+1] = y1*ca-z2*sa; O[3*i+2] = y1*sa+z2*ca;                                                       // then Rx
  }
}
