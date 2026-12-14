#include "MyCanvas.h"
#include <GL/glu.h>
#include <algorithm>
#include <cmath>
#include <vector>

MyCanvas::MyCanvas(int argc,char** argv):Canvas(argc,argv,"Problem 1 - Circle Rasterization"),grid_(),dragging_(false),center_{0,0},radius_(0){}
static void circleLine(double x,double y,double r,float red,float green,float blue,float width){
    if(r<0)return; glColor3f(red,green,blue);glLineWidth(width);glBegin(GL_LINE_LOOP);
    for(int i=0;i<120;++i){double a=6.283185307179586*i/120;glVertex2d(x+r*cos(a),y+r*sin(a));}
    glEnd();glLineWidth(1);
}
void MyCanvas::draw(){
    glClear(GL_COLOR_BUFFER_BIT);grid_.resize(width_,height_);
    glPointSize(5);glBegin(GL_POINTS);
    for(int i=0;i<400;++i){if(std::find(raster_.begin(),raster_.end(),i)!=raster_.end())glColor3f(0,0,1);else glColor3f(.55f,.55f,.55f);
        Point2D p=grid_.point(i/20,i%20);glVertex2d(p.x,p.y);}
    glEnd();
    if(dragging_)circleLine(center_.x,center_.y,radius_,0,0,1,3);
    else if(radius_>0){
        circleLine(center_.x,center_.y,radius_,0,0,1,3);
        if(inner_.valid)circleLine(center_.x,center_.y,inner_.radius,1,0,0,1);
        if(outer_.valid)circleLine(center_.x,center_.y,outer_.radius,1,0,0,1);
    }
    glutSwapBuffers();
}
void MyCanvas::mouseButton(int b,int s,int x,int y){
    if(b!=GLUT_LEFT_BUTTON)return;
    if(s==GLUT_DOWN){center_=mousePoint(x,y);radius_=0;inner_.valid=outer_.valid=false;raster_.clear();dragging_=true;}
    else if(s==GLUT_UP&&dragging_){dragging_=false;rasterize();}
    requestRedraw();
}
void MyCanvas::mouseMotion(int x,int y){if(dragging_){radius_=distance(center_,mousePoint(x,y));requestRedraw();}}
void MyCanvas::rasterize(){
    raster_.clear();if(radius_<=0)return;
    const int sectors=72;std::vector<double> best(sectors,1e100);std::vector<int> ids(sectors,-1);
    for(int i=0;i<400;++i){
        Point2D p=grid_.point(i/20,i%20);double dx=p.x-center_.x,dy=p.y-center_.y;
        double d=std::hypot(dx,dy),err=std::fabs(d-radius_);
        double a=std::atan2(dy,dx);if(a<0)a+=6.283185307179586;
        int sector=std::min(sectors-1,(int)(a/(6.283185307179586/sectors)));
        if(err<best[sector]){best[sector]=err;ids[sector]=i;}
    }
    double mn=1e100,mx=0;
    for(int id:ids)if(id>=0){raster_.push_back(id);Point2D p=grid_.point(id/20,id%20);double d=distance(p,center_);mn=std::min(mn,d);mx=std::max(mx,d);}
    if(!raster_.empty()){inner_={center_.x,center_.y,mn,true};outer_={center_.x,center_.y,mx,true};}
    requestRedraw();
}
