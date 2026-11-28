#include "Memory.h"
#include <algorithm>
#include "raylib.h"
#include <vector>

void Memory::Main()
{
	Start();
	//InitWindow(widthHeight, widthHeight, "Memory Game");
	InitWindow(widthHeight + panelWidth, widthHeight, "Memory Game"); // added panel size for UI
	LoadImages();
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(GRAY);
		Update();
		EndDrawing();
	}


	UnloadImages();
	CloseWindow();
}

void Memory::Start()
{
	int x = GAP;
	int y = GAP;
	int size = 200; // since width and height are the same number cause its a square

	int widthForTiles = widthHeight - (gridSize + 1) * GAP;
	size = widthForTiles / gridSize;

	vector <int> numbers;
	for (int i = 0; i < gridSize * gridSize / 2; i++)
	{
		numbers.push_back(i);
		numbers.push_back(i);
	}

	// 1,1, 2,2 3,3, 4,4 5,5 6,6 7,7 8,8
	// this is the array at this point

	for (int c = 0; c < gridSize; c++)
	{
		for (int r = 0; r < gridSize; r++)
		{
			int randIndex = rand() % numbers.size(); // numbers from 0 -15

			int n = numbers[randIndex];


			MemoryTile tile = MemoryTile(x, y, size, n);
			tiles.push_back(tile);
			numbers.erase(numbers.begin() + randIndex);
			x += GAP + size;
		}
		y += GAP + size;
		x = GAP;
	}

}


void Memory::Update()
{


	/*
	
	if (IsKeyPressed(KEY_R))
	{
		Reset();
	}

	if (IsKeyPressed(KEY_T))
	{
		Restart();
	}
	if (IsKeyPressed(KEY_ONE))
	{
		ChangeGridSize(2);
	}
	else if (IsKeyPressed(KEY_TWO))
	{
		ChangeGridSize(4);
	}
	else if (IsKeyPressed(KEY_THREE))
	{
		ChangeGridSize(6);
	}

	*/
	// above is how we did and tested stuff before buttons, but still nice to keep
	

	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !compareMode)
	{
		for (int i = 0; i < tiles.size(); i++)
		{
			if (CheckCollisionPointRec(GetMousePosition(), tiles[i].rect))
			{
				if (tiles[i].status != Hidden)
				{
					break;
				}
				
				tiles[i].status = Flipped;

				if (tile1 == nullptr) // so there is no tile one just yet
				{
					tile1 = &tiles[i]; // this was the first click
				}
				else // there's been a LClick before, this is the 2nd tile
				{
					tile2 = &tiles[i];
					// not, let's compare them against each other
					compareMode = true;
					timeOfSecondLick = GetTime(); // reigister it was now that we clicked the second time
				}
				
				break; // b/c if we landed on a tile, there is no way we would land on another
			}
		}
	}

	if (compareMode)
	{
		if (GetTime() > timeOfSecondLick + WAIT_TIME)
		{
			if (tile1->number == tile2->number) // match
			{
				tile1->status = tile2->status = Matched;
			}
			else
			{
				tile1->status = tile2->status = Hidden;
			}
			tile1 = tile2 = nullptr;
			compareMode = false;
		}
		
	}
	

	for (MemoryTile tile : tiles)
	{
		tile.Draw(imageMode, images[tile.number]); // passes in mode used, and uses the tile's own number as an index for the images vector
	}

	// for drawing UI
	DrawRectangle(widthHeight, 
		0, 
		panelWidth,
		widthHeight, 
		DARKGRAY);

	DrawText("Controls", 
		widthHeight + 20,
		20, 
		30, 
		WHITE);


	if (Button(Rectangle{ (float)widthHeight + 20, 80, 240, 50 }, "Reset"))
	{
		Reset();
	}
	if (Button(Rectangle{ (float)widthHeight + 20, 150, 240, 50 }, "Restart"))
	{
		Restart();
	}

	if (Button(Rectangle{ (float)widthHeight + 20, 250, 240, 50 }, "2x2"))
	{
		ChangeGridSize(2);
	}

	if (Button(Rectangle{ (float)widthHeight + 20, 320, 240, 50 }, "4x4"))
	{
		ChangeGridSize(4);
	}

	if (Button(Rectangle{ (float)widthHeight + 20, 390, 240, 50 }, "6x6"))
	{
		ChangeGridSize(6);
	}

	if (Button(Rectangle{ (float)widthHeight + 20, 490, 240, 50 },
		"Switch Mode"))
	{
		imageMode = !imageMode;
	}

	DrawText(imageMode ? "Mode: OoT" : "Mode: Numbers",
		widthHeight + 20, 
		560,
		25, 
		WHITE);
}

void Memory::Reset()
{
	for (MemoryTile& tile : tiles)
	{
		tile.status = Hidden;
	}

	tile1 = nullptr;
	tile2 = nullptr;
	compareMode = false;
	timeOfSecondLick = -1.0f;
}

void Memory::Restart()
{
	Reset(); // so tiles 1 and 2 arent left pointing at deleted tiles
	tiles.clear();
	Start();
}

void Memory::ChangeGridSize(int newSize)
{
	gridSize = newSize;
	Restart();
}


bool Memory::Button(Rectangle rect, string text)
{
	// rectangle is not drawn yet but still exists in memory if rectangle is created in the function arguments
	bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);

	Color buttonColor = LIGHTGRAY;

	if (hovered)
	{
		buttonColor = GRAY;
	}

	DrawRectangleRounded(rect, 0.2f, 10, buttonColor);

	int fontSize = 25;
	int textWidth = MeasureText(text.c_str(), fontSize);

	DrawText(text.c_str(),
		rect.x + (rect.width - textWidth) / 2,
		rect.y + (rect.height - fontSize) / 2,
		fontSize, BLACK);

	return hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}


// above return is doing this
/*
if (hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
{
	return true;
}
else
{
	return false;
}

*/




void Memory::LoadImages()
{
	images.push_back(LoadTexture("PNGs/Adult1.png"));
	images.push_back(LoadTexture("PNGs/Adult2.png"));
	images.push_back(LoadTexture("PNGs/Child1.png"));
	images.push_back(LoadTexture("PNGs/Child2.png"));
	images.push_back(LoadTexture("PNGs/Cuccoo.png"));
	images.push_back(LoadTexture("PNGs/Darunia.png"));
	images.push_back(LoadTexture("PNGs/Epona.png"));
	images.push_back(LoadTexture("PNGs/Ganon.png"));
	images.push_back(LoadTexture("PNGs/Impa.png"));
	images.push_back(LoadTexture("PNGs/Malon.png"));
	images.push_back(LoadTexture("PNGs/Nabooru.png"));
	images.push_back(LoadTexture("PNGs/Navi.png"));
	images.push_back(LoadTexture("PNGs/Owl.png"));
	images.push_back(LoadTexture("PNGs/Ruto.png"));
	images.push_back(LoadTexture("PNGs/Saria.png"));
	images.push_back(LoadTexture("PNGs/Sheik.png"));
	images.push_back(LoadTexture("PNGs/Slingshot.png"));
	images.push_back(LoadTexture("PNGs/Zelda.png"));
}


// not really necessary for this project, but down the line, in bigger things, is, and so is good practice to do starting now
void Memory::UnloadImages()
{
	for (Texture2D image : images)
	{
		UnloadTexture(image);
	}

	images.clear();
}