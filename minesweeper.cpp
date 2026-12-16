#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>



enum State{
    MakeBoard,
    Solving,
    GameOver,
    Win,
};

//change here if needed
const int rows=10;
const int column=10;
const int minesNum=10;
const int end=(rows*column)-minesNum;

//dont change these
const int empty=0;
const int mines=9;
const int flag=11;
const int openempty=10;

struct attempt{
    int openedSpace =0;
    State current = MakeBoard;
    int revealed=0;
    std::vector<int> openedToCheck={};
    int remakes =0;
};

void make_board(int board[rows][column],int opened[rows][column],attempt &a);
void print_board(int board[rows][column]);

void solver(int opened[rows][column], int board[rows][column], attempt &a);
void click(int opened[rows][column],int row2, int column2,int board[rows][column],attempt &a);
void print_opened(int opened[rows][column]);
void flagging(int opened[rows][column],attempt &a);
bool checkwin(int opened[rows][column],attempt &a);
bool checklose(int opened[rows][column],attempt &a);
void advPattern(int opened[rows][column],attempt &a);

int main(){
    std::cout<<"hy\n";
    int board[rows][column]={};
    int opened[rows][column]={};
    srand(time(0));
    bool running = true;
    attempt a;
    a.current=MakeBoard;

    while(running == true){
        if(a.current==MakeBoard){
            std::cout<<"makeboard\n";
            make_board(board,opened,a);
            print_board(board);
            a.current = Solving;
            std::cout<<"makeboard\n";
        }
        else if(a.current==Solving){
            std::cout<<"solving\n";
            int before[rows][column];
            for(int r=0;r<rows;r++){
                for(int c=0;c<column;c++){
                    before[r][c]=opened[r][c];
                }
            }
            solver(opened,board,a);
            checklose(opened,a);
            bool changed=false;
            for(int r=0;r<rows;r++){
                for(int c=0;c<column;c++){
                    if(before[r][c]!=opened[r][c]){
                        changed=true;
                    }
                }
            }
            if(!changed && a.current==Solving){
                a.openedSpace=0;
                a.revealed=0;
                a.openedToCheck={};
                a.current=MakeBoard;
                a.remakes++;
            }
        }
        else if(a.current==GameOver){
            std::cout<<"\nGame Over\n";
            std::cout<<"Clicks: "<<a.openedSpace<<'\n';
            std::cout<<"Numbers total: "<<a.revealed<<'\n';
            std::cout<<"openedToCheck size: "<<a.openedToCheck.size()/2<<'\n';
            print_opened(opened);
            print_board(board);
            running=false;
        }
        else if(a.current == Win){
            print_opened(opened);
            std::cout<<"\nYou Win!\t";
            std::cout<<"Board Remakes: "<<a.remakes<<'\n';
            print_opened(opened);
            running=false;
        }
    }
    return 0;
}

void make_board(int board[rows][column],int opened[rows][column],attempt &a){
    int smallR=(rows/4);
    int bigR = rows-1-smallR;
    int smallC=(column/4);
    int bigC = column-1-smallC;
    const int maxAttempts=100;
    std::vector<int> starts={};
    for(int tries=0; tries<maxAttempts && starts.empty(); tries++){
        for(int r=0; r<rows;r++){
            for(int c=0; c<column;c++){
                board[r][c]=empty;
            }
        }
        int count =0;
        while(count<minesNum){
            int r = rand()%rows;
            int c = rand()%column;
            if(board[r][c]==empty){
                board[r][c]=9;
                count++;
            }
        }
        for(int r=0; r<rows;r++){
            for(int c=0; c<column;c++){

                if(board[r][c]==mines){
                    for(int ri=-1;ri<=1;ri++){
                        for(int ci=-1;ci<=1;ci++){
                            int r2 = r+ri;
                            int c2 = c+ci;
                            if((r2<0||r2>=rows||c2<0||c2>=column)){
                                continue;
                            }
                            else if(board[r2][c2]==mines){
                                continue;
                            }
                            else{
                                board[r2][c2] ++;
                            }
                        }
                    }
                }
            }
        }
        for(int r=smallR; r<=bigR;r++){
            for(int c=smallC; c<=bigC;c++){
                if(board[r][c]==empty){
                    starts.push_back(r);
                    starts.push_back(c);
                }
            }
        }
    }
    if(starts.empty()){
        for(int r=smallR; r<=bigR;r++){
            for(int c=smallC; c<=bigC;c++){
                if(board[r][c]!=mines){
                    starts.push_back(r);
                    starts.push_back(c);
                }
            }
        }
    }

    for(int r=0; r<rows;r++){
        for(int c=0; c<column;c++){
            opened[r][c]=openempty;
        }
    }
    if(!starts.empty()){
        int pick = (rand()%(starts.size()/2))*2;
        click(opened,starts[pick],starts[pick+1],board,a);
    }
}

void print_board(int board[rows][column]){
    for(int r=0; r<rows;r++){
        for(int c=0; c<column;c++){
            std::cout<<board[r][c]<<' ';
        }
        std::cout<<"\n";
    }
    std::cout<<"\n";
}
void print_opened(int opened[rows][column]){
    for(int r=0; r<rows;r++){
        for(int c=0; c<column;c++){
            std::cout<<opened[r][c]<<' ';
        }
        std::cout<<"\n";
    }
    std::cout<<"\n";
}

void solver(int opened[rows][column],int board[rows][column],attempt &a){
    int retry=0;
    flagging(opened,a);
    advPattern(opened,a);
    std::cout<<"solving it\n";
    std::vector<int> toBeOpen={};
    for (int i = 0; i < a.openedToCheck.size(); i+=2){
        int count=0;
        if(checkwin(opened,a)){
            a.current=Win;
            retry=3;
        }
        int r = a.openedToCheck[i];
        int c = a.openedToCheck[i+1];
        if(opened[r][c]!=openempty && opened[r][c]!=flag){
            for (int ri = -1; ri <= 1; ri++){
                for (int ci = -1; ci <= 1; ci++){
                    int r2 = r+ri;
                    int c2 = c+ci;
                    if(r2<0||r2>=rows||c2<0||c2>=column){
                        continue;
                    }
                    else if(opened[r2][c2]==flag){
                        count++;
                    }
                    else if(opened[r2][c2]==openempty){
                        toBeOpen.push_back(r2);
                        toBeOpen.push_back(c2);
                    }
                    else{
                        continue;
                    }
                }
            }

            if (opened[r][c]==count){
                for (int i = 0; i < toBeOpen.size(); i+=2){
                    if(opened[toBeOpen[i]][toBeOpen[i+1]]==openempty){
                        click(opened,toBeOpen[i],toBeOpen[i+1],board,a);
                    }
                }
                toBeOpen={};
            }
            else{
                retry++;
                toBeOpen={};
            }
        }
    }
    
}

void click(int opened[rows][column],int row2,int column2,int board[rows][column],attempt &a){
    for(int r =0;r<rows;r++){
        if (r==row2){
            for(int c=0;c<column;c++){
                if(c==column2){
                    if(board[r][c]==mines){
                        opened[r][c] = board[r][c];
                        a.current = GameOver;
                        std::cout<<"BOMB!\n";
                    }
                    
                    else if(board[r][c]==empty){
                        opened[r][c] = board[r][c];
                        a.openedSpace++;
                        for(int ri=-1;ri<=1;ri++){
                            for(int ci=-1;ci<=1;ci++){
                                int r2 = r+ri;
                                int c2 = c+ci;
                                if((r2<0||r2>=rows||c2<0||c2>=column||opened[r2][c2]==flag)){
                                    continue;
                                }
                                else{
                                    if(opened[r2][c2]!=openempty){
                                        continue;
                                    }
                                    opened[r2][c2] = board[r2][c2];
                                    a.openedSpace++;
                                    if(opened[r2][c2]==empty){
                                        click(opened,r2,c2,board,a);
                                    }
                                    else{
                                        a.openedToCheck.push_back(r2);
                                        a.openedToCheck.push_back(c2);
                                    }
                                }
                            }
                        }
                    }
                    
                    else{
                        opened[r][c] = board[r][c];
                        a.openedSpace++;
                        a.revealed++;
                        a.openedToCheck.push_back(r);
                        a.openedToCheck.push_back(c);
                    }
                }
            }
        }
    }
    
}

void flagging(int opened[rows][column],attempt &a){
    int retry = 0;
    std::cout<<"In Flagging\n";
    for (int i = 0; i < a.openedToCheck.size(); i+=2){
        std::vector<int> temps ={};
        int potential=0;
        int r = a.openedToCheck[i];
        int c = a.openedToCheck[i+1];
        if(opened[r][c]!=openempty || opened[r][c]==flag){
            for(int ri=-1;ri<=1;ri++){
                for(int ci=-1;ci<=1;ci++){
                    int r2 = r+ri;
                    int c2 = c+ci;
                    if((r2<0||r2>=rows||c2<0||c2>=column)){
                        continue;
                    }
                    else{
                        if((opened[r2][c2]==openempty || opened[r2][c2]==flag)){
                            potential++;
                            temps.push_back(r2);
                            temps.push_back(c2);
                        }
                    }
                }
            }
            if(potential==opened[r][c]){
                for (int i = 0; i < temps.size(); i+=2){
                    opened[temps[i]][temps[i+1]] = flag;
                }
            }
            else{
                potential=0;
                retry++;
                temps ={};
            }
        }
    }
}

bool checkwin(int opened[rows][column],attempt &a){
    for(int ri=0;ri<rows;ri++){
        for(int ci=0;ci<column;ci++){
            if(opened[ri][ci]==openempty){
                return false;
            }
        }
    }
    return true;
}

bool checklose(int opened[rows][column],attempt &a){
    for(int ri=0;ri<rows;ri++){
        for(int ci=0;ci<column;ci++){
            if(opened[ri][ci]==mines){
                a.current=GameOver;
                return true;
            }
        }
    }
    return false;
}

void advPattern(int opened[rows][column],attempt &a){
    for (int i = 0; i < a.openedToCheck.size(); i+=2)
    {
        int r=a.openedToCheck[i];
        int c=a.openedToCheck[i+1];

        if(opened[r][c]==2){
            
            bool topBottom=false;
            bool leftRight=false;

            if((r-1)<0||(r-1)>=rows||(r+1)<0||(r+1)>=rows){
                if (opened[r-1][c]==1 && opened[r+1][c]==1){
                    topBottom = true;
                }
            }
            if((c-1)<0||(c-1)>=column||(c+1)<0||(c+1)>=column){
                if (opened[r][c-1]==1 && opened[r][c+1]==1){
                    leftRight = true;
                }
            }
            if(topBottom&&leftRight){
                topBottom=false;
                leftRight=false;
                std::cout<<"topbot and leftright are both 1...\n";
            }
            else if(topBottom||leftRight){
                if (opened[r-1][c]==openempty){
                    opened[r-1][c-1] = flag;
                    opened[r-1][c+1] = flag;
                }
                else if (opened[r+1][c]==openempty){
                    opened[r+1][c-1] = flag;
                    opened[r+1][c+1] = flag;
                }
                else if (opened[r][c-1]==openempty){
                    opened[r-1][c-1] = flag;
                    opened[r+1][c-1] = flag;
                }
                else if (opened[r][c+1]==openempty){
                    opened[r-1][c+1] = flag;
                    opened[r+1][c+1] = flag;
                }
                else{
                    std::cout<<"shouldnt be here";
                }
                std::cout<<"121 happened!\n";
                
            }
        }
    }
}

