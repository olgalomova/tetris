//Tento zdrojovy kod jsem vypracoval zcela samostatne bez cizi pomoci 
//Neokopiroval jsem ani neopsal jsem cizi zdrojove kody
//Nikdo me pri vypracovavani neradil 
//Pokud nektery radek porusuje toto pravidlo je oznacek koment NENI MOJE TVORBA
//Poruseni techto pravidel se povazuje za podvod, ktery lze potrestat VYLOUCENIM ZE STUDIA
//Olga Lomova 38601

#include "header.h"

void setColor(int background, int text)
{
	HANDLE hstdout = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hstdout, (WORD)((background << 4) | text));
}
void gotoxy(int x, int y)
{
	COORD p = { x, y };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), p);
}

int Figure::getX(int i)
{
	return vec[i].x;
}

int Figure::getY(int i)
{
	return vec[i].y;
}

int Figure::getSize()
{
	return vec.size();
}

void Figure::save()
{
	backupVec = vec;
}

void Figure::undo()
{
	vec = backupVec;
}

void Figure::push(int x, int y)
{
	Point temp;
	temp.x = x;
	temp.y = y;
	vec.push_back(temp);
}

void Figure::show()
{
	switch (kind)
	{
	case 0:
		setColor(BLACK, GREEN);
		break;
	case 1:
		setColor(BLACK, RED);
		break;
	case 2:
		setColor(BLACK, BLUE);
		break;
	case 3:
		setColor(BLACK, YELLOW);
		break;
	case 4:
		setColor(BLACK, MAGENTA);
		break;
	case 5:
		setColor(BLACK, LIGHT_RED);
		break;
	case 6:
		setColor(BLACK, LIGHT_GREY);
		break;
	}
	for (int i = 0; i < vec.size(); i++)
	{
		gotoxy(vec[i].x, vec[i].y);
		cout << (char)178;
	}
	setColor(BLACK, BLACK);
}

void Figure::hide()
{
	for (int i = 0; i < vec.size(); i++)
	{
		gotoxy(vec[i].x, vec[i].y);
		cout << ' ';
	}
}

void Figure::moveDown()
{
	for (int i = 0; i < vec.size(); i++)
		vec[i].y++;
}

void Figure::moveLeft()
{
	for (int i = 0; i < vec.size(); i++)
		vec[i].x--;
}

void Figure::moveRight()
{
	for (int i = 0; i < vec.size(); i++)
		vec[i].x++;
}

void Figure::moveUp()
{
	for (int i = 0; i < vec.size(); i++)
		vec[i].y--;
}

void Figure::rotateU()
{
	for (int i = 0; i < vec.size(); i++)
	{
		int x = (-1 * (vec[i].y - vec[1].y) + vec[1].x);
		int y = ((vec[i].x - vec[1].x) + vec[1].y);
		vec[i].x = x;
		vec[i].y = y;
	}
}

void Figure::rotateS()
{
	for (int i = 0; i < vec.size(); i++)
	{
		int x = (vec[i].y - vec[1].y) + vec[1].x;
		int y = (-1 * (vec[i].x - vec[1].x) + vec[1].y);
		vec[i].x = x;
		vec[i].y = y;
	}
}

bool Figure::allowMove()
{
	if (counter < COUNTER_FOR_MOVING)
	{
		counter++;
		return (false);
	}
	counter = 0;
	return (true);
}

void Figure::spawn()
{
	vec.clear();
	kind = rand() % 7;
	switch (kind)
	{
	case 0:
		this->push(4, 0);
		this->push(4, 1);
		this->push(5, 0);
		this->push(5, 1);
		break;
	case 1:
		this->push(4, 0);
		this->push(5, 0);
		this->push(6, 0);
		this->push(7, 0);
		break;
	case 2:
		this->push(4, 0);
		this->push(5, 0);
		this->push(6, 0);
		this->push(6, 1);
		break;
	case 3:
		this->push(4, 0);
		this->push(5, 0);
		this->push(5, 1);
		this->push(6, 1);
		break;
	case 4:
		this->push(4, 0);
		this->push(5, 0);
		this->push(6, 0);
		this->push(5, 1);
		break;
	case 5:
		this->push(4, 1);
		this->push(4, 0);
		this->push(5, 0);
		this->push(6, 0);
		break;
	case 6:
		this->push(4, 1);
		this->push(5, 0);
		this->push(5, 1);
		this->push(6, 0);
		break;
	}
}

void Map::initVect(int width, int height)
{
	vector <int> temp;
	temp.push_back(BORDER);
	for (int i = 1; i < width - 1; i++)
		temp.push_back(EMPTY);
	temp.push_back(BORDER);
	for (int i = 0; i < height - 1; i++)
		vect.push_back(temp);
	temp.clear();
	for (int i = 0; i < width; i++)
		temp.push_back(BORDER);
	vect.push_back(temp);
}

void Map::showField()
{
	gotoxy(0, 0);
	for (int i = 0; i < vect.size(); i++)
	{
		for (int j = 0; j < vect[i].size(); j++)
		{
			if (vect[i][j] == BORDER)
			{
				setColor(BLACK, WHITE);
				cout << '#';
			}
			else if (vect[i][j] == FIGURE)
			{
				setColor(BLACK, CYAN);
				cout << (char)178;
			}
			else
				cout << ' ';
		}
		cout << endl;
	}
}

int Map::deleteLines(int width)
{
	vector <int> lines;
	for (int i = vect.size() - 2; i >= 0; i--)
	{
		int count = 0;
		for (int j = 1; j < vect[i].size() - 1; j++)
		{
			if (vect[i][j] == FIGURE)
				count++;
			else
				break;
		}
		if (count == BLOCKS_IN_LINE)
			lines.push_back(i);
	}
	animDeleteLines(lines);
	for (int i = 0; i < lines.size(); i++)
		vect.erase(vect.begin() + lines[i]);
	vector <int> temp;
	temp.push_back(BORDER);
	for (int i = 1; i < width - 1; i++)
		temp.push_back(EMPTY);
	temp.push_back(BORDER);
	for (int i = 0; i < lines.size(); i++)
		vect.insert(vect.begin(), temp);
	return (lines.size());
}

void Map::animDeleteLines(vector <int> & lines)
{
	if (lines.empty())
		return;
	for (int i = 1; i <= BLOCKS_IN_LINE; i++)
	{
		for (int j = 0; j < lines.size(); j++)
		{
			gotoxy(i, lines[j]);
			cout << ' ';
		}
		Sleep(50);
	}
}

bool Map::isCollision(Figure &fig)
{
	for (int i = 0; i < fig.getSize(); i++)
	{
		if (vect[fig.getY(i)][fig.getX(i)] == BORDER)
			return (true);
		if (fig.getX(i) <= 0)
			return (true);
		if (fig.getY(i) < 0)
			return (true);
		if (fig.getX(i) >= WIDTH - 1)
			return (true);
		if (vect[fig.getY(i)][fig.getX(i)] == FIGURE)
			return (true);
	}
	return (false);
}

bool Map::isCollision2(Figure& fig)
{
	for (int i = 0; i < fig.getSize(); i++)
	{
		int x = fig.getX(i);
		int y = fig.getY(i);
		if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || vect[y][x] == BORDER || vect[y][x] == FIGURE)
			return (true);
		if (vect[fig.getY(i)][fig.getX(i)] == BORDER)
			return (true);
		if (fig.getX(i) <= 0)
			return (true);
		if (fig.getX(i) >= WIDTH - 1)
			return (true);
		if (fig.getY(i) < 0)
			return (true);
		if (vect[fig.getY(i)][fig.getX(i)] == FIGURE)
			return (true);
	}
	return (false);
}

void Map::fixed(Figure& fig)
{
	for (int i = 0; i < fig.getSize(); i++)
		vect[fig.getY(i)][fig.getX(i)] = FIGURE;
}

bool Map::shiftLeftFig(Figure& fig)
{
	if (isCollision2(fig))
	{
		fig.moveLeft();
		if (isCollision2(fig))
		{
			fig.moveLeft();
			if (isCollision2(fig))
				return (false);
		}
	}
	return (true);
}

bool Map::shiftRightFig(Figure& fig)
{
	if (isCollision2(fig))
	{
		fig.moveRight();
		if (isCollision2(fig))
		{
			fig.moveRight();
			if (isCollision2(fig))
				return (false);
		}
	}
	return (true);
}

Game::Game()
{

}

void Game::hideCursor()
{
	void *handle = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO structCursorInfo;
	GetConsoleCursorInfo(handle, &structCursorInfo);
	structCursorInfo.bVisible = FALSE;
	SetConsoleCursorInfo(handle, &structCursorInfo);
}

void Game::incScore(int lines)
{
	switch (lines)
	{
	case 0:
		break;
	case 1:
		score = score + 1;
		break;
	case 2:
		score = score + 3;
		break;
	case 3:
		score = score + 5;
		break;
	case 4:
		score = score + 15;
		break;
	default:
		score = score + 20;
		break;
	}
}

void Game::showScore()
{
	gotoxy(13, 0);
	cout << "score: " << score;
}

void Game::gameOver()
{
	gotoxy(1, 9);
	setColor(BLACK, RED);
	cout << "GAME OVER!" << endl;
	system("pause");
}

int Game::run()
{
	Map map;
	map.initVect(WIDTH, HEIGHT);
	map.showField();
	showScore();
	Figure fig;
	fig.spawn();
	int ch = 0;
	int x = 5;
	int y = 5;
	int levelLines = 0;
	while (true)
	{
		while (!_kbhit()) //returns true if button was klicked
		{
			fig.hide();
			if (fig.allowMove())
				fig.moveDown();
			if (map.isCollision(fig))
			{
				fig.moveUp();
				map.fixed(fig);
				fig.show();
				incScore(map.deleteLines(WIDTH));
				map.showField();
				fig.spawn();
				if (map.isCollision2(fig))
				{
					fig.show();
					this->gameOver();
					return 0;
				}
				showScore();
			}
			fig.show();
			Sleep(SLEEP_MAIN_LOOP);
		}
		ch = _getch(); //returns console symbol
		/*if (ch == 224) //was used to detect codes of special buttons
		{
			ch = _getch();
			gotoxy(20, 20);
			cout << ch;
		}*/
		switch (ch)
		{
		case 77: //right
			fig.hide();
			fig.moveRight();
			if (map.isCollision(fig))
				fig.moveLeft();
			break;
		case 32: //rotace
			fig.hide();
			fig.save();
			fig.rotateS();
			if (!map.shiftLeftFig(fig))
			{
				fig.undo();
				fig.rotateS();
				if (!map.shiftRightFig(fig))
					fig.undo();
			}
			break;
		case 75: //left
			fig.hide();
			fig.moveLeft();
			if (map.isCollision(fig))
				fig.moveRight();
			break;
		case 72: //rotace
			fig.hide();
			fig.save();
			fig.rotateU();
			if (!map.shiftLeftFig(fig))
			{
				fig.undo();
				fig.rotateU();
				if (!map.shiftRightFig(fig))
					fig.undo();
			}
			break;
		case 80:
			fig.hide();
			fig.moveDown();
			if (map.isCollision(fig))
				fig.moveUp();
		}
	}
	return 0;
}
