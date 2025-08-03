#ifndef MESH_H
#define MESH_H


typedef struct {
    int id;
    float x, y, z;
    int *faces;
    int face_count;
    int face_capacity;
} Vertex;

typedef struct {
    int id;
    int vertex_count;
    int *vert_indices;
} Face;

typedef struct {
    Vertex *vertices;
    int vertex_count;
    Face *faces;
    int face_count;
} Mesh;

void init_mesh(Mesh *m);
void free_mesh(Mesh *m);
int read_off(const char *filename, Mesh *mesh);

#endif
