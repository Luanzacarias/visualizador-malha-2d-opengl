#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include "mesh.h"

// Malha global
Mesh mesh;

// Controle de zoom
float zoom = 4.0f;
float offsetX = 0.0f, offsetY = 0.0f;

int isDragging = 0;
int lastMouseX = 0, lastMouseY = 0;


// Malha em 2D
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();
    glScalef(zoom, zoom, 1.0f);
    glTranslatef(offsetX, offsetY, 0.0f);

    glColor3f(0.7f, 0.7f, 0.9f);
    for (int i = 0; i < mesh.face_count; i++) {
        Face *f = &mesh.faces[i];
        if (f->vertex_count == 3) {
            glBegin(GL_TRIANGLES);
        } else {
            glBegin(GL_POLYGON);
        }

        for (int j = 0; j < f->vertex_count; j++) {
            int vid = f->vert_indices[j];
            Vertex *v = &mesh.vertices[vid];
            glVertex2f(v->x, v->y);
        }
        glEnd();
    }

    glColor3f(0.2f, 0.2f, 0.2f);
    for (int i = 0; i < mesh.face_count; i++) {
        Face *f = &mesh.faces[i];
        glBegin(GL_LINE_LOOP);
        for (int j = 0; j < f->vertex_count; j++) {
            int vid = f->vert_indices[j];
            Vertex *v = &mesh.vertices[vid];
            glVertex2f(v->x, v->y);
        }
        glEnd();
    }

    glutSwapBuffers();
}

// Ajusta viewport e projeção ortogonal
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = (float)w / (float)h;
    float size = 1.5;
    if (aspect >= 1.0) {
        glOrtho(-size * aspect, size * aspect, -size, size, -1.0, 1.0);
    } else {
        glOrtho(-size, size, -size / aspect, size / aspect, -1.0, 1.0);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Roda do mouse para zoom
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            isDragging = 1;
            lastMouseX = x;
            lastMouseY = y;
        } else {
            isDragging = 0;
        }
    }

    if (state == GLUT_DOWN) {
        if (button == 3) {
            zoom *= 1.1f;
        } else if (button == 4) {
            zoom /= 1.1f;
        }
        glutPostRedisplay();
    }
}

// Zoom com + ou - e ESC para sair
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case '+':
        case '=':
            zoom *= 1.1f;
            glutPostRedisplay();
            break;
        case '-':
        case '_':
            zoom /= 1.1f;
            glutPostRedisplay();
            break;
        case 27:
            exit(0);
    }
}


void motion(int x, int y) {
    if (isDragging) {
        int dx = x - lastMouseX;
        int dy = y - lastMouseY;

        int w = glutGet(GLUT_WINDOW_WIDTH);
        int h = glutGet(GLUT_WINDOW_HEIGHT);

        float scale = 2.0f / zoom / ((w > h) ? h : w);

        offsetX += dx * scale;
        offsetY -= dy * scale;

        lastMouseX = x;
        lastMouseY = y;

        glutPostRedisplay();
    }
}

void initOpenGL() {
    glClearColor(0.95, 0.95, 0.95, 1.0);  // Fundo claro
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s arquivo.off\n", argv[0]);
        return 1;
    }

    init_mesh(&mesh);
    if (!read_off(argv[1], &mesh)) {
        return 1;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Visualizador de Malha OFF - 2D");

    initOpenGL();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);


    glutMainLoop();

    free_mesh(&mesh);
    return 0;
}
