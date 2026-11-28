#include "Snake.h"
#include "raylib.h"

void Snake::Main()
{
	Start();
	InitWindow(screenWidth, screenHeight, "Snake Game");
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);
		Update();
		EndDrawing();
	}

	CloseWindow();
}

void Snake::Start() 
{
	// Vertical lines
	for (int i = 0; i < screenWidth / TILE_SIZE + 1; i++)
	{
		float x = min.x + TILE_SIZE * i;
		Vector2 s = Vector2 {x, min.y};
		Vector2 e = Vector2 {x, max.y};
		Line line = Line (s, e);
		grid.push_back(line);
	}

	// Horizontal lines
	for (int i = 0; i < screenHeight / TILE_SIZE + 1; i++)
	{
		float y = min.y + TILE_SIZE * i;
		Vector2 s = Vector2 {min.x, y};
		Vector2 e = Vector2 {max.x, y};
		Line line = Line (s, e);
		grid.push_back(line);
	}

	// Player
	Piece head;
	head.color = DARKBLUE;
	
	Vector2 randomPosition = indexToScreen(true);

	head.position = randomPosition;
	player.push_back(head);


	fruit.color = YELLOW;
	fruit.position = indexToScreen(true); // it shouldn't be where the head or any pieces of the tale are
}
void Snake::Update() 
{ 
	frameCount ++;

	if (IsKeyPressed((KEY_DOWN)) && speed.y == 0)
	{
		speed = Vector2 {0, TILE_SIZE};
	}
	if (IsKeyPressed((KEY_UP)) && speed.y == 0)
	{
		speed = Vector2 {0, -TILE_SIZE};
	}
	if (IsKeyPressed((KEY_RIGHT)) && speed.x == 0)
	{
		speed = Vector2 {TILE_SIZE, 0};
	}
	if (IsKeyPressed((KEY_LEFT)) && speed.x == 0)
	{
		speed = Vector2 {-TILE_SIZE, 0};
	}


	// player is a vector
	// of pieces, it's got a head and tail (that we don't have just yet)

	if (frameCount % 20 == 0)
	{
		for (int i = player.size() -1; i > 0; i--)
		{
			player[i].position = player[i-1].position;
		}
		// moved the head
		player[0].position += speed;


		if (player[0].position == fruit.position) // ran into a fruit
		{
			Piece tail;
			tail.color = BLUE;
			tail.position = player[player.size() - 1].position;
			player.push_back(tail);
			fruit.position = indexToScreen(true); // it shouldn't be where the head or any pieces of the tale are
		}
	}
	// 0, 1, 2, 3, 4, 5, 6





	for (Piece p : player)
		p.Draw();

	fruit.Draw();

	for (Line l : grid)
		l.Draw();
}