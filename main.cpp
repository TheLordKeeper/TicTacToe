#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <vector>

using std::vector;

bool gameOver{};
int player{};

vector<int> selected{}; // Stores node selected

vector<vector<int>> board{};

void setup() {
  board = {
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0},
  };

  player = 1;
  gameOver = false;

  selected = {0, 0};
}

std::string showState(int i, int j) {
  int state{board[i][j]};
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

void draw() {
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
}

char getch() { // Gets raw user input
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
                         //
  if (tcsetattr(0, TCSADRAIN, &old) < 0)
    perror("tcsetattr ~ICANON");

  return buf;
}

void input() {
  char input{getch()};

  switch (input) {
  case 'w':
    if (selected[0] == 0)
      selected[0] = 2;
    else
      selected[0]--;
    break;

  case 'a':
    if (selected[1] == 0)
      selected[1] = 2;
    else
      selected[1]--;
    break;

  case 's':
    if (selected[0] == 2)
      selected[0] = 0;
    else
      selected[0]++;
    break;

  case 'd':
    if (selected[1] == 2)
      selected[1] = 0;
    else
      selected[1]++;
    break;

  case '\n':
    if (!board[selected[0]][selected[1]] && player == 1) {
      board[selected[0]][selected[1]] = 1;
      player = player * -1;
    }
    if (!board[selected[0]][selected[1]] && player == -1) {
      board[selected[0]][selected[1]] = -1;
      player = player * -1;
    }
    break;
  }
}

int main() {
  setup();
  while (!gameOver) {
    draw();
    input();
  }

  return 0;
}
