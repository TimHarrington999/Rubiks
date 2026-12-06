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

// Represents a single row (3 cubies) for a single face.
// Currently only used as a return value for the GetRow function.
typedef struct Row {
    int arr[3];
} Row;

// cube representation, essentially consists of 6 2D arrays and a face adjacency matrix
typedef struct cube {

    // define a ptr variable to hold ptrs to each of the 6 faces for easier use
    // oh baby a triple
    int ***faces;

    // define an adjacency matrix for easier computation later
    int adj[6][4]; // first idx defines face, second idx defines adjacent faces
    


    
} cube;

/* Main Cube Functions */
cube* CreateCube();
void FreeCube(cube* rubiks);
void PrintCube(cube* rubiks);

/* Main movement functions */
void CWRotate(cube* rubiks, int face);
void CCWRotate(cube* rubiks, int face);
void DoubleRotate(cube* rubiks, int face);

/* Helpers */
Row GetRow(cube* rubiks, int face, int side);
void SetRow(cube* rubiks, Row row, int face, int side);
int GetAdjFaceDirection(cube* rubiks, int mainFace, int otherFace);
char GetFaceChar(int face);

int main();
