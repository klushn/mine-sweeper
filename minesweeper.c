#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

//global variables
struct cell{
    int position;
    int adjCount;
    int mined; //boolean
    int covered; //boolean
    int flagged; //boolean
};
typedef struct cell cell;

cell **board; // 2d dynamic array
int rows;
int cols;
int mines;

int neighborCount = 8;
int rowNeighbors[] = {-1,-1,+0,+1,+1,+1,+0,-1};
int colNeighbors[] = {+0,+1,+1,+1,+0,-1,-1,-1};

int devView = 0;

int get_random(int range) {//generates rand int 0-range-1 inclusive
return ((int)floor((float)range*rand()/RAND_MAX))%range;
}

init_cell(cell *c, int p) {
    c->position = p; // each cell knows its pos in board
    c->mined = 0; // mined initially false
    c->adjCount = 0; // adjcount initially 0
    c->covered = 0; // covered initially false
    c->flagged = 0; // flagged initially false
}

void adj_count(){
    int mineCount;
    for (int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            mineCount = 0;
            for (int d=0; d<neighborCount; d++) {
                int rn = i + rowNeighbors[d]; // row for direction d
                int cn = j + colNeighbors[d]; // col for direction d
                if (0 <= rn && rn < rows && 0 <= cn && cn < cols){
                    if (board[rn][cn].mined == 1){
                        mineCount++;
                    }
                }
            }
            board[i][j].adjCount = mineCount;
        }
    }
}

void command_new(){
    board = (cell **) malloc(sizeof(cell *)*rows);
    for (int i=0; i<rows; i++){
        board[i] = (cell *) malloc(sizeof(cell) * cols);
    }

    for (int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            //init_cell(board[i][j],i*cols+j)
            board[i][j].position = i*cols+j;
            //printf("Adjacency Count: %d", board[i][j].adjCount);
            board[i][j].mined = 0;
            board[i][j].covered = 1;
            board[i][j].flagged = 0;
        }
    }

    //place mines
    for(int m = 0; m<mines; m++){
        int r = get_random(rows);
        int c = get_random(cols);
        //loops until spot found without mine
        while(board[r][c].mined==1){
            r = get_random(rows);
            c = get_random(cols); 
        }
        board[r][c].mined = 1;
    }
    //set adjacency count
    adj_count();
}

void uncover_recursive(int r, int c){ // r=row, c=col for cell d
    board[r][c].covered = 0; // uncover cell d at board[r][c]
    if (board[r][c].adjCount == 0){ // only do recursion if d.adjcount 0
        for (int d=0; d<neighborCount; d++) {
            int rn = r + rowNeighbors[d]; // row for direction d
            int cn = c + colNeighbors[d]; 
            if (0 <= rn && rn < rows && 0 <= cn && cn < cols){ // check that n exists
                if (board[rn][cn].covered==1){ // and n.covered 1
                    uncover_recursive(rn, cn); // nr=row, nc=col for n
                }
            }
        }
    }
}

int command_uncover(int r, int c){
    r--;
    c--;
    if (!(0 <= r && r < rows && 0 <= c && c < cols)){
        printf("Invalid row/col.");
        return 1;
    }
    if (board[r][c].mined==0){
        if (board[r][c].adjCount==0){
            uncover_recursive(r,c);
        }
        else if (board[r][c].adjCount>0){
            board[r][c].covered=0;
            return 1;
        }
    }
    else{
        return 0;
    }
}


void display_cell(cell *c){//displays covered & uncovered cells
    if (c->flagged) printf("%2s", "P");
    else if (c->covered&&devView==0) printf("%2s", "/");
    else if (c->mined) printf("%2s", "*");
    else if (c->adjCount>0) printf("%2d",c->adjCount);
    else printf("%2s", ".");
}

void command_show(){
    int spaces;
    int count = 1;
    printf("   ");
    spaces = rows/10;

    while(spaces>0){
        printf(" ");
        spaces--;
    }

    for(int k=1;k<cols+1;k++){
        printf("%d ",k);
    }
    printf("\n");
    for (int i=0; i<rows; i++){
        printf("\n%d ", count);
        spaces = 10*(rows/10);
        if (rows>9&&count<spaces){
            spaces = rows/10;
            while(spaces>0){
                printf(" ");
                spaces--;
            }
        }
        count++;
        for(int j=0; j<cols; j++){
            display_cell(&board[i][j]);
        }
    }
    printf("\n");
}

void command_flag(int x, int y){
    x--;
    y--;
    if(board[x][y].flagged==0){
        board[x][y].flagged = 1;
    }
    else{
        printf("Already flagged...\n\n");
    }
}
void command_unflag(int x, int y){
    x--;
    y--;
    if(board[x][y].flagged==1){
        board[x][y].flagged = 0;
        printf("Unflagged...\n\n");
    }
    else{
        printf("Not flagged...\n\n");// already unflagged
    }
}

int check_win(){
     for (int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            if (board[i][j].mined==1 && board[i][j].flagged==0){// checks if mine unflagged
                return 0;
            }
            else if (board[i][j].mined==0 && board[i][j].covered==1){// checks if nonmine covered
                return 0;
            }
        }
     }
     return 1;// victory
}

# define MAXCHARLENGTH 80
# define MAXTOKENS 20

int runGame(){//runs game
    //input processing
    char line[MAXCHARLENGTH];
    char lineCopy[MAXCHARLENGTH];
    char tokens[MAXTOKENS][MAXCHARLENGTH];
    char *tok;
    int tokenCount;

    int winning = 1;

    //game loop
    while(winning){
        //get input
        printf(">> ");
        fgets(line,100,stdin);
        line[strlen(line)-1] = '\0';

        //break into tokens 
        strcpy(lineCopy,line);
        tok =  strtok(lineCopy, " ");

        tokenCount = 0;
        while (tok!=NULL){
            //printf("current token = %s\n", tok);
            strcpy(tokens[tokenCount], tok);
            tok = strtok(NULL, " ");
            
            tokenCount++;
        }
        //printf("total tokens = %d\n", tokenCount);

        //printf("name command = %s\n", tokens[0]);

        //command logic
        if (strcmp(tokens[0],"quit")==0) return 2;
        else if (strcmp(tokens[0],"show")==0){
            //printf("Show Board Command\n");
            printf("\n");
            command_show();
        }
        else if (strcmp(tokens[0],"new")==0){
            //printf("New Board Command\n");
            printf("\n");
            devView = 0;
            rows = atoi(tokens[1]);
            cols = atoi(tokens[2]);
            mines = atoi(tokens[3]);
            command_new();
        }
        else if (strcmp(tokens[0],"flag")==0){
            //printf("Flag Board Command\n");
            printf("\n");
            int x = atoi(tokens[1]);
            int y = atoi(tokens[2]);
            command_flag(x,y);
            if(check_win()) return 1;
        }
        else if (strcmp(tokens[0],"unflag")==0){
            //printf("Unflag Board Command\n");
            printf("\n");
            int x = atoi(tokens[1]);
            int y = atoi(tokens[2]);
            command_unflag(x,y);
        }
        else if (strcmp(tokens[0],"devView")==0){
            //printf("DevView Board Command\n");
            printf("\n");
            if (devView==1) devView = 0;
            else devView = 1;
        }
        else if (strcmp(tokens[0],"uncover")==0){
            //printf("Uncover Board Command\n");
            printf("\n");
            int x = atoi(tokens[1]);
            int y = atoi(tokens[2]);
            winning = command_uncover(x,y);
            if(check_win()) return 1;
        }
        else if (strcmp(tokens[0],"help")==0){
            //printf("Help Board Command\n");
            printf("quit         - exit game\n");
            printf("new _ _ _    - new board\n");
            printf("show         - show board\n");
            printf("flag _ _     - flag cell\n");
            printf("unflag _ _   - unflag cell\n");
            printf("devView      - toggles developer view\n");
            printf("uncover _ _  - uncovers cell\n");
            printf("help         - displays commands\n");
        }
    }
    devView = 1;//reveals board for player upon game conclusion
    return winning;

}

int main(void){//main function
    while(1){
        srand(time(0));//sets seed
        int result = runGame();
        if (result==1){
            printf("\nYou win!\n\n");
            command_show();
        }
        else if (result==0){
            printf("\nYou lose!\n\n");
            command_show();
        }
        else if (result==2)return 0;//quit game
        //reset board temporally
        devView = 0;
        rows = 5;
        cols = 10;
        mines = 10;
        command_new();
        
    }
    return 0;
}