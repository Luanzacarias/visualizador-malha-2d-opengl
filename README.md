# Visualizador de Malha OFF (OpenGL + GLUT)

Este projeto é um visualizador simples de malhas 2D/3D representadas no formato `.OFF`, com visualização interativa utilizando OpenGL e a biblioteca GLUT. Projeto desenvolvido durante a matéria de Computação Gráfica do curso de Bacharelado em Ciência da Computação na Universidade Federal do Agreste de Pernambuco(UFAPE).

## 📁 Estrutura

```
.
├── main.c          # Interface com OpenGL, exibição e controles
├── mesh.c          # Lê e representa arquivos OFF
├── mesh.h          # Definições de estruturas e funções da malha
├── exemplo.off     # Exemplo de arquivo OFF (adicione o seu aqui)
└── README.md       # Instruções e documentação
```

---

## ⚙️ Requisitos

- GCC
- OpenGL
- GLUT (recomendado: [FreeGLUT](http://freeglut.sourceforge.net/))

### Linux (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install build-essential freeglut3-dev
```

### Windows

Recomenda-se usar o [MSYS2](https://www.msys2.org/) ou o [MinGW-w64](http://mingw-w64.org/) com FreeGLUT instalado.

---

## 🛠️ Compilação

No terminal, execute:

```bash
gcc -o viewer main.c mesh.c -lGL -lGLU -lglut
```

Se estiver no Windows com MinGW, adapte para:

```bash
gcc -o viewer.exe main.c mesh.c -lfreeglut -lopengl32 -lglu32
```

---

## ▶️ Execução

Após compilar, execute passando o caminho do arquivo OFF:

```bash
./viewer exemplo.off
```

---

## 🎮 Controles

| Ação                      | Entrada                     |
|---------------------------|-----------------------------|
| Zoom in                  | Scroll do mouse ↑ ou `+`    |
| Zoom out                 | Scroll do mouse ↓ ou `-`    |
| Arrastar a malha (pan)   | Botão esquerdo + arrastar   |
| Sair do programa         | Tecla `ESC`                 |

---

## 📄 Formato OFF (Object File Format)

Um arquivo `.OFF` básico possui:

```
OFF
<Número_de_vértices> <Número_de_faces> 0
x0 y0 z0
x1 y1 z1
...
f0 v0 v1 v2 ...
...
```

---

## 💡 Dicas

- Use malhas normalizadas próximas à origem para melhor visualização.
- Este visualizador funciona para malhas **2D** (XY).

