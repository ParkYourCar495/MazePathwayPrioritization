#include "Visualizer.h"

Visualizer::Visualizer()
{
	Maze = nullptr;
	maze_height = 0;
	maze_width = 0;
	y_pos = 0;
	x_pos = 0;
	frameStart = 0;
	rounds = 0;
	prev_y = 0;
	process_message = "Processing |";
	char_temp = ' ';
	status = true;
}

void Visualizer::setMaze(std::vector<std::vector<char>>* maze)
{
	Maze = maze;
	maze_height = Maze->size();
	maze_width = Maze->at(0).size();

}

void Visualizer::setPosition(int y, int x)
{
	y_pos = y;
	x_pos = x;
}

void Visualizer::drawStatusBar()
{
	if (!status) {
		return;
	}
	
	std::cout << std::endl;

	if (rounds >= 75) {
		if (process_message.length() >= 20) {
			process_message = "Processing |";
		
			//Clear line to reset Fake Status bar
			std::cout << "\033[2K";
		}

		else {
			process_message += "-";
			rounds = 0;
		}
	}
	
	std::cout << process_message;

}

void Visualizer::begin()
{
	frameStart = 1;
	process_message = "Processing |";

	//Clear Screen
	 std::cout << "\033[2J\033[3J\033[H";

	//Hide Cursor
	 //std::cout << "\x1b[?25l";
}

void Visualizer::end()
{
	frameStart = 0;
	process_message = "Processing |--------|";
	rounds = 0;

	//Show Cursor, Clear Line, Move Cursor To 1st Column
	std::cout << "\033[?25h\033[2K\033[1G";
	std::cout << process_message << std::endl;
}

void Visualizer::PrintMaze()
{
	//Move cursor back to start
	std::cout << "\033[H";
	
	//Keeps track of of drawn frames
	rounds++;

	//For the first frame, draw every row
	if (frameStart == 1) {
		
		for (int i = 0; i < maze_height; i++) {
			for (int x = 0; x < maze_width; x++) {
				if (i == y_pos && x == x_pos) {
				std::cout << 'P';
				}
				else {
					std::cout << Maze->at(i).at(x);
				}
			}
			std::cout << std::endl;
		}
		prev_y = y_pos;

		frameStart = 0;
	}
	else {

		//For all subsequent frames draw only the changed row
		std::string row;
		std::string columnNum = "\033[";
		
		for (int i = 0; i < maze_width; i++) {
			if (i == x_pos) {
				row += 'P';
				continue;
			}
			row += Maze->at(y_pos).at(i);
		}

		columnNum += std::to_string(y_pos + 1);
		columnNum += ";1H";

		std::cout << columnNum;
		std::cout << row;

		//If prev_y is a differnt row, print both rows
		if (y_pos != prev_y) {
			row = "";
			columnNum = "\033[";
			for (int i = 0; i < maze_width; i++) {
				row += Maze->at(prev_y).at(i);
			}

			columnNum += std::to_string(prev_y + 1);
			columnNum += ";1H";
			std::cout << columnNum;
			std::cout << row;

			prev_y = y_pos;
		}

		columnNum = "\033[";
		columnNum += std::to_string(maze_height + 1);
		columnNum += ";1H";

		std::cout << columnNum;

	}

	drawStatusBar();
}

void Visualizer::DrawOptimalPath(std::vector<std::vector<int>> &path)
{
	setPosition(-1, -1);

	if (path.empty()) {
		PrintMaze();
		return;
	}

	else if (path[0][1] == std::numeric_limits<int>::max()) {
		PrintMaze();
		return;
	}

	int size = path.size();

	//Note: X, Y are swapped in V1
	for (int i = 1; i < size - 1; i++) {
		Maze->at(path[i][0]).at(path[i][1]) = '0';
		setPosition(path[i][0], path[i][1]);
		PrintMaze();
	}
}

void Visualizer::updateStatus(bool count)
{
	status = count;
}

Visualizer::~Visualizer()
{
}
