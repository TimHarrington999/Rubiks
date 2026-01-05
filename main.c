#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* #define RED 0
#define WHITE 1
#define BLUE 2
#define YELLOW 3
#define GREEN 4
#define ORANGE 5 */

#define WHITE 0
#define RED 1
#define BLUE 2
#define ORANGE 3
#define GREEN 4
#define YELLOW 5

#define DOWN 0
#define RIGHT 1
#define UP 2
#define LEFT 3

#define TRUE 0
#define FALSE 1

// cube representation, essentially consists of 6 2D arrays and a face adjacency matrix
typedef struct cube {

    // define a ptr variable to hold ptrs to each of the 6 faces for easier use
    // oh baby a triple
    int ***faces;

    // define an adjacency matrix for easier computation later
    int adj[6][4]; // first idx defines face, second idx defines adjacent faces
    // 0 - down
    // 1 - right
    // 2 - up
    // 3 - left
    
} cube;

// this method creates a new unscrambled cube
// returns NULL on failure, cube on success
cube *CreateCube(void)
{
    // allocate memory for the cube object
    cube *rubiks = malloc(sizeof(cube));
    if (rubiks == NULL)
    {
        return NULL;
    }

    // allocate memory for the faces variable
    rubiks->faces = malloc(sizeof(int ***) * 6);
    if (rubiks->faces == NULL)
    {
        return NULL;
    }

    // allocate memory for each face in particular, starting with rows
    for (int i = 0; i < 6; i++)
    {
        rubiks->faces[i] = malloc(sizeof(int **) * 3);
        if (rubiks->faces[i] == NULL)
        {
            return NULL;
        }

        // next we'll allocate memory for each row of each face
        for (int j = 0; j < 3; j++)
        {
            rubiks->faces[i][j] = malloc(sizeof(int *) * 3);
            if (rubiks->faces[i][j] == NULL)
            {
                return NULL;
            }

            // set the pieces for each face to its own color
            for (int k = 0; k < 3; k++)
            {
                rubiks->faces[i][j][k] = i;
            }
        }
    }

    // Faces opposite to each other:
    // Red - Orange
    // White - Yellow
    // Blue - Green

    // these orders are specific so we can correctly rotate
    rubiks->adj[WHITE][DOWN] = RED;
    rubiks->adj[WHITE][RIGHT] = BLUE;
    rubiks->adj[WHITE][UP] = ORANGE;
    rubiks->adj[WHITE][LEFT] = GREEN;

    rubiks->adj[RED][DOWN] = YELLOW;
    rubiks->adj[RED][RIGHT] = BLUE;
    rubiks->adj[RED][UP] = WHITE;
    rubiks->adj[RED][LEFT] = GREEN;

    rubiks->adj[BLUE][DOWN] = YELLOW;
    rubiks->adj[BLUE][RIGHT] = ORANGE;
    rubiks->adj[BLUE][UP] = WHITE;
    rubiks->adj[BLUE][LEFT] = RED;

    rubiks->adj[ORANGE][DOWN] = YELLOW;
    rubiks->adj[ORANGE][RIGHT] = GREEN;
    rubiks->adj[ORANGE][UP] = WHITE;
    rubiks->adj[ORANGE][LEFT] = BLUE;

    rubiks->adj[GREEN][DOWN] = YELLOW;
    rubiks->adj[GREEN][RIGHT] = RED;
    rubiks->adj[GREEN][UP] = WHITE;
    rubiks->adj[GREEN][LEFT] = ORANGE;

    rubiks->adj[YELLOW][DOWN] = ORANGE;
    rubiks->adj[YELLOW][RIGHT] = BLUE;
    rubiks->adj[YELLOW][UP] = RED;
    rubiks->adj[YELLOW][LEFT] = GREEN;

    return rubiks;
    
}

// frees all memory associated with a cube
void FreeCube(cube *rubiks)
{
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            free(rubiks->faces[i][j]);
        }

        free(rubiks->faces[i]);
    }

    free(rubiks->faces);
    free(rubiks);
}

// prints the current cube configuration to the terminal
void PrintCube(cube *rubiks)
{
    // print the key that maps integers to cube colors
    printf("0 - White\n1 - Red\n2 - Blue\n3 - Orange\n4 - Green\n5 - Yellow\n\n");

    // first print the top face, this will be white
    for (int i = 0; i < 3; i++)
    {
        printf("           \t[%d] [%d] [%d]\n", rubiks->faces[WHITE][i][0], rubiks->faces[WHITE][i][1], rubiks->faces[WHITE][i][2]);
    }
    printf("\n");

    // then print the remaining 4 sides except for the bottom, green, red, blue, orange
    for (int i = 0; i < 3; i++)
    {
        printf("[%d] [%d] [%d]\t[%d] [%d] [%d]\t[%d] [%d] [%d]\t[%d] [%d] [%d]\n", 
            rubiks->faces[GREEN][i][0], rubiks->faces[GREEN][i][1], rubiks->faces[GREEN][i][2],
            rubiks->faces[RED][i][0], rubiks->faces[RED][i][1], rubiks->faces[RED][i][2],
            rubiks->faces[BLUE][i][0], rubiks->faces[BLUE][i][1], rubiks->faces[BLUE][i][2],
            rubiks->faces[ORANGE][i][0], rubiks->faces[ORANGE][i][1], rubiks->faces[ORANGE][i][2]);
    }
    printf("\n");

    // finally print the side on the bottom, yellow
    for (int i = 0; i < 3; i++)
    {
        printf("           \t[%d] [%d] [%d]\n", rubiks->faces[YELLOW][i][0], rubiks->faces[YELLOW][i][1], rubiks->faces[YELLOW][i][2]);
    }

}

// performs a simple clockwise rotation of the given face
int CWRotate(cube *rubiks, int face)
{
    // first we need to rotate clockwise the positions of the blocks on the given face
    // Top-Down Example
    // [2] [3] [1]       [0] [1] [2]
    // [1] [5] [1]  -->  [0] [5] [3]
    // [0] [0] [2]       [2] [1] [1]

    // this approach is a little inefficient, but it works for now
    int new_face[3][3];

    // copy the colors on the rotated face onto a temp face in their properly shifted locations
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            new_face[i][j] = rubiks->faces[face][2-j][i];
        }
    }

    // then re-copy the temp face back to the original face variable to save the changes
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            rubiks->faces[face][i][j] = new_face[i][j];
        }
    }

    // then we need to adjust the 4 neighboring faces to reflect the rotation, this is the tricky part

    // first, we'll copy over one of the face adjacent row over to the temp row
    int temp_row[3];
    
    


}

// performs a simple counter-clockwise rotation of the given face
int CCWRotate(cube *rubiks, int face)
{
    // mhuahahahaha
    CWRotate(rubiks, face);
    CWRotate(rubiks, face);
    CWRotate(rubiks, face);
}

// performs a double rotation of the given face, direction doesn't matter here
// for implementation purposes, we will just use two clockwise rotations
int DoubleRotate(cube *rubiks, int face)
{
    CWRotate(rubiks, face);
    CWRotate(rubiks, face);
}

int main(void)
{
    // create an unscrambled cube
    cube *rubiks = CreateCube();

    PrintCube(rubiks);

    CWRotate(rubiks, WHITE);

    PrintCube(rubiks);

    FreeCube(rubiks);
}