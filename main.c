#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"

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
        printf("           \t[%c] [%c] [%c]\n",
            GetFaceChar(rubiks->faces[WHITE][i][0]),
            GetFaceChar(rubiks->faces[WHITE][i][1]),
            GetFaceChar(rubiks->faces[WHITE][i][2]));
    }
    printf("\n");

    // then print the remaining 4 sides except for the bottom, green, red, blue, orange
    for (int i = 0; i < 3; i++)
    {
        printf("[%c] [%c] [%c]\t[%c] [%c] [%c]\t[%c] [%c] [%c]\t[%c] [%c] [%c]\n", 
            GetFaceChar(rubiks->faces[GREEN][i][0]),
            GetFaceChar(rubiks->faces[GREEN][i][1]),
            GetFaceChar(rubiks->faces[GREEN][i][2]),

            GetFaceChar(rubiks->faces[RED][i][0]),
            GetFaceChar(rubiks->faces[RED][i][1]),
            GetFaceChar(rubiks->faces[RED][i][2]),

            GetFaceChar(rubiks->faces[BLUE][i][0]),
            GetFaceChar(rubiks->faces[BLUE][i][1]),
            GetFaceChar(rubiks->faces[BLUE][i][2]),

            GetFaceChar(rubiks->faces[ORANGE][i][0]),
            GetFaceChar(rubiks->faces[ORANGE][i][1]),
            GetFaceChar(rubiks->faces[ORANGE][i][2]));
    }
    printf("\n");

    // finally print the side on the bottom, yellow
    for (int i = 0; i < 3; i++)
    {
        printf("           \t[%c] [%c] [%c]\n",
            GetFaceChar(rubiks->faces[YELLOW][i][0]),
            GetFaceChar(rubiks->faces[YELLOW][i][1]),
            GetFaceChar(rubiks->faces[YELLOW][i][2]));
    }

}

// performs a simple clockwise rotation of the given face
void CWRotate(cube *rubiks, int face)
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

    // then we need to adjust the 4 neighboring faces to reflect the rotation
    int leftFace = rubiks->adj[face][LEFT];
    int rightFace = rubiks->adj[face][RIGHT];
    int upFace = rubiks->adj[face][UP];
    int downFace = rubiks->adj[face][DOWN];

    int DirFromLeftFace = GetAdjFaceDirection(rubiks, leftFace, face);
    int DirFromRightFace = GetAdjFaceDirection(rubiks, rightFace, face);
    int DirFromUpFace = GetAdjFaceDirection(rubiks, upFace, face);
    int DirFromDownFace = GetAdjFaceDirection(rubiks, downFace, face);

    // first, we'll copy over one of the left face adjacent row over to the temp row
    Row leftFaceRow = GetRow(rubiks, leftFace, DirFromLeftFace);
    
    // move the Down face adj row over to the left face adjacent row
    Row downFaceRow = GetRow(rubiks, downFace, DirFromDownFace);
    SetRow(rubiks, downFaceRow, leftFace, DirFromLeftFace);

    // move the Right face adj row over to the down face adjacent row
    Row rightFaceRow = GetRow(rubiks, rightFace, DirFromRightFace);
    SetRow(rubiks, rightFaceRow, downFace, DirFromDownFace);

    // move the Up face adj row over to the right face adjacent row
    Row upFaceRow = GetRow(rubiks, upFace, DirFromUpFace);
    SetRow(rubiks, upFaceRow, rightFace, DirFromRightFace);

    // finally move the left face row back into the top face adjacent row
    SetRow(rubiks, leftFaceRow, upFace, DirFromUpFace);
}

// performs a simple counter-clockwise rotation of the given face
void CCWRotate(cube *rubiks, int face)
{
    // mhuahahahaha
    CWRotate(rubiks, face);
    CWRotate(rubiks, face);
    CWRotate(rubiks, face);
}

// performs a double rotation of the given face, direction doesn't matter here
// for implementation purposes, we will just use two clockwise rotations
void DoubleRotate(cube *rubiks, int face)
{
    CWRotate(rubiks, face);
    CWRotate(rubiks, face);
}

// returns int array (via Row struct) representing three edge pieces on given side for the given face
// The order is from left to right as related to the center piece of that face
Row GetRow(cube* rubiks, int face, int side)
{
    Row retRow;

    switch (side)
    {
        case UP:
            memcpy(retRow.arr, rubiks->faces[face][0], 3 * sizeof(int));
            break;

        case DOWN:
            memcpy(retRow.arr, rubiks->faces[face][2], 3 * sizeof(int));
            break;

        case LEFT:
            for (int i = 2; i >= 0; i--)
            {
                memcpy(&retRow.arr[2-i], &rubiks->faces[face][i][0], sizeof(int));
            }
            break;

        case RIGHT:
            for (int i = 2; i >= 0; i--)
            {
                memcpy(&retRow.arr[2-i], &rubiks->faces[face][i][2], sizeof(int));
            }
            break;
    }

    return retRow;
}

// Takes a Row struct and writes it to the given face at given side.
// The order is from left to right as related to the center piece of that face
void SetRow(cube* rubiks, Row row, int face, int side)
{
    switch (side)
    {
        case UP:
            memcpy(rubiks->faces[face][0], row.arr, 3 * sizeof(int));
            break;

        case DOWN:
            memcpy(rubiks->faces[face][2], row.arr, 3 * sizeof(int));
            break;

        case LEFT:
            for (int i = 2; i >= 0; i--)
            {
                memcpy(&rubiks->faces[face][i][0], &row.arr[2-i], sizeof(int));
            }
            break;

        case RIGHT:
            for (int i = 2; i >= 0; i--)
            {
                memcpy(&rubiks->faces[face][i][2],&row.arr[2-i], sizeof(int));
            }
            break;
    }
}

// Takes the mainFace and determines which direction (up, left, right, down) that
// the otherFace is in relative to mainFace.
// Returns -1 if the otherFace is not adjacent to the mainFace at all
int GetAdjFaceDirection(cube* rubiks, int mainFace, int otherFace)
{
    int retVal = -1;
    for (int i = 0; i < 4; i++)
    {
        if (rubiks->adj[mainFace][i] == otherFace)
        {
            retVal = i;
            break;
        }
    }

    return retVal;
}

// Takes a int representing a colored face and returns the char for that color:
// WHITE    - W
// RED      - R
// BLUE     - B
// ORANGE   - O
// GREEN    - G
// YELLOW   - Y
char GetFaceChar(int face)
{
    switch (face)
    {
        case WHITE:
            return 'W';
        
        case RED:
            return 'R';

        case BLUE:
            return 'B';

        case ORANGE:
            return 'O';
        
        case GREEN:
            return 'G';

        case YELLOW:
            return 'Y';
    }

    return 'X'; // in case we get passed a garbage color value
}

int main(void)
{
    // create an unscrambled cube
    cube *rubiks = CreateCube();

    PrintCube(rubiks);

    CWRotate(rubiks, YELLOW);

    PrintCube(rubiks);

    CWRotate(rubiks, BLUE);

    PrintCube(rubiks);

    FreeCube(rubiks);
}