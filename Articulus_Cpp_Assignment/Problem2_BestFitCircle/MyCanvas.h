#pragma once
#include "../Common/Canvas.h"
#include "../Common/GridModel.h"
#include "../Common/CircleFitter.h"

class MyCanvas:public Canvas{
public: MyCanvas(int argc,char** argv);
protected:
    void draw() override;
    void mouseButton(int button,int state,int x,int y) override;
    void keyboard(unsigned char key,int x,int y) override;
private:
    GridModel grid_; Circle fitted_;
};
