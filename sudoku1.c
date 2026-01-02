#include <stdio.h>

int main()
{
  int sudoku[9][9];
  int old_sudoku[9][9] ;
  int x , y ;
  printf("===ENTER THE SUDOKU NUMBER===\n");
  printf("=use 0 for empty cells=\n");
  for ( x = 0; x < 9; x++)
  {
    for ( y = 0; y < 9; y++)
    {
      scanf("%d", &sudoku[x][y]);
      old_sudoku[x][y] = sudoku[x][y];
    }
    
  }
    int fixed[81] = {0};
    int box[3][3][10] = {0};

    // Mark fixed cells and initialize box
    for (int j = 0; j < 81; j++)
    {
        int r = j / 9;
        int c = j % 9;
        if (sudoku[r][c] != 0)
        {
            fixed[j] = 1;
            box[r/3][c/3][sudoku[r][c]] = 1;
        }
    }

    int pos = 0;
    while (pos >= 0 && pos < 81)
    {
        int r = pos / 9;
        int c = pos % 9;

        if (fixed[pos])
        {
            pos++;
            continue;
        }

        int current_val = sudoku[r][c];
        int found = 0;

        for (int val = current_val + 1; val <= 9; val++)
        {
            int ok = 1;

            // Check row and column
            for (int i = 0; i < 9; i++)
            {
                if (sudoku[r][i] == val || sudoku[i][c] == val)
                {
                    ok = 0;
                    break;
                }
            }

            // Check 3x3 box
            if (ok && box[r/3][c/3][val])
            {
                ok = 0;
            }

            if (ok)
            {
                if (current_val != 0)
                {
                    box[r/3][c/3][current_val] = 0;
                }
                sudoku[r][c] = val;
                box[r/3][c/3][val] = 1;
                found = 1;
                break;
            }
        }

        if (found)
        {
            pos++;
        }
        else
        {
            // Backtrack
            if (current_val != 0)
            {
                box[r/3][c/3][current_val] = 0;
                sudoku[r][c] = 0;
            }
            pos--;
            // Skip fixed cells while backtracking
            while (pos >= 0 && fixed[pos])
            {
                pos--;
            }
        }
    }

      printf("==Sudoku Grid:==\n"); 
  for(int i=0; i<9; i++){
       if (i % 3 == 0 && i != 0)
          printf("------+-------+------\n");
  for(int j=0; j<9; j++){
        if (j % 3 == 0 && j != 0){
          printf("| ");
          printf("%d ", old_sudoku[i][j]); }
        }
          printf("\n"); 
      }

    // Output the solution
    printf("==solved sudoku==");
  for (int r = 0; r < 9; r++){
       if (r % 3 == 0 && r != 0)
         printf("------+-------+------\n");
  for (int c = 0; c < 9; c++){
        if (c % 3 == 0 && c != 0){
          printf("| ");
          printf("%d ", sudoku[r][c]);}
        }
          printf("\n");
    }

    return 0;
}