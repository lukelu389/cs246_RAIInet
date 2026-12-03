//===========================================
// Owner: Xiao Lu
// Purpose: Wrapper over Xlib. The X types live in a private nested struct that is only 
// defined in the implementation file
//===========================================

export module xwindow;
import <memory>;
import <string>;

export class Xwindow{
    struct Impl;
    std::unique_ptr<Impl> impl;
    int width_, height_;

    public:
        inline static const int White = 0, Black =1 , Red = 2, Green = 3, Blue = 4, LightGray =5, DarkGray =6, Gold =7, Brown =8, NumColours = 9;

        Xwindow(int width, int height);
        ~Xwindow();
        int width() const;
        int height() const;
        void fillRectangle(int x, int y, int w, int h, int colour = Black);
        void drawString(int x, int y, const std::string &msg, int colour = Black);
        void flush();
};
