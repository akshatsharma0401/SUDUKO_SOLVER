#include <stdio.h>

int puzzle[9][9]={                           
    {3,0,0,0,2,0,0,7,0},
    {9,0,0,5,0,0,0,1,4},
    {0,1,6,3,7,0,0,0,8},
    {2,0,0,8,0,0,0,0,1},
    {5,0,0,0,4,1,8,0,0},                           // 0 represents empty cells
    {0,8,9,0,0,0,0,5,0},              
    {0,0,5,0,1,0,2,8,0},
    {0,4,0,0,0,6,0,9,3},
    {7,3,1,0,8,2,0,0,0},
};

void print_puzzle(int puzzle[9][9]);     //prints the puzzle
int valid_move(int puzzle[9][9], int row,int col,int val);  //makes a move if valid
int solve_puzzle(int puzzle[9][9], int row,int col); //solves the puzzle using recursion and backtracking

int main()
{
    printf("\n\t Welcome to SUDOKU SOLVER!!!");
    printf("\nOriginal Puzzle:");
    print_puzzle(puzzle);

    if(solve_puzzle(puzzle,0,0))   // starting from first cell
    {
        printf("\nThe puzzle is solved:");
        print_puzzle(puzzle);
    }
    else
    {
        printf("\nNo solution exists for the given puzzle.");
    }

    return 0;
}


int solve_puzzle(int puzzle[9][9], int row,int col) 
{
  
    if(col==9)
    
    { 
        if(row==8)
        {
            return 1;                    //puzzle solved
        }
        row++;
        col=0;
    }
  if(puzzle[row][col]>0)             //checking if it is prefilled
  {
    return solve_puzzle(puzzle, row, col+1);
  }

  for(int i=1;i<=9;i++)            //if not prefilled, check for valid move
  {
    if(valid_move(puzzle,row,col,i))       //if valid for that position
    {
        puzzle[row][col]=i;                //place the value(just for now)
        if(solve_puzzle(puzzle,row,col+1)) //recursively call for next position
        {
            return 1;
        }
        puzzle[row][col]=0;            //else
    }
  }
  return 0; 
}

int valid_move(int puzzle[9][9], int row,int col,int val)
{
    for(int i=0;i<9;i++)                              //valid row check
    {
        if(puzzle[row][i]==val)
        {
            return 0;
        }
    }

    for(int i=0;i<9;i++)                            //valid column check
    {
        if(puzzle[i][col]==val)
        {
            return 0;
        }
    }

    int r= row- row%3;
    int c=col-col%3;

    for(int i=0;i<3;i++)                      //valid 3x3 grid check
    {
        for(int j=0;j<3;j++)
        {
            if(puzzle[i+r][j+c]==val)   
            {
                return 0;
            }
        }
    }
    return 1;
}
void print_puzzle(int puzzle[9][9])
{
    printf("\n+-------+-------+-------+\n");   // top border
    
    for(int row=0;row<9;row++)
    {
        if(row%3==0 && row!=0)
        {
            printf("|-------+-------+-------|\n");  //horizontal separator
        }
        printf("|");
        
        for(int col=0;col<9;col++)   // columns
        {
            if(col%3==0 && col!=0)
            {
                printf("|");
            }
        
            if(puzzle[row][col]!=0)
            {
                printf(" %d", puzzle[row][col]);    // print value
            }
            else
            {
                printf("  ");
            }
            
            if((col+1)%3==0)
            {
                printf(" ");
            }
        }
        printf("|\n");
    }
    printf("+-------+-------+-------+\n");  // bottom border
}
                               

                                 //End of suduko.c                         










                                 
