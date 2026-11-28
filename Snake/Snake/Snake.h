#include "raylib.h"
#include "raymath.h"

#include <utility>
#include <vector>
#include <tuple>

using namespace std;

class Snake
{
public:

#define TILE_SIZE 100

	static const int screenWidth = 1400;
	static const int screenHeight = 800;

	Vector2 borderGap = Vector2 { screenWidth % TILE_SIZE,
	 							  screenHeight % TILE_SIZE};

	int maxRow = (int)(screenWidth / TILE_SIZE) - 1;
	int maxCol = (int)(screenHeight / TILE_SIZE) - 1;
	
	Vector2 min = Vector2 {borderGap.x / 2, borderGap.y / 2};
	Vector2 max = Vector2 {screenWidth - borderGap.x / 2,
							screenHeight - borderGap.y / 2};


	Vector2 indexToScreen (bool random = false, int r = -1, int c = -1)
	{
		tuple <int, int> rowCol {0, 0};
		// int (row, col);
		if (random)
		{
			get<0>(rowCol) = GetRandomValue(0, maxRow);
			get<1>(rowCol) = GetRandomValue(0, maxCol);
		}
		else 
		{
			get<0>(rowCol) = r;
			get<1>(rowCol) = c;
		}


		if (get<0>(rowCol) > maxRow || get<1>(rowCol) > maxCol || get<1>(rowCol) < 0 || get<1>(rowCol) < 0) 
			return Vector2 { 0, 0};

		float x = min.x + get<0>(rowCol) * TILE_SIZE;
		float y = min.y + get<1>(rowCol) * TILE_SIZE;

		return Vector2 { x, y };
	}



	struct Line
	{
		Vector2 start, end;

		Line (Vector2 s, Vector2 e)
		{
			this->start = s;
			this->end = e;
		}

		void Draw () 
		{ 
			DrawLineV(start, end, GRAY); 
		}
	};

	vector<Line> grid;


	struct Piece
	{
		Vector2 position; // top left
		Vector2 size = Vector2 { TILE_SIZE, TILE_SIZE };
		Color color;

		void Draw ()
		{
			DrawRectangleV(position, size, color);
		}
	};

	vector<Piece> player;
	Vector2 speed = Vector2 {0, TILE_SIZE};
	int frameCount = 0;
	
	Piece fruit;



	void Main(); // the Raylib stuff
	void Start(); // where starting stuff goes
	void Update(); // frame by frame calculation

};