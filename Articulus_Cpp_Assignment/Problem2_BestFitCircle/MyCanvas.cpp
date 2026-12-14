#include "MyCanvas.h"
#include <GL/glu.h>
#include <cmath>
#include <string>
MyCanvas::MyCanvas(int argc,char** argv):Canvas(argc,argv,"Problem 2 - Best Fit Circle"),grid_(),fitted_(){}
void MyCanvas::draw(){
    glClear(GL_COLOR_BUFFER_BIT);grid_.resize(width_,height_);
    glPointSize(6);glBegin(GL_POINTS);
    for(int i=0;i<400;++i){if(grid_.selected(i))glColor3f(0,0,1);else glColor3f(.55f,.55f,.55f);
        Point2D p=grid_.point(i/20,i%20);glVertex2d(p.x,p.y);}
    glEnd();
    if(fitted_.valid){glColor3f(1,0,0);glLineWidth(2);glBegin(GL_LINE_LOOP);
        for(int i=0;i<180;++i){double a=6.283185307179586*i/180;glVertex2d(fitted_.x+fitted_.radius*cos(a),fitted_.y+fitted_.radius*sin(a));}
        glEnd();glLineWidth(1);}
    glutSwapBuffers();
}
void MyCanvas::mouseButton(int b,int s,int x,int y){
    if(b==GLUT_LEFT_BUTTON&&s==GLUT_DOWN){grid_.toggleNearest({(double)x,(double)y},12.0);fitted_.valid=false;requestRedraw();}
}
void MyCanvas::keyboard(unsigned char k,int,int){
    if(k=='c'||k=='C'){grid_.clear();fitted_.valid=false;}
    if(k=='g'||k=='G'){Circle candidate;if(fitCircleLeastSquares(grid_.selectedPoints(),candidate))fitted_=candidate;else fitted_.valid=false;}
    requestRedraw();
}
