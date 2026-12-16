#include "texture.h"
#include <iostream>
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <GL/glu.h>

using namespace std;

float tranX = 0.0f, tranY = 0.0f, tranZ = 0.0f;


void initGL() {
    glEnable(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // for repetition
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); // for repetition
}

void keyCallBack(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if(action==GLFW_PRESS || action == GLFW_REPEAT) {
        if(key==GLFW_KEY_UP) tranY += 1.0f;
        if(key==GLFW_KEY_DOWN) tranY -= 1.0f;
        if(key==GLFW_KEY_RIGHT) tranX += 1.0f;
        if(key==GLFW_KEY_LEFT) tranX -= 1.0f;
        if(key==GLFW_KEY_W) tranZ += 1.0f;
        if(key==GLFW_KEY_S) tranZ -= 1.0f;
    }
}


void drawGLScene() {
    auto img = LoadTexture("assets/rock.bmp", 255);
    glPushMatrix();
    glScaled(3, 3, 3);
    glPushMatrix();
    glTranslated(tranX, tranY, tranZ);
    // front face
        glBindTexture(GL_TEXTURE_2D, img);
        glBegin(GL_QUADS);
        glTexCoord2d(0, 0);
            glVertex3d(0, 0, 0);
        glTexCoord2d(0, 1);
            glVertex3d(0, 1, 0);
        glTexCoord2d(1, 1);
            glVertex3d(1, 1, 0);
        glTexCoord2d(1, 0);
            glVertex3d(1, 0, 0);
        glEnd();
        // back face
        glBegin(GL_QUADS);
            glVertex3d(0, 0, -1);
            glVertex3d(1, 0, -1);
            glVertex3d(1, 1, -1);
            glVertex3d(0, 1, -1);
        glEnd();

        // right side(viewer)
        glBegin(GL_QUADS);
            glVertex3d(1, 1, 0);
            glVertex3d(1, 1, -1);
            glVertex3d(1, 0, -1);
            glVertex3d(1, 0, 0);
        glEnd();

        // left side (viewer)
        glBegin(GL_QUADS);
            glVertex3d(0, 0, 0);
            glVertex3d(0, 0, -1);
            glVertex3d(0, 1, -1);
            glVertex3d(0, 1, 0);
        glEnd();

        // up side
        glBegin(GL_QUADS);
            glVertex3d(0, 1, 0);
            glVertex3d(0, 1, -1);
            glVertex3d(1, 1, -1);
            glVertex3d(1, 1, 0);
        glEnd();

        // down side
        glBegin(GL_QUADS);
            glVertex3d(0, 0, 0);
            glVertex3d(0, 0, -1);
            glVertex3d(1, 0, -1);
            glVertex3d(1, 0, 0);
        glEnd();
        glPopMatrix();
        glPopMatrix();
}

int main() {
    string name_of_window = "Cube With Texture";
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    GLFWwindow *window = glfwCreateWindow(800, 600, name_of_window.c_str(), NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-10, 10, -10, 10, -10, 10);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glfwSetKeyCallback(window, keyCallBack);

    initGL();
    while (!glfwWindowShouldClose(window)) {

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        drawGLScene();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDisable(GL_COLOR_MATERIAL);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
