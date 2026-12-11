// Earth in WASM (the "light file": builds to earth.wasm). Real coastlines come from land.png (720x360 mask, copied into M by the page).
// px() -> 0xAABBGGRR for one pixel of an n*n frame. t spin, tilt axial tilt, sun azimuth (rad), cloud cover 0..1.
float sinf(float), cosf(float), sqrtf(float), atan2f(float, float), asinf(float);
unsigned char M[720*360];
static float L(float la, float lo) {                       // bilinear land fraction at lat, lon (radians)
  float fx = (lo/6.2831853f+.5f)*720-.5f, fy = (.5f-la/3.1415927f)*360-.5f;
  int x = (int)(fx+720)%720, y = fy < 0 ? 0 : fy > 358 ? 358 : (int)fy; float a = fx+720-(int)(fx+720), b = fy < 0 ? 0 : fy > 358 ? 1 : fy-y;
  int x1 = (x+1)%720; return ((M[y*720+x]*(1-a)+M[y*720+x1]*a)*(1-b)+(M[y*720+720+x]*(1-a)+M[y*720+720+x1]*a)*b)/255;
}
static float N(float x, float y, float z) { return sinf(3*x+2*sinf(2*y+z))*sinf(3*y+1.7f*z)*cosf(3*z-x)+.5f*sinf(9*x+7*z)*sinf(8*y-5*x); }
unsigned px(int i, int j, int n, float t, float tilt, float sun, float cloud) {
  float u = (2.f*i/n-1)*1.15f, v = (1-2.f*j/n)*1.15f, d = 1-u*u-v*v;
  if (d < 0) return 0xff000000 | (((i*7919+j*104729)%997 < 2) * 0x00ffffff);
  float z = sqrtf(d), c = cosf(t), s = sinf(t), x = u*c-z*s, w = z*c+u*s, y = v;     // spin
  float nl = u*sinf(sun)*.8f + v*.3f + z*cosf(sun)*.8f, l = nl > 0 ? .16f+.84f*nl : .16f+.2f*nl;  // day/night
  c = cosf(tilt); s = sinf(tilt); float ty = y*c-w*s; w = y*s+w*c; y = ty;           // axial tilt
  float la = asinf(y), lo = atan2f(x, w), m = L(la, lo), ay = y < 0 ? -y : y;
  float dry = N(x*1.5f, y*2, w*1.5f)*.5f+.5f - ay*1.6f, ice = (ay-.82f)*14; ice = ice < 0 ? 0 : ice > 1 ? 1 : ice;
  float lr = .2f+.45f*(dry>.55f?1:dry<.2f?0:(dry-.2f)/.35f)+.05f*N(x*3.1f,y*3.1f,w*3.1f), lg = .45f+.1f*(dry>.55f?1:dry<.2f?0:(dry-.2f)/.35f)-.05f*ay, lb = .15f+.1f*(dry>.55f);
  float oc = .25f+.5f*(1-ay*.5f), r = .02f+.03f*(1-ay), g = .1f+.25f*oc, b = .3f+.5f*oc;   // ocean
  float sp = nl > 0 ? nl*nl*nl*nl*nl*nl*nl*nl*nl*nl : 0;                                  // glint (ocean only)
  r = r*(1-m)+lr*m + sp*(1-m)*.4f; g = g*(1-m)+lg*m + sp*(1-m)*.4f; b = b*(1-m)+lb*m + sp*(1-m)*.4f;
  r += (.95f-r)*ice*(m*.9f+.1f); g += (.97f-g)*ice*(m*.9f+.1f); b += (1-b)*ice*(m*.9f+.1f);
  float cl = (N(x*1.3f+t*.1f, y*1.9f, w*1.3f)*.5f+.5f)*.85f + .15f*N(x*2.7f,y*3.3f,w*2.9f); cl = (cl-(1-cloud)*.9f)*3; cl = cl < 0 ? 0 : cl > .85f ? .85f : cl;
  r += (1-r)*cl; g += (1-g)*cl; b += (1-b)*cl;
  float rim = (1-z)*(1-z)*(1-z); r += rim*.15f*(l+.3f); g += rim*.4f*(l+.3f); b += rim*.8f*(l+.3f);
  #define K(a) (unsigned)((a*l > 1 ? 1 : a*l < 0 ? 0 : a*l) * 255)
  return 0xff000000 | K(b)<<16 | K(g)<<8 | K(r);
}
