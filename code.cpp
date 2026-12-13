#include <array>
#include <iostream>
#include <random>

char checkWin(const std::array<char,9> &board){
//first storing a 2d array with 

  std::array<std::array<int, 3>, 8> winLines {{
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},   // rows
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},   // columns
    {0, 4, 8}, {2, 4, 6}               // diagonals
}};

  for(int i =0 ; i<8; i++){

    
    if((board[winLines[i][0]] == board[winLines[i][1]]) && (board[winLines[i][1]] == board[winLines[i][2]]) && board[winLines[i][0]] != ' ') 
      return board[winLines[i][0]];

  }
return ' ';

}


void printBoard(const std::array<char,9> &board){


  for(int i = 0; i <9; i++){
    std::cout<<board[i];
    if((i+1)%3 !=0)
      std::cout<<"|";

    if((i+1)%3==0){
      std::cout<<"\n";
      if((i+1) !=9)
        std::cout<<"-----\n";
    

    }
  }
  
}


bool move(std::array<char,9> &board, int pos, char player){
//using std at function instead of nomral accessing so that we dont encounter undefined behaviour
  if(pos <0 || pos>=9 || board[pos] != ' ')
    return false;

  board[pos] = player;
  return true;
}


int main (){

  char player, cpu, currentPlayer;
  int pos, count;
  std::array<char, 9> board;
  board.fill(' ');

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<int> dist(0, 8);
  
  std::cout<<"Choose who you want to play as  X or O";
  std::cin>>player;
  if(player>97)
    player = player -32;

  cpu = (player=='X')?'O':'X';

  currentPlayer =(player == 'X')?player:cpu; //since x always starts first

  
  count = 0;
  while(count <9){

  if(currentPlayer ==player){
  std::cout << "Enter your move (0-8): ";
  std::cin >> pos;

  while (!move(board, pos, player)) {
  std::cout << "That spot is taken or out of range, try again: ";
  std::cin >> pos;
}
currentPlayer = cpu;
}
  else {

      while(!move(board,dist(gen), currentPlayer)){}

      currentPlayer = player;
  }

  

  printBoard(board);
  std::cout<<"-------------------------------------------------\n";
    if(checkWin(board) == player){ 
      std::cout<<"Player wins";
      break;
    }
    else if(checkWin(board)== cpu){ 
      std::cout<<"Cpu wins";
      break;

    }
    count++;
  }

  if(checkWin(board) == ' ')
    std::cout<<"game is a draw";




  return 0;
}
