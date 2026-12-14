#pragma once
#include "../Common/Canvas.h"
#include "../Common/GridModel.h"
#include "../Common/Geometry.h"

class MyCanvas:public Canvas{
public: MyCanvas(int argc,char** argv);
protected:
    void draw() override;
    void mouseButton(int button,int state,int x,int y) override;
    void mouseMotion(int x,int y) override;
private:
    GridModel grid_; bool dragging_; Point2D center_; double radius_;
    Circle inner_,outer_; std::vector<int> raster_;
    void rasterize();
    Point2D mousePoint(int x,int y)const{return {(double)x,(double)y};}
};
