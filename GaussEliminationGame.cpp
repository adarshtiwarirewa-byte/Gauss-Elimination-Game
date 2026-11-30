#include<iostream>
#include<string>
#include<cmath>
#include<stdexcept>
#include<iomanip>
#include"GaussEliminationGame.hpp"
#include<fstream>



// Using this function to manage the input of the scalar which we use to scale row/column or add row/column  :        I have taken input as string which will give ease to player to directly input fraction or double value whichever he wants   ;    This function converts string input to number
double scalar(std::string &scal)
{
    double num{0.0}, deno{0.0}, ans{0.0};
    int index{0};
    bool shift{false}, negative{false};
    int note_index{-1};
    int decimal_digits{0};

    // Handle negative sign
    if (!scal.empty() && scal[0] == '-') {
        negative = true;
        index++;
    }

    // Parse characters
    while (index < scal.size()) {
        char c = scal[index];

        if (c == '/' || c == '.') {
            shift = true;
            note_index = index;
            index++;
            continue;
        }

        if (!isdigit(c)) {
            index++;
            continue; // ignore non-numeric characters
        }

        if (!shift) {
            num = num * 10 + (c - '0');
        } 
        else {
            deno = deno * 10 + (c - '0');
            decimal_digits++;
        }

        index++;
    }

    // Compute answer
    if (note_index == -1) {
        ans = num;
    }
    else if (scal[note_index] == '.') {
        // adjust decimal value based on number of digits
        ans = num + deno / std::pow(10.0, decimal_digits);
    }
    else { // fraction
        if (deno == 0.0) throw std::invalid_argument("Division by zero");
        ans = num / deno;
    }

    if (negative) ans *= -1.0;

    return ans;
}

// --------------------------------""-----------------""----------------------//



int main()
{
    std::string name;

    std::cout<<"\n\nWelcome to the Matrix Puzzle Game ! \n\n\n";

    std::cout<<"Please enter your name : ";
    std::cin>>name;
    std::cout<<"\n\nIn which order square matrix you want to play ?  \n Please enter your choice : ";
    
    unsigned int n;             // Stores the order of the matrix
    
    if(!(std::cin>>n))       // If player accidently inputs char then it will stop the code unless it will run an infinte loop
    {
        std::cout<<"Invalid Input!";
        return 0;
    }  

    while(n<=1)       //  Minimum size of the matrix for the game is 2x2
    {
        std::cout<<"Invalid Input! Please re-enter : ";
        std::cin>>n;
    }


    MatrixGame A(n);
    std::cout<<"\nInitial Matrix : \n\n";

    A.initialize();             // Initialise the matrix with the user's choosed order
    A.display();                // Displays the matrix

    unsigned int choice{},r1{},r2{},c1{},c2{};
    std::string scal;
    bool win_lose_play = 0;         

    
    std::cout<<"You have "<<n*n+2<<" moves to win the game !\n\n";
    std::cout<<"Choose an operation : \n\n";
    std::cout<<"1. Swap Rows \t\t4. Swap Columns \n2. Scale Row \t\t5. Scale Columns \n3. Add Rows \t\t6. Add Columns \n7. Show Determinant \n\nOR \n\"8. Not Invertible Matrix\" \t\t9.Quit \n\n >";
    std::cin>>choice;

    unsigned int count{1}; 
    bool quit = 0;
    bool stop = false;

    while(!win_lose_play)               // If not won or lose or out of moves then play...
    {

        switch (choice)
        {
            case 1:                          // Swap Rows 
            std::cout<<"Enter the rows (one by one) : ";
            std::cin>>r1>>r2;      
            while(r1>n || r2>n || r1<=0 || r2<=0) 
            {
                std::cout<<"Invalid Input ! Please Re-enter(all) : ";
                std::cin>>r1>>r2;
            } 
            

            A.swapRows(r1,r2);  
            break;
        
            case 2:                        // Multiply a row by a scalar
            std::cout<<"Enter the row and scalar(one by one) (Also,please enter either fraction or decimal not both!): ";
            std::cin>>r1>>scal;
             
            while(r1>n || r1<=0) 
            {
                std::cout<<"Invalid Input ! Please Re-enter(all) : ";
                std::cin>>r1>>scal;
            } 
            A.scaleRow(r1,scalar(scal));
            break;


            case 3:               // adding another row scaled by scalar to the row
            std::cout<<"Enter the row(in which you want to add), then other row and scalar (Also,please enter either fraction or decimal not both!) : ";
            std::cin>>r1>>r2>>scal;       
            while(r1>n || r2>n || r1<=0 || r2<=0) 
            {
                std::cout<<"Invalid Input ! Please Re-enter(all) : ";
                std::cin>>r1>>r2>>scal;
            } 

            A.addRows(r1,r2,scalar(scal));  
            break;



            case 4:             // Swap columns
            std::cout<<"Enter the columns (one by one) : ";
            std::cin>>c1>>c2;           
            while(c1>n || c2>n || c1<=0 || c2<=0) 
            {
                std::cout<<"Invalid Input ! Please Re-enter(all) : ";
                std::cin>>c1>>c2;
            }

            A.swapCols(c1,c2);  
            break;
        

            case 5:             // Multiply a column by a scalar
            std::cout<<"Enter the column and scalar(one by one) (Also,please enter either fraction or decimal not both!) : ";
            std::cin>>c1>>scal;            
            while(c1>n || c1<=0)  
            {
                std::cout<<"Invalid Input ! Please Re-enter(all) : ";
                std::cin>>c1>>scal;
            }
            A.scaleCol(c1,scalar(scal));  
            break;


            case 6:                 // adding another column scaled by scalar to the column
            std::cout<<"Enter the column(in which you want to add), then other column and scalar (Also,please enter either fraction or decimal not both!) : ";
            std::cin>>c1>>c2>>scal;           while(c1>n || c2>n || c1<=0 || c2<=0) 
            {
                std::cout<<"Invalid Input ! Please Re-enter(all) : ";
                std::cin>>c1>>c2>>scal;
            }

            A.addCols(c1,c2,scalar(scal));  
            break;


            case 7:                // For the Determinant of the currently displaying matrix
            std::cout<<"Determinant of the matrix is : ";
            std::cout<<std::fixed<<std::setprecision(0)<<A.Determinant(); 
            break;

            case 8:                  // End the Game 
            if(!A.Determinant())std::cout<<"\nCongratulations ! You won. ";
            
            else   std::cout<<"\nGame Over! It is invertible, because determinant is : ";
            std::cout<<std::fixed<<std::setprecision(0)<<A.Determinant();
            stop = true;
            break;

            case 9:
            stop = A.Quit();        //  Quit
            quit = 1;
            break;
            default:               
            std:: cout<<"Invalid input! Please re-enter ....\n\n";
            count--;                // By doing this it will not affect the no. of moves when user inputs invalid number
            break;
        }



        if(stop)  break;
                                // Gives updated matrix after each move
        std::cout<<"\n\n Updated Matrix : \n\n";      
        A.display();
        count++;               // used to store  no. of moves player has played
        win_lose_play = A.play(count);
        if(!win_lose_play)
        {
            std::cout<<"Again enter your choice : \n\n1. Swap Rows \t\t4. Swap Columns \n2. Scale Row \t\t5. Scale Columns \n3. Add Rows \t\t6. Add Columns \n7. Show Determinant \n\nOR \t\t8.\"Not Invertible Matrix\" \t\t9.Quit \n\n>";
            std::cin>>choice;

        }

    }
    
    std::cout<<"\n\n";
    if(!quit)    A.Manage_LeaderBoard(name,count);           // It will add the details after every gameplay to the leaderboard file

    std::cout<<"1: Show LeaderBoard \t\t\t  \n0: Quit ";
    unsigned int choice2;
    std::cout<<"\n   > ";
    std::cin>>choice2;
    
    while(!(choice2 == 0 ||choice2==1)) 
    {
        std::cout<<"Invalid Input! Please Re-Enter .. : ";
        std::cin>>choice2;
    }    

    std::cout<<"\n\n";
    std::cout<<"We have not sorted the positions of players but you can compare your performance with other players here --> \n\n";
    switch (choice2)
    {
        case 1 : 
        A.Show_Leaderboard();               // Shows the details of players  (but not sorted acc to gameplay)
        break;
        
        default : 
        break;
    
    }

    return 0;

}