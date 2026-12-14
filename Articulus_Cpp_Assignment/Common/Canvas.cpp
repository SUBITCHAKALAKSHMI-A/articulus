#include "Canvas.h"
Canvas* Canvas::instance_=nullptr;
Canvas::Canvas(int argc,char** argv,const char* title):width_(800),height_(800){
    instance_=this; glutInit(&argc,argv); glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    glutInitWindowSize(width_,height_); glutCreateWindow(title);
    glClearColor(1,1,1,1); glDisable(GL_DEPTH_TEST);
    glutDisplayFunc(displayCallback); glutReshapeFunc(reshapeCallback);
    glutMouseFunc(mouseCallback); glutMotionFunc(motionCallback); glutKeyboardFunc(keyboardCallback);
}
void Canvas::run(){glutMainLoop();}
void Canvas::requestRedraw(){glutPostRedisplay();}
void Canvas::displayCallback(){if(instance_)instance_->draw();}
void Canvas::reshapeCallback(int w,int h){
    if(!instance_)return; instance_->width_=w;instance_->height_=h;
    glViewport(0,0,w,h);glMatrixMode(GL_PROJECTION);glLoadIdentity();gluOrtho2D(0,w, h,0);
    glMatrixMode(GL_MODELVIEW);glLoadIdentity();instance_->requestRedraw();
}
void Canvas::mouseCallback(int b,int s,int x,int y){if(instance_)instance_->mouseButton(b,s,x,y);}
void Canvas::motionCallback(int x,int y){if(instance_)instance_->mouseMotion(x,y);}
void Canvas::keyboardCallback(unsigned char k,int x,int y){if(instance_)instance_->keyboard(k,x,y);}
