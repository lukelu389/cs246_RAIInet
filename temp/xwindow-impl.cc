module;
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <unistd.h>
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
    XColor colours[Xwindow::NumColours]
};

Xwindow::Xwindow(int width, int height): impl{std::make_unique<Impl>()}, width_{width}, height_{height}{
  impl->d = XOpenDisplay(NULL);
  if (impl->d == NULL) throw std::runtime_error{"Cannot Open X display"}
  impl->s = DefaultScreen(d);
  impl->w = XCreateSimpleWindow(d, RootWindow(impl->d, impl->s), 10, 10, width, height, 1,
                          BlackPixel(d, s), WhitePixel(d, s));
  XSelectInput(impl->d, impl->w, ExposureMask | KeyPressMask);
  XMapRaised(impl->d, impl->w);

  Pixmap pix = XCreatePixmap(impl->d,impl->w,width,
        height,DefaultDepth(d,DefaultScreen(d)));
  impl->gc = XCreateGC(impl->d, pix, 0,(XGCValues *)0);

  XFlush(d);
  XFlush(d);

  // Set up colours.
  XColor xcolour;
  Colormap cmap;
  char color_vals[10][10]={"white", "black", "red", "green", "blue", "cyan", "yellow", "magenta", "orange", "brown"};

  cmap=DefaultColormap(d,DefaultScreen(d));
  for(int i=0; i < 5; ++i) {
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

  usleep(1000);
}

Xwindow::~Xwindow() {
    XFreeGC(impl->d, impl->gc);
    XCloseDisplay(impl->d);
}

int Xwindow::width()const {return width_;}
int Xwindow::height()const {return height_;}

void Xwindow::fillRectangle(int x, int y, int width, int height, int colour) {
    XSetForeground(impl->d, impl->gc, implc->colours[colour])
    XFillRectangle(impl->d, impl->w, impl->gc,  x, y, w, h);
    XSetForeground(impl->d, impl->gc, implc->colours[Black])
}

void Xwindow::drawString(int x, int y, string msg, int colour) {
    XSetForeground(impl->d, impl->gc, implc->colours[colour])
    XDrawString(impl->d, impl->w, impl->gc,  x, y, msg.c_str(), msg.length());
    XSetForeground(impl->d, impl->gc, implc->colours[Black])
}

void Xwindow::flush(){XFlush(impl->d);}
