#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mesh.h"

void init_mesh(Mesh *m) {
    m->vertices = NULL;
    m->faces = NULL;
    m->vertex_count = 0;
    m->face_count = 0;
}

void vertex_add_face(Vertex *v, int face_id) {
    if (v->face_count == v->face_capacity) {
        int new_cap = v->face_capacity == 0 ? 4 : v->face_capacity * 2;
        v->faces = realloc(v->faces, new_cap * sizeof(int));
        v->face_capacity = new_cap;
    }
    v->faces[v->face_count++] = face_id;
}

int read_off(const char *filename, Mesh *mesh) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror("Erro ao abrir arquivo");
        return 0;
    }

    char header[4];
    if (fscanf(f, "%3s", header) != 1 || strcmp(header, "OFF") != 0) {
        fprintf(stderr, "Arquivo não é OFF válido\n");
        fclose(f);
        return 0;
    }

    int nV, nF, nE;
    fscanf(f, "%d %d %d", &nV, &nF, &nE);

    // Alocar vértices
    mesh->vertex_count = nV;
    mesh->vertices = malloc(nV * sizeof(Vertex));
    for (int i = 0; i < nV; i++) {
        Vertex *v = &mesh->vertices[i];
        v->id = i;
        v->face_count = v->face_capacity = 0;
        v->faces = NULL;
        fscanf(f, "%f %f %f", &v->x, &v->y, &v->z);
    }

    // Alocar faces
    mesh->face_count = nF;
    mesh->faces = malloc(nF * sizeof(Face));
    for (int i = 0; i < nF; i++) {
        Face *face = &mesh->faces[i];
        face->id = i;
        int cnt;
        fscanf(f, "%d", &cnt);
        face->vertex_count = cnt;
        face->vert_indices = malloc(cnt * sizeof(int));
        for (int j = 0; j < cnt; j++) {
            int vid;
            fscanf(f, "%d", &vid);
            face->vert_indices[j] = vid;
        }
        // Atualizar adjacência vértice-face
        for (int j = 0; j < cnt; j++) {
            int vid = face->vert_indices[j];
            vertex_add_face(&mesh->vertices[vid], i);
        }
    }

    fclose(f);
    return 1;
}

void free_mesh(Mesh *m) {
    for (int i = 0; i < m->vertex_count; i++) {
        free(m->vertices[i].faces);
    }
    free(m->vertices);

    for (int i = 0; i < m->face_count; i++) {
        free(m->faces[i].vert_indices);
    }
    free(m->faces);
}
