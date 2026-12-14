#pragma once
#include <windows.h>
#include <GL/gl.h>
#include <GL/glut.h>

class Canvas {
public:
    Canvas(int argc,char** argv,const char* title);
    virtual ~Canvas(){}
    void run();
protected:
    virtual void draw()=0;
    virtual void mouseButton(int button,int state,int x,int y){}
    virtual void mouseMotion(int x,int y){}
    virtual void keyboard(unsigned char key,int x,int y){}
    int width_,height_;
    void requestRedraw();
private:
    static Canvas* instance_;
    static void displayCallback();
    static void reshapeCallback(int w,int h);
    static void mouseCallback(int b,int s,int x,int y);
    static void motionCallback(int x,int y);
    static void keyboardCallback(unsigned char k,int x,int y);
};
