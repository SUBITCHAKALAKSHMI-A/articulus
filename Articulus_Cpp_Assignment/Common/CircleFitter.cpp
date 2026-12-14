#include "CircleFitter.h"
#include <algorithm>
#include <cmath>

bool fitCircleLeastSquares(const std::vector<Point2D>& p,Circle& out){
    if(p.size()<3)return false;
    double m[3][4]={};
    for(const auto& q:p){
        double v[3]={q.x,q.y,1.0}, z=-(q.x*q.x+q.y*q.y);
        for(int r=0;r<3;++r){for(int c=0;c<3;++c)m[r][c]+=v[r]*v[c];m[r][3]+=v[r]*z;}
    }
    for(int col=0;col<3;++col){
        int pivot=col;
        for(int r=col+1;r<3;++r)if(std::fabs(m[r][col])>std::fabs(m[pivot][col]))pivot=r;
        if(std::fabs(m[pivot][col])<1e-10)return false;
        for(int c=col;c<4;++c)std::swap(m[col][c],m[pivot][c]);
        double div=m[col][col];for(int c=col;c<4;++c)m[col][c]/=div;
        for(int r=0;r<3;++r)if(r!=col){double f=m[r][col];for(int c=col;c<4;++c)m[r][c]-=f*m[col][c];}
    }
    double A=m[0][3],B=m[1][3],C=m[2][3];
    double r2=(A*A+B*B)/4.0-C;
    if(!(r2>0.0)||!std::isfinite(r2))return false;
    out={-A/2.0,-B/2.0,std::sqrt(r2),true};
    return std::isfinite(out.x)&&std::isfinite(out.y)&&std::isfinite(out.radius);
}
