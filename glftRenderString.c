#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include <GLFW/glfw3.h>
#include <ft2build.h>
#include FT_FREETYPE_H

#include "glftRenderString.h"

#define GLIDBASE glLoadIdentity(); \
glTranslated(0.375, 0.375, 0);

glftFont* glftDefaultFont = NULL;

bool glftSetCurrentFont(glftFont* font) {
    glftDefaultFont = font;
    return true;
}

glftFont* glftLoadFont(char* filename, int fontsize) {
    glftFont* pFont = malloc(sizeof(glftFont));
    pFont->size = fontsize;
    if (!pFont) {
        printf("ERROR::Memory allocation failed\n");
        return NULL;
    }

    strcpy(pFont->filename, filename); 

    FT_Library ft;
    if (FT_Init_FreeType(&ft)) {
        printf("ERROR::FREETYPE: Could not initialize FreeType library\n");
        free(pFont);
        return NULL;
    }

    FT_Face face;
    if (FT_New_Face(ft, filename, 0, &face)) {
        printf("ERROR::FREETYPE: Could not load font: %s\n", filename);
        free(pFont);
        return NULL;
    } else {
        FT_Set_Pixel_Sizes(face, 0, fontsize);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        // Schriftartname auslesen
        strcpy(pFont->font_name, FT_Get_Postscript_Name(face)); 

        for (unsigned char c = 0; c < 128; c++) {
            if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
                printf("ERROR::FREETYPE: Could not load glyph\n");
                continue;
            }

            unsigned int texture;
            glGenTextures(1, &texture);
            glBindTexture(GL_TEXTURE_2D, texture);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

            unsigned char* rgbaBuffer = malloc(face->glyph->bitmap.width * face->glyph->bitmap.rows * 4);
            for (int i = 0; i < face->glyph->bitmap.width * face->glyph->bitmap.rows; i++) {
                rgbaBuffer[i * 4 + 0] = 255; // R
                rgbaBuffer[i * 4 + 1] = 255; // G
                rgbaBuffer[i * 4 + 2] = 255; // B
                rgbaBuffer[i * 4 + 3] = face->glyph->bitmap.buffer[i]; // Alpha
            }

            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                GL_RGBA,
                face->glyph->bitmap.width,
                face->glyph->bitmap.rows,
                0,
                GL_RGBA,
                GL_UNSIGNED_BYTE,
                rgbaBuffer
            );

            pFont->characters[c].textureID = texture;
            pFont->characters[c].size_x = (int)face->glyph->bitmap.width;
            pFont->characters[c].size_y = (int)face->glyph->bitmap.rows;
            pFont->characters[c].bearing_x = (int)face->glyph->bitmap_left;
            pFont->characters[c].bearing_y = (int)face->glyph->bitmap_top;
            pFont->characters[c].advance = (int)(face->glyph->advance.x);
            // Store character height (distance from top to baseline)

                        
            pFont->characters[c].height = (int)face->glyph->metrics.horiBearingY;

            pFont->maxheight = pFont->characters[c].height;
        }
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    FT_Done_Face(face);
    FT_Done_FreeType(ft);

    return pFont;
}

void glftRenderCharRotated(char c, float x, float y, float scale, float rotation) {
    glftCharacter ch = glftDefaultFont->characters[(unsigned char)c];
    float w;
    float h;
    float half_h;
    float bearing_x;
    float xpos;
    float ypos;

    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_TRANSFORM_BIT);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glEnable(GL_TEXTURE_2D);

    // Calculate character dimensions with scaling applied
    w = ch.size_x * scale;
    h = ch.size_y * scale;

    // Calculate half width and half height for centering
    half_h = h / 2.0f;

    // Calculate bearing offset for horizontal centering
    bearing_x = ch.bearing_x * scale;

    // Calculate x and y position
    xpos = x + bearing_x;
    ypos = y - (ch.size_y - ch.bearing_y + (ch.height/64)) * scale;

    ypos += ch.size_y - ch.bearing_y;
    ypos += half_h;

    glTranslatef(xpos, ypos, 0.0f);
    glRotatef(rotation, 0.0f, 0.0f, 1.0f);
    glTranslatef(-w, -h, 0.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBindTexture(GL_TEXTURE_2D, ch.textureID);
    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex2f(0, 0);
        glTexCoord2f(1, 0); glVertex2f(w, 0);
        glTexCoord2f(1, 1); glVertex2f(w, h);
        glTexCoord2f(0, 1); glVertex2f(0, h);
    glEnd();
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
    glPopAttrib();
}

void glftRenderChar(char c, float x, float y, float scale) {
    glftCharacter ch = glftDefaultFont->characters[(unsigned char)c];
    float xpos = x + ch.bearing_x * scale;
    float ypos = y - ch.bearing_y * scale;
    float w = ch.size_x * scale;
    float h = ch.size_y * scale;

    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT);
    glPushMatrix();
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, ch.textureID);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(xpos, ypos);
        glTexCoord2f(1.0f, 0.0f); glVertex2f(xpos + w, ypos);
        glTexCoord2f(1.0f, 1.0f); glVertex2f(xpos + w, ypos + h);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(xpos, ypos + h);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    glPopMatrix();
    glPopAttrib();
}

void glftRenderCharDownUp(char c, float x, float y, float scale, float rotation) {
    glftCharacter ch = glftDefaultFont->characters[(unsigned char)c];

    float xpos = x + ch.bearing_x * scale;
    float ypos = y - (ch.size_y - ch.bearing_y + ch.size_y) * scale;

    float w = ch.size_x * scale;
    float h = ch.size_y * scale;

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, ch.textureID);

    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex2f(xpos, ypos + h);
    glTexCoord2f(0.0f, 1.0f); glVertex2f(xpos, ypos);
    glTexCoord2f(1.0f, 1.0f); glVertex2f(xpos + w, ypos);
    glTexCoord2f(1.0f, 0.0f); glVertex2f(xpos + w, ypos + h);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, 0);
}

int glftRenderText(const char* text, float x, float y, float scale, unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    int width = 0;
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT | GL_TRANSFORM_BIT);
    glPushMatrix();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glColor4ub(r, g, b, a);
    for (const char* c = text; *c; c++) {
        glftRenderChar(*c, x, y, scale);
        x += (glftDefaultFont->characters[(unsigned char)*c].advance >> 6) * scale;
        width += (glftDefaultFont->characters[(unsigned char)*c].advance >> 6) * scale;
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glPopMatrix();
    glPopAttrib();
    return width;
}

int glftMeasureString(const char* text, float scale) {
    int width = 0;
    for (const char* c = text; *c; c++) {
        glftCharacter ch = glftDefaultFont->characters[(unsigned char)*c];
        width += (ch.advance >> 6) * scale;
    }
    return width;
}

void glftCleanup() {
    if (glftDefaultFont) {
        for (unsigned char c = 0; c < 128; c++) {
            glDeleteTextures(1, &glftDefaultFont->characters[c].textureID);
        }
        free(glftDefaultFont);
    }
}


