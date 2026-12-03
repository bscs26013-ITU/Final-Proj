#include <iostream>
#include < conio.h >
#include < iomanip >
#include <windows.h>
using namespace std;
struct players {
	int x;
	int y;
	int lives;
	int score;
	char symbol='P';
};
struct Bullet {
	int x;
	int y;
	char symbol='|';
	bool active = false;
};
struct invader {
	int x;
	int y;
	bool alive=true;
};
const int rows = 26;
const int col = 58;
char screenarray[rows][col] = { };
void moveplayer(players& player, Bullet& bulllet);
void bulletcheck(Bullet& bullet1, invader invaders[3][25],players& player1);
void initialize_invader(invader arr[3][25]);
bool invadercheck(invader arr[3][25],int x,int y);
bool invadersdead(invader arr[3][25]);
bool invadersreached(invader arr[3][25]);
void moveinvader(invader arr[3][25], int& direction);
int main() {
	int wave;
	invader invaders[3][25] = {};
	players player1;
	Bullet bullet1;
	bool choice = 1;
	cout << "\033[?25l";
	while (choice != 0) {
		wave = 0;
		player1.lives = 1;
		player1.score = 0;
		player1.x = rows - 1;
		player1.y = col / 2;
		int timer = 0;
		int direction = 1;
		initialize_invader(invaders);
		bullet1.active = false;
		cout << endl << "===== SPACE INVADERS =====" << endl;
		cout << "1. Play game" << endl;
		cout << "0. Exit" << endl;
		cout << "Choice: ";
		cin >> choice;
		if (choice == 0) continue;
		while (true) {
			moveplayer(player1, bullet1);
			bulletcheck(bullet1,invaders,player1);
			cout << "\033[H"; // move cursor to topleft of screen
			cout << " # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #" << endl;
			for (int i = 0;i < rows;i++) {
				cout << '#';
				for (int j = 0;j < col;j++) {
					if (i == player1.x && j == player1.y) {
						screenarray[i][j] = player1.symbol;
					}
					else if (bullet1.active && i == bullet1.x && j == bullet1.y) {
						screenarray[i][j] = bullet1.symbol;
						bullet1.x--;
					}
					else if (invadercheck(invaders,j,i))
					{
						screenarray[i][j] = 'I';
					}
					else {
						screenarray[i][j] = ' ';

					}
					cout << screenarray[i][j] << " ";
				}
				cout << '#';
				cout << endl;
			}
			cout << " # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #" << endl;
			cout << endl;
			cout << left;
			cout << "Lives:" << setw(2) << player1.lives << '\t';
			cout << "Score:" << setw(5) << player1.score << '\t';
			cout << "Wave:" << setw(2) << wave;
			if (invadersdead(invaders)) {
				cout << "\033[2J\033[H";
				cout <<"---YOU WIN---"<<endl;
				wave++;
				bullet1.active = false;
				direction = 1;
				initialize_invader(invaders);
				Sleep(100);
			}
			if (timer >= 5) {
				moveinvader(invaders, direction);
				timer = 0;
			}
			if (invadersreached(invaders)) player1.lives--;
			if (player1.lives == 0) {
				cout << "\033[?25l" << "---GAME OVER---" << endl;
				cout << "Score: " << player1.score << "\tWave: " << wave << endl;
				break;
			}
			timer++;
			}
	}
	return 0;
}
void moveplayer(players& player, Bullet& bullet1) {
	if (_kbhit()) {
		char key = _getch();
		if ((key == 'A' || key == 'a') && player.y > 0) {
			player.y = player.y - 1;
		}
		else if ((key == 'D' || key == 'd') && player.y < col - 1) {
			player.y = player.y + 1;
		}
		else if (key == ' ') {
			if (!bullet1.active) {
				bullet1.x = player.x - 1;
				bullet1.y = player.y;
				bullet1.active = true;
			}
			
		}

	}
}
void bulletcheck(Bullet& bullet1, invader invaders[3][25], players& player1) {
	if (bullet1.active) {
		for (int i = 0;i < 3;i++) {
			for (int j = 0;j < 25;j++) {
				if (bullet1.active && invaders[i][j].alive && invaders[i][j].x == bullet1.y && invaders[i][j].y == bullet1.x) {
					bullet1.active = false;
					invaders[i][j].alive = false;
					player1.score += 10 * (rows - invaders[i][j].y);
				}
			}
		}
		if (bullet1.x < 1) bullet1.active = false;
	}
}
void initialize_invader(invader arr[3][25]) {
	for (int i = 0;i < 3;i++) {
		for (int j = 0;j < 25;j++) {
			arr[i][j].x = j;
			arr[i][j].y = i;
			arr[i][j].alive = true;
		}
	}
}
bool invadercheck(invader arr[3][25], int x, int y) {
	for (int i = 0;i < 3;i++) {
		for (int j = 0;j < 25;j++) {
			if(arr[i][j].x==x && arr[i][j].y == y && arr[i][j].alive) return true ;
		}
	}
	return false;
}
bool invadersdead(invader arr[3][25]) {
	for (int i = 0;i < 3;i++) {
		for (int j = 0;j < 25;j++) {
			if (arr[i][j].alive) return false;
		}
	}
	return true;
};
bool invadersreached(invader arr[3][25]) {
	for (int i = 0;i < 3;i++) {
		for (int j = 0;j < 25;j++) {
			if (arr[i][j].alive && arr[i][j].y >= rows - 1) return true;
		}
	}
	return false;
};
void moveinvader(invader arr[3][25], int& direction) {
	bool edge = false;
	for (int i = 0;i < 3;i++) {
		for (int j = 0;j < 25;j++) {
			if (arr[i][j].alive && ((direction == 1 && arr[i][j].x >= col - 1) || (direction == -1 && arr[i][j].x <= 0))) edge = true;
		}
	}
	if (edge) {
		for (int i = 0;i < 3;i++) {
			for (int j = 0;j < 25;j++) {
				arr[i][j].y++;
			}
		}
		direction *= -1;
	}
	else {
		for (int i = 0;i < 3;i++) {
			for (int j = 0;j < 25;j++) {
				arr[i][j].x += direction;
			}
		}
	}
}