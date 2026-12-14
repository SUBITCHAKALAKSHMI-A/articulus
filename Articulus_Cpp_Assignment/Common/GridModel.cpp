#include "GridModel.h"
#include <algorithm>

GridModel::GridModel(double w,double h):width_(w),height_(h),margin_(40),selected_(Rows*Cols,false){resize(w,h);}
void GridModel::resize(double w,double h){
    width_=w;height_=h;
    dx_=(w-2*margin_)/(Cols-1); dy_=(h-2*margin_)/(Rows-1);
}
Point2D GridModel::point(int r,int c) const {
    return {margin_+c*dx_, margin_+r*dy_};
}
int GridModel::nearestIndex(Point2D p,double threshold) const {
    int best=-1; double dmin=threshold;
    for(int i=0;i<Rows*Cols;++i){
        Point2D q=point(i/Cols,i%Cols); double d=distance(p,q);
        if(d<=dmin){dmin=d;best=i;}
    }
    return best;
}
bool GridModel::toggleNearest(Point2D p,double t){
    int i=nearestIndex(p,t); if(i<0)return false; selected_[i]=!selected_[i]; return true;
}
void GridModel::clear(){std::fill(selected_.begin(),selected_.end(),false);}
bool GridModel::selected(int i)const{return i>=0&&i<(int)selected_.size()&&selected_[i];}
std::vector<Point2D> GridModel::selectedPoints()const{
    std::vector<Point2D> v; for(int i=0;i<(int)selected_.size();++i)if(selected_[i])v.push_back(point(i/Cols,i%Cols)); return v;
}
int GridModel::count()const{int n=0;for(bool b:selected_)if(b)++n;return n;}
