#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <vector>

using std::vector;

int main();

bool gameOver{};
int player{}, winner{}, turn{}, again{};

vector<int> selected{}; // Stores coords of node selected
                        // e.g. [1,1] would be the centre

vector<vector<int>> board{}; // Setting up the board

void setup() {
  board = {
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0},
  };

  player = 1;
  winner = 10;
  turn = 0;
  again = 0;

  gameOver = false;

  selected = {0, 0};
}

std::string showState(int i, int j) { // Calculates state of a node
  int state{board[i][j]};

  if (i == selected[0] && j == selected[1] && board[i][j] == 1) {
    return "✖";
  }

  if (i == selected[0] && j == selected[1] && board[i][j] == -1) {
    return "𝐎";
  }

  if (i == selected[0] && j == selected[1]) {
    return "◼";
  }

  if (state == 0) {
    return " ";
  }

  if (state == 1) {
    return "X";
  }

  if (state == -1) {
    return "O";
  }

  return "Error";
}

void draw() { // Displaying the board
  system("clear");

  // Displays board
  std::cout << " " << showState(0, 0) << " ┃ " << showState(0, 1) << " ┃ "
            << showState(0, 2) << " \n";

  std::cout << "━━━━━━━━━━━\n";

  std::cout << " " << showState(1, 0) << " ┃ " << showState(1, 1) << " ┃ "
            << showState(1, 2) << " \n";

  std::cout << "━━━━━━━━━━━\n";

  std::cout << " " << showState(2, 0) << " ┃ " << showState(2, 1) << " ┃ "
            << showState(2, 2) << " \n";

  switch (player) { // Display player turn
  case 1:
    std::cout << "Player 1 turn\n";
    break;

  case -1:
    std::cout << "Player 2 turn\n";
    break;
  }
}

// Note: This function was copied off the internet
// to get raw user input in the MacOS terminal
char getch() {
  char buf = 0;
  struct termios old = {0};

  fflush(stdout);

  if (tcgetattr(0, &old) < 0)
    perror("tcsetattr()");

  old.c_lflag &= ~ICANON; // local modes = Non Canonical mode
  old.c_lflag &= ~ECHO;   // local modes = Disable echo.

  old.c_cc[VMIN] = 1;  // control chars (MIN value) = 1
  old.c_cc[VTIME] = 0; // control chars (TIME value) = 0 (No time)

  if (tcsetattr(0, TCSANOW, &old) < 0)
    perror("tcsetattr ICANON");

  if (read(0, &buf, 1) < 0)
    perror("read()");

  old.c_lflag |= ICANON; // local modes = Canonical mode
  old.c_lflag |= ECHO;   // local modes = Enable echo.

  if (tcsetattr(0, TCSADRAIN, &old) < 0)
    perror("tcsetattr ~ICANON");

  return buf;
}

void input() { // Selector movement and selection
  char input{getch()};

  switch (input) {
  case 'w': // Move up
    if (selected[0] == 0)
      selected[0] = 2;
    else
      selected[0]--;
    break;

  case 'a': // Move left
    if (selected[1] == 0)
      selected[1] = 2;
    else
      selected[1]--;
    break;

  case 's': // Move down
    if (selected[0] == 2)
      selected[0] = 0;
    else
      selected[0]++;
    break;

  case 'd': // Move right
    if (selected[1] == 2)
      selected[1] = 0;
    else
      selected[1]++;
    break;

  case 'q': // Quit
    gameOver = true;
    break;

  // Changes state of node when ENTER is pressed
  case '\n':
    if (!board[selected[0]][selected[1]] && player == 1) {
      board[selected[0]][selected[1]] = 1;
      player = player * -1;
      turn++;
    }
    if (!board[selected[0]][selected[1]] && player == -1) {
      board[selected[0]][selected[1]] = -1;
      player = player * -1;
      turn++;
    }
    break;
  }
}

void checkWin() {
  for (int i{0}; i < 3; i++) { // Check rows
    if (board[i][0] == 1 && board[i][1] == 1 && board[i][2] == 1) {
      gameOver = true;
      winner = 1;
    }
    if (board[i][0] == -1 && board[i][1] == -1 && board[i][2] == -1) {
      gameOver = true;
      winner = -1;
    }
  }

  for (int i{0}; i < 3; i++) { // Check columns
    if (board[0][i] == 1 && board[1][i] == 1 && board[2][i] == 1) {
      gameOver = true;
      winner = 1;
    }
    if (board[0][i] == -1 && board[1][i] == -1 && board[2][i] == -1) {
      gameOver = true;
      winner = -1;
    }
  }

  if (board[0][0] == 1 && board[1][1] == 1 &&
      board[2][2] == 1) { // Check left to right diagonal
    gameOver = true;
    winner = 1;
  }
  if (board[0][0] == -1 && board[1][1] == -1 && board[2][2] == -1) {
    gameOver = true;
    winner = -1;
  }

  if (board[0][2] == 1 && board[1][1] == 1 &&
      board[2][0] == 1) { // Check right to left diagonal
    gameOver = true;
    winner = 1;
  }
  if (board[0][2] == -1 && board[1][1] == -1 && board[2][0] == -1) {
    gameOver = true;
    winner = -1;
  }
}

void checkDraw() {
  if (turn == 9 && gameOver == false) {
    winner = 0;
    gameOver = true;
  }
}

void displayWinner() {
  system("clear");

  switch (winner) {
  case 1:
    std::cout << "Player 1 is the winner!\n";
    break;

  case -1:
    std::cout << "Player 2 is the winner!\n";
    break;

  case 0:
    std::cout << "It is a draw!\n";
    break;
  }
}

int againInput(int select) {
  char input{getch()};

  switch (input) {
  case 'w':
    if (select == 1)
      select = 2;
    else
      select = 1;
    break;

  case 's':
    if (select == 2)
      select = 1;
    else
      select = 2;
    break;

  case '\n':
    if (select == 1)
      main();
    else
      again = 1;
    break;
  }

  return select;
}

std::string displayArrow(int select, int node) {
  if (select == node)
    return "←";
  else
    return "";
}

void playAgain() {
  int select = 1;

  while (again == 0) {
    system("clear");
    displayWinner(); // Displays the winner

    std::cout << "Do you want to play again?\nYes " << displayArrow(select, 1)
              << "\nNo " << displayArrow(select, 2) << "\n";
    select = againInput(select);
  }
}

int main() {
  setup(); // Initialize and resets variables

  while (!gameOver) { // Game loop
    draw();           // Displays the board
    input();          // Gets user input
    checkWin();       // Checks for wins
    checkDraw();      // Checks if it is a draw
  }

  playAgain();

  return 0;
}
