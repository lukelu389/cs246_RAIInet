module;
#include <X11/Xlib.h>
#include <X11/Xutil.h>
module xwindow;
import <iostream>;
import <cstdlib>;
import <string>;

using namespace std;

struct Xwindow::Impl{
    Display *d;
    Window w;
    int s;
    GC gc;
    XColor colours[Xwindow::NumColours];
};

Xwindow::Xwindow(int width, int height): impl{std::make_unique<Impl>()}, width_{width}, height_{height}{
  impl->d = XOpenDisplay(NULL);
  if (impl->d == NULL) throw std::runtime_error{"Cannot Open X display"};
  impl->s = DefaultScreen(impl->d);
  impl->w = XCreateSimpleWindow(impl->d, RootWindow(impl->d, impl->s), 10, 10, width, height, 1,
                          BlackPixel(impl->d, impl->s), WhitePixel(impl->d, impl->s));
  XSelectInput(impl->d, impl->w, ExposureMask | KeyPressMask);
  XMapRaised(impl->d, impl->w);

  Pixmap pix = XCreatePixmap(impl->d,impl->w,width,
        height,DefaultDepth(impl->d,DefaultScreen(impl->d)));
  impl->gc = XCreateGC(impl->d, pix, 0,(XGCValues *)0);

  XFlush(impl->d);
  XFlush(impl->d);

  // Set up colours.
  Colormap cmap;
  const char *names[NumColours]={"white", "black", "red", "forest green", "blue", "light gray", "dim gray", "gold", "saddle brown"};

  cmap=DefaultColormap(impl->d,DefaultScreen(impl->d));
  for(int i=0; i < NumColours; ++i) {
      XParseColor(impl->d,cmap,names[i],&impl->colours[i]);
      XAllocColor(impl->d,cmap,&impl->colours[i]);
    }

  XSetForeground(impl->d,impl->gc,impl->colours[Black].pixel);

  // Make window non-resizeable.
  XSizeHints hints;
  hints.flags = (USPosition | PSize | PMinSize | PMaxSize );
  hints.height = hints.base_height = hints.min_height = hints.max_height = height;
  hints.width = hints.base_width = hints.min_width = hints.max_width = width;
  XSetNormalHints(impl->d, impl->w, &hints);

  XSynchronize(impl->d, True);

  // Anything drawn before the window is on screen is lost, so wait until it is.
  XEvent event;
  XNextEvent(impl->d, &event);
  while(event.type != Expose) XNextEvent(impl->d, &event);
}

Xwindow::~Xwindow() {
    XFreeGC(impl->d, impl->gc);
    XCloseDisplay(impl->d);
}

int Xwindow::width()const {return width_;}
int Xwindow::height()const {return height_;}

void Xwindow::fillRectangle(int x, int y, int width, int height, int colour) {
    XSetForeground(impl->d, impl->gc, impl->colours[colour].pixel);
    XFillRectangle(impl->d, impl->w, impl->gc, x, y, width, height);
    XSetForeground(impl->d, impl->gc, impl->colours[Black].pixel);
}

void Xwindow::drawString(int x, int y, const string &msg, int colour) {
    XSetForeground(impl->d, impl->gc, impl->colours[colour].pixel);
    XDrawString(impl->d, impl->w, impl->gc,  x, y, msg.c_str(), msg.length());
    XSetForeground(impl->d, impl->gc, impl->colours[Black].pixel);
}

void Xwindow::flush(){XFlush(impl->d);}
