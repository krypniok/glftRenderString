#include <GLFW/glfw3.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

#define WIDTH 800
#define HEIGHT 800

int minSpikes = 0;
int maxSpikes = 32;
float spikeChangeSpeed = 0.75f;

float centerX = WIDTH / 2.0f;
float centerY = HEIGHT / 2.0f;
float radius = 200.0f;

float timeNow = 0.0f;
float lastTime = 0.0f;

void drawWobbleCircle(float cx, float cy, float r, float t) {
    int segments = 200;
    float angle1 = (segments - 1) * 2.0f * M_PI / segments;

    // freq so berechnet, dass args[segments-1] == args[0]
    float freq = (2.0f * M_PI + sinf(t) - sinf(5.0f * angle1)) / angle1;

    float args[segments + 1];
    for (int i = 0; i <= segments; i++) {
        float angle = i * 2.0f * M_PI / segments;
        // keine t im zweiten sinus für saubere periodizität
        args[i] = freq * angle + t * 2.0f + sinf(5.0f * angle);
    }

    glBegin(GL_POLYGON);

    float cxOffset = sinf(t * 1.1f) * 30;
    float cyOffset = cosf(t * 1.3f) * 30;
    float cr = (sinf(t * 0.7f) + 1.0f) * 0.5f;
    float cg = (sinf(t * 1.3f + 2.1f) + 1.0f) * 0.5f;
    float cb = (sinf(t * 0.9f + 4.2f) + 1.0f) * 0.5f;
    glColor3f(cr, cg, cb);

    for (int i = 0; i <= segments; i++) {
        float angle = i * 2.0f * M_PI / segments;
        float wave = sinf(args[i]);

        float noisyRadius = r + wave * 20.0f;

        float phase = angle + t;
        float rCol = (sinf(phase) + 1.0f) * 0.5f;
        float gCol = (sinf(phase + 2.0f) + 1.0f) * 0.5f;
        float bCol = (sinf(phase + 4.0f) + 1.0f) * 0.5f;
        glColor3f(rCol, gCol, bCol);

        float x = cx + noisyRadius * cosf(angle);
        float y = cy + noisyRadius * sinf(angle);

        glVertex2f(x, y);
    }

    glEnd();
}

int main() {
    if (!glfwInit()) return -1;
    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "wobble'o'rama", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    while (!glfwWindowShouldClose(window)) {
        timeNow = glfwGetTime();
        lastTime = timeNow;

        glViewport(0, 0, WIDTH, HEIGHT);
        glClear(GL_COLOR_BUFFER_BIT);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, WIDTH, HEIGHT, 0, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        drawWobbleCircle(centerX, centerY, radius, timeNow);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
