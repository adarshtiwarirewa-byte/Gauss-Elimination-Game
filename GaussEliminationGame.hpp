#include<iostream>
#include<ctime>
#include<cstdlib>
#include<cmath>
#include<fstream>


struct Matrix
{
    
    double* a ;  
};



// **************** This function is for determinant **************************
void Minor(double *A, double *M,int p,int q,int n)
{

    unsigned int s=0;

    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)
        {
            if(i!=p && j!=q)
            {
                M[s++]=A[i*n+j];
            }
        }
    }

    return;
}

double Det(double *A,int n)
{
    double D=0;
    if(n==1)        D = A[0];
    else if(n==2)   D = A[0]*A[3]-A[1]*A[2];
    else
{
        double *Min;
        Min = new double[(n-1)*(n-1)];

        double sign = 1;
        for(int i=0;i<n;i++)
        {
            Minor(A,Min,0,i,n);
            D += sign*A[i]*Det(Min,n-1);
            sign=-sign;
        }
        delete[] Min;
    }
    return D;
}
//*******************************************************************



class MatrixGame
{
    private :
    Matrix M;                     // This is a data member of the Class Matrix Game but also an object of Matrix which stores size and the matrix

    unsigned int moves;


    public:
    int order ;
    MatrixGame(int size) {             // Constructor which initilizes the size of the pointer in the object M;
        M.a = new double [size*size];      // ptr size allocation(dynamically)
        moves = size*size +2;                 // atmost n^2 moves are required
        order = size;
    }

   
    void initialize()                                // Initialize a given order matrix with random numbers
    {
        srand(static_cast<unsigned>(time(0)));
        for(int i=0;i<order;i++)
        {
            for(int j=0;j<order;j++)
            {
                
                *(M.a + i*order +j) = (rand() % 10)*1.0;
            }
        }

        return;
    }

    void display()        // To display the current matrix
    {
        for(int i=0;i<order;i++)
        {
            std::cout<<"[  ";
            for(int j=0;j<order;j++)
            {
                if(*(M.a + i*order +j)==-0)     *(M.a + i*order +j) = 0;
                std::cout<<*(M.a + i*order +j)<<"   ";
            }
            std::cout<<"] \n";
        }
        std::cout<<"\n";

        return;
    }

    void swapRows(int r1,int r2)    // To swap rows in the matrix
    {
        for(int j=0;j<order;j++)
        {
            std::swap(*(M.a +(r1-1)*order +j) , *(M.a + (r2-1)*order +j));
        }

        return;
    }


    void swapCols(int c1,int c2)    // To swap columns in the matrix
    {
        for(int j=0;j<order;j++)
        {
            std::swap(*(M.a +j*order +c1-1) , *(M.a + j*order +c2-1));
        }

        return;
    }

    // Function to round a double to 'n' decimal places
    double roundToNDecimals(double value)
    {
        double factor = pow(10.0, 3);  // 10^3
        return round(value * factor) / factor;
    }

    void scaleRow(int r , double k)      // To scale the asked row by constant 
    {
        for(int j=0;j<order;j++)
        {
            *(M.a +(r-1)*order +j) = roundToNDecimals(*(M.a +(r-1)*order +j)*k) ;
        }

        return;
    }


    void scaleCol(int c , double k)      // To scale the asked column by constant 
    {
        for(int j=0;j<order;j++)
        {
            *(M.a +j*order +c-1) = roundToNDecimals(*(M.a +j*order +c-1)*k);
        }
        return;
    }


    void addRows(int r1, int r2, double k)     // To add rows into a row
    {
        for(int j=0;j<order;j++)
        {
            *(M.a +(r1-1)*order +j) = roundToNDecimals( *(M.a +(r1-1)*order +j) + *(M.a +(r2-1)*order +j) * k ) ;
        }
        return;
    }


    void addCols(int c1, int c2, double k)     // To add cols into a col
    {
        for(int j=0;j<order;j++)
        {
            *(M.a +j*order +c1-1) = roundToNDecimals( *(M.a +j*order +c1-1) + *(M.a + j*order +c2-1) * k )  ;
        }

        return;
    }

    bool isIdentity()       // To check if current matrix is Identity or not
    {
        for(int i=0;i<order;i++)
        {
            for(int j=0;j<order;j++)
            {
                if(i==j)
                {
                    if(*(M.a + i*order +j) != 1)    return false;
                }
                else 
                {
                    if(*(M.a + i*order +j) != 0 || *(M.a + i*order +j) != -0)    return false;
                }

            }
        }
        return true;
    }


    bool play(int count)       // continue the game or win or gameover
    {
        bool choice;
        if(isIdentity())    
        {
            std::cout<<"Congratulations! You won. ";
            return 1;
        }
        else if (count > moves)       
        {
            std::cout<<"Game Over ! You are out of moves.";//*out of moves )
            return 1;
        }
        else     std::cout<<"\n"<<moves-count+1<<" moves left !..\n\n";

        return 0;
    }


    // ................................................................................//
    // Added some extra features to the game !


    double Determinant()                           // Display the Determinant of the current matrix
    {
        double ans = Det(M.a,order);
        return ans;
    }
    
    

    bool Quit()                         // confirms whether really wanted to quit or not
    {
        int quit;
        std::cout<<"Do you want to quit ? \t 1.Yes\t0.No\n\n  >";
        std::cin>>quit;
        
        while(quit!=0 && quit!= 1)
        {
            std::cout<<"Invalid Input! Please Re-enter ..:  ";
            std::cin>>quit;
        }
        if(quit) return true;
        else   return false;   
    }

    
    void Manage_LeaderBoard(std::string &name,unsigned int count)      // To update player details
    {
        std::ofstream data ;
        data.open("Leader Board.txt" , std::ios::app);     // jopens file in append mode  Why Needed?   To not to overwrite the file again 

        data<<"Player Name : "<<name<<"\t\t";
        if(isIdentity()) data<<"Won! in ("<<order<<"x"<<order<<")\t\t"<<"Moves taken : "<<count<<"\n";

        data.close();

        return ;
    }

    void Show_Leaderboard()              // Function to show leaderboard
    {
        std::string read;
        std::ifstream data;
        data.open("Leader Board.txt");

        while(std::getline(data,read))
        {
            std::cout<<"|  "<<read<<"  |\n\n";
        }
        data.close();

        return ;
    }
};