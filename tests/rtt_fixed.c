#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <GL/glu.h>
#include <math.h>
#include <stdio.h>

GLuint tex, fbo;

void draw_triangle()
{
    glBegin(GL_TRIANGLES);
    glColor3f(1,0,0); glVertex2f(-0.6f, -0.4f);
    glColor3f(0,1,0); glVertex2f( 0.6f, -0.4f);
    glColor3f(0,0,1); glVertex2f( 0.0f,  0.6f);
    glEnd();
}

void make_fbo()
{
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 256, 256, 0, GL_RGB, GL_UNSIGNED_BYTE, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
    
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        printf("Framebuffer kaputt\n");
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void draw_rotating_quad(float angle)
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex);

    glPushMatrix();
    glRotatef(angle, 1, 1, 1);

    glBegin(GL_QUADS);
    glTexCoord2f(0,0); glVertex3f(-1,-1,0);
    glTexCoord2f(1,0); glVertex3f( 1,-1,0);
    glTexCoord2f(1,1); glVertex3f( 1, 1,0);
    glTexCoord2f(0,1); glVertex3f(-1, 1,0);
    glEnd();

    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}

int main()
{
    glfwInit();
    GLFWwindow* win = glfwCreateWindow(800, 600, "RTT Fixed", NULL, NULL);
    glfwMakeContextCurrent(win);
    glewInit();

    make_fbo();

    // --- draw to texture ---
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glViewport(0,0,256,256);
    glClearColor(0.1, 0.1, 0.1, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1,1,-1,1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    draw_triangle();
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    float angle = 0;

    while (!glfwWindowShouldClose(win)) {
        glViewport(0,0,800,600);
        glClearColor(0.0,0.0,0.0,1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glEnable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(60, 800.0/600.0, 0.1, 100);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        gluLookAt(0,0,3, 0,0,0, 0,1,0);

        draw_rotating_quad(angle);
        angle += 1;

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    glfwDestroyWindow(win);
    glfwTerminate();
    return 0;
}
