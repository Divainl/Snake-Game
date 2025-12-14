#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <utility>
#include <mutex>
#include <cstdlib>
#include <random> 
#include <ctime>
#include <cmath>

using namespace std;

void input();
void game_loop();
void show_game();
void place_food();
int random_range(int min, int max);

static const int r=20,c=20;
static int game[r][c];
// 0=empty
// 1=snake
// 2=food
// 3=wall |
// 4=wall -

static bool playing = true;
static int score=0;

static vector<pair<int, int>> snake_body;

static int food_r, food_c;
static int food_count=0;

static char last_input = 'a';
static mutex input_mutex;

int main () {
	srand(time(0));
	int x,y;
	
	for(x=0; x<r ;x++){
		for(y=0; y<c ;y++){
			game[x][y]=0;
		}
	}
	y=0;
	for(int x=0; x<r ;x++){
		game[x][y]=3;
	}
	y=c-1;
	for(int x=0; x<r ;x++){
		game[x][y]=3;
	}
	x=0;
	for(int y=0; y<c ;y++){
		game[x][y]=4;
	}
	x=r-1;
	for(int y=0; y<c ;y++){
		game[x][y]=4;
	}
	
	int initial_r = round(r/2);
	int initial_c = round(c/2);
	
	snake_body.push_back({initial_r, initial_c});
	game[initial_r][initial_c]=1;
	
	place_food();
	
	cout << "use WASD to move and X to exit (type one key and enter)" << endl;
	cout << "for better user experience size the terminal to the size of the game" << endl;
	char ready;
	show_game();
	while(ready!='r'){
		cout << "when ready to start type r ";
		cin >> ready;
	}
	
	thread thread1(game_loop);
	thread thread2(input);
	
	thread1.join();
	thread2.join();
	
	return 0;
}

void input(){
	char input_char;
	while(playing) {
		if (cin >> input_char) {
			lock_guard<mutex> guard(input_mutex);
			input_char = tolower(input_char);
			switch (input_char) {
				case 'w':
					if (last_input != 's') {
						last_input = 'w';
					}
					break;
				case 'a':
					if (last_input != 'd') {
						last_input = 'a';
					}
					break;
				case 's':
					if (last_input != 'w') {
						last_input = 's';
					}
					break;
				case 'd':
					if (last_input != 'a') {
						last_input = 'd';
					}
					break;
				case 'x':
					playing = false; 
					cout << "GAME OVER" << endl;
					cout << "Final Score: " << score << endl;
					break;
	        }
	    }
	}
}

void game_loop(){
	int current_head_r,current_head_c;
	int next_r,next_c;
	int speed;
	
	while(playing){
		if(score<15){
			speed=1000-(45*score);
		}
		else{
			speed=300;
		}
		this_thread::sleep_for(chrono::milliseconds(speed));
		pair<int, int> tail = snake_body.back();
		
		current_head_r = snake_body.front().first;
		current_head_c = snake_body.front().second;
		
		next_r = next_r = current_head_r;
		next_c = next_c = current_head_c;
		
		{
			lock_guard<mutex> guard(input_mutex);
			
			switch(last_input){
				case'w':
					next_r=next_r-1;
					break;
				case'a':
					next_c=next_c-1;
					break;
				case'd':
					next_c=next_c+1;
					break;
				case's':
					next_r=next_r+1;
					break;
			}
		}
		
		if(game[next_r][next_c]==1 || game[next_r][next_c]==3 || game[next_r][next_c]==4){
			playing = false;
			cout << "GAME OVER" << endl;
			cout << "Final Score: " << score << endl;
			cout << "Type anything to exit" << endl;
		}
		else if (game[next_r][next_c]==2){
			snake_body.insert(snake_body.begin(), {next_r, next_c});
			game[next_r][next_c]=1;
			score++;
			food_count--;
			place_food();
		}
		else{
			snake_body.insert(snake_body.begin(), {next_r, next_c});
			game[next_r][next_c]=1;
			game[tail.first][tail.second]=0;
			snake_body.pop_back();
		}
		if(playing==true){
			show_game();
		}
	}
}

void show_game(){
	for(int x=0; x<r ;x++){
		for(int y=0; y<c ;y++){
			switch(game[x][y]){
				case 0:
					cout << " ";
					break;
				case 1:
					cout << "O";
					break;
				case 2:
					cout << "@";
					break;
				case 3:
					cout << "|";
					break;
				case 4:
					cout << "-";
					break;
			}
		}
		cout << endl;
	}
}

void place_food() {
	int max_food = 1;
	if (score >=5 && score <10){
		max_food = 2;
	}
	else if (score >=10 && score <15){
		max_food = 3;
	}
	else if (score >=15 && score <20){
		max_food = 3;
	}
	else if (score >=20){
		max_food = 4;
	}
    while(food_count<max_food){
    	food_r = random_range(1, r-2);
        food_c = random_range(1, c-2);
        
        if (game[food_r][food_c]==0){
        	game[food_r][food_c]=2;
        	food_count++;
		}
	}
}

int random_range(int min, int max) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dist(min, max);
    return dist(gen);
}
