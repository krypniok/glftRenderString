#include <GLFW/glfw3.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600
#define SEGMENTS 200
#define TEX_WIDTH 768
#define TEX_HEIGHT 128

float time = 0.0f;

float amp = 40.0f;
float spacing = 60.0f;
float minFreq = 0.012f;
float maxFreq = 0.024f;

float modFreq = 0.005f;
float wobbleSpeed = 1.8f;
float scrollSpeed = 0.61f;

GLuint texID;

void generateXorTexture(unsigned char* data, int w, int h) {
    unsigned char* temp = malloc(w * h * 3);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            unsigned char val = (x ^ y) & 0xFF;
            int i = (y * w + x) * 3;
            temp[i + 0] = val;
            temp[i + 1] = 255 - val;
            temp[i + 2] = (val * 2) % 256;
        }

    // einfacher 3x3 blur
    for (int y = 1; y < h - 1; ++y) {
        for (int x = 1; x < w - 1; ++x) {
            int r = 0, g = 0, b = 0;
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    int i = ((y + dy) * w + (x + dx)) * 3;
                    r += temp[i + 0];
                    g += temp[i + 1];
                    b += temp[i + 2];
                }
            }
            int i = (y * w + x) * 3;
            data[i + 0] = r / 9;
            data[i + 1] = g / 9;
            data[i + 2] = b / 9;
        }
    }

    free(temp);
}


void loadTexture() {
    unsigned char* data = malloc(TEX_WIDTH * TEX_HEIGHT * 3);
    generateXorTexture(data, TEX_WIDTH, TEX_HEIGHT);

    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEX_WIDTH, TEX_HEIGHT, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    free(data);
}

float lerp(float a, float b, float t) {
    return a + t * (b - a);
}

// neue globale variablen oben:
float ampBase = 40.0f;           // grund-amplitude
float ampSwingAmp = 15.0f;       // wie stark die amplitude schwingt
float ampSwingFreq = 0.8f;       // geschwindigkeit der amplitude-schwingung

void drawWaveBandWithTex() {
    float dx = (float)WIDTH / SEGMENTS;
    float midY = HEIGHT / 2;

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texID);

    float scroll = fmodf(time * scrollSpeed, 1.0f);
    float ampMod = ampBase + sinf(time * ampSwingFreq) * ampSwingAmp;

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= SEGMENTS; i++) {
        float x = i * dx;

        float mod = sinf(x * modFreq + time * wobbleSpeed) * 0.5f + 0.5f;
        float freqTop = lerp(minFreq, maxFreq, mod);
        float freqBot = lerp(minFreq, maxFreq, 1.0f - mod);

        // amplitude für top und bottom leicht unterschiedlich:
        float ampTop = ampMod * 0.8f;
        float ampBot = ampMod * 1.2f;

        float y1 = midY - spacing + sinf(x * freqTop + time * 2.0f) * ampTop;
        float y2 = midY + spacing + sinf(x * freqBot + time * 2.0f + 1.0f) * ampBot;

        float u = fmodf(((float)i / SEGMENTS) + scroll, 1.0f);

        float v1 = 0.0f;
        float v2 = 1.0f;

        glTexCoord2f(u, v1); glVertex2f(x, y1);
        glTexCoord2f(u, v2); glVertex2f(x, y2);
    }
    glEnd();

    glDisable(GL_TEXTURE_2D);
}


int main() {
    if (!glfwInit()) return -1;
    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Stretched Texture Band", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window);
    glOrtho(0, WIDTH, HEIGHT, 0, -1, 1); // 2D

    loadTexture();

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);
        drawWaveBandWithTex();
        glfwSwapBuffers(window);
        glfwPollEvents();
        time += 0.01f;
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}