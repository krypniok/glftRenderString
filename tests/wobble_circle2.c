#include <GLFW/glfw3.h>
#include <math.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600
#define STEP 0.01f
#define TWO_PI 6.28318530718f

// HSV → RGB conversion
void hsv2rgb(float h, float s, float v, float* r, float* g, float* b) {
    float c = v * s;
    float x = c * (1 - fabsf(fmodf(h / 60.0f, 2) - 1));
    float m = v - c;
    float rp = 0, gp = 0, bp = 0;

    if (h < 60)      { rp = c; gp = x; bp = 0; }
    else if (h < 120){ rp = x; gp = c; bp = 0; }
    else if (h < 180){ rp = 0; gp = c; bp = x; }
    else if (h < 240){ rp = 0; gp = x; bp = c; }
    else if (h < 300){ rp = x; gp = 0; bp = c; }
    else             { rp = c; gp = 0; bp = x; }

    *r = rp + m;
    *g = gp + m;
    *b = bp + m;
}

void drawWobbleWaves(float t) {
    float x0 = WIDTH / 2.0f;
    float y0 = HEIGHT / 2.0f;

    float base_r = 200.0f;

    for (float angle = 0; angle < TWO_PI; angle += STEP) {
        // jede linie kriegt individuelle frequenz, die selbst auch schwingt
        float base_freq = 5.0f + sinf(angle * 12.0f + t * 0.7f) * 2.0f;
        float amp = 40.0f + sinf(angle * 7.0f + t * 0.3f) * 20.0f;

        float wobble = sinf(t * base_freq + angle * 6.0f) * amp;
        float r = base_r + wobble;

        float x1 = x0 + cosf(angle) * r;
        float y1 = y0 + sinf(angle) * r;

        // farbe hängt vom sinuswert direkt ab → mitschwingend
        float hue = fmodf((sinf(t + angle * 2.0f) * 180.0f + 180.0f), 360.0f);
        float rr, gg, bb;
        hsv2rgb(hue, 1.0f, 1.0f, &rr, &gg, &bb);

        glBegin(GL_LINES);
            glColor3f(rr, gg, bb);
            glVertex2f(x0, y0);
            glVertex2f(x1, y1);
        glEnd();
    }
}

int main() {
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Wobble Rainbow Sync", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    glOrtho(0, WIDTH, HEIGHT, 0, -1, 1);
    glLineWidth(1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    while (!glfwWindowShouldClose(window)) {
        float t = (float)glfwGetTime();

        glClear(GL_COLOR_BUFFER_BIT);
        drawWobbleWaves(t);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
