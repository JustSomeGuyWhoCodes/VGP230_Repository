#include "AiSnake.h"
#include "raylib.h"
#include <time.h>
#include <queue>
#include <algorithm>
#include <iostream>
#include <stack>

void AiSnake::Main()
{
	Start();

	int width = COLS * NODE_SIZE;
	int height = ROWS * NODE_SIZE;

	InitWindow(width, height, "Ai Snake Game");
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


Node* findAnUnblockedNode (vector<vector<Node>>& grid)
{
	SetRandomSeed(time(0));
	int ranRow, randCol; // 3, 8

	do
	{
		ranRow = GetRandomValue(0, grid.size() - 1);
		randCol = GetRandomValue(0, grid[0].size() - 1);
	} while (grid[ranRow][randCol].blocked || grid[ranRow][randCol].startEnd);

	return &grid[ranRow][randCol];
}


void AiSnake::Start() 
{ 
	// populate the grid
	for (int row = 0; row < ROWS; row++)
	{
		vector<Node> rowNodes;
		float y = NODE_SIZE * row;
		for (int col = 0; col < COLS; col++)
		{
			float x = NODE_SIZE * col;
			Node node = Node (row, col, {x, y}, NODE_SIZE);
			rowNodes.push_back(node);
		}
		grid.push_back(rowNodes);
	}


	int blockedPercentage = grid.size() * grid[0].size() * 0.3; // 30% grid blocked
	
	for (int i = 0 ; i < blockedPercentage; i++)
		findAnUnblockedNode(grid)->blocked = true;



	start = findAnUnblockedNode(grid);
	start->fillColor = BLUE;
	start->startEnd = true;
	start->text = "S";

	end = findAnUnblockedNode(grid);
	end->fillColor = GREEN;
	end->startEnd = true;
	end->text = "E";


	DFS(start, end);
}

void AiSnake::Update() 
{ 
	frameCounter++;

	if (frameCounter % 5 == 0)
	{
		currentStep++;
	}


	for (Node* node : bfsTracedPath)
	{
		if (node->step <= currentStep)
		{
			node->fillColor = BfsColor;
			node->DrawPath();
		}
	}



	// go through the entire grid and draw each node
	for (int i =0; i < grid.size(); i++)
		for (int j = 0; j < grid[i].size(); j++)
			grid[i][j].Draw();
}


void AiSnake::BFS (Node* start, Node* end)
{
	std::queue<Node*> openSet;
	openSet.push(start);
	start->visited = true;

	start->step = 0;

	while (!openSet.empty())
	{
		Node* current = openSet.front();
		openSet.pop();

		if (current->row == end->row && current->col == end->col)
		{
			while (current != start)
			{
				bfsTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(bfsTracedPath.begin(), bfsTracedPath.end());

			return;
		}
	
		
		for (Node* neighbor : GetNeighbors(current))
		{
			if (!neighbor->visited && !neighbor->blocked)
			{
				neighbor->visited = true;
				neighbor->parent = current;

				// getting the step number
				neighbor->step = current->step + 1;


				// display the step number
				if (!neighbor->startEnd)
				{
					neighbor->text = std::to_string(neighbor->step);
				}



				openSet.push(neighbor);
			}
		}
	}

	std::cout << "No path found from start to end." << std::endl;
}

void AiSnake::DFS(Node* start, Node* end)
{
	std::stack<Node*> openSet;
	openSet.push(start);
	start->visited = true;

	start->step = 0;

	while (!openSet.empty())
	{
		Node* current = openSet.top();
		openSet.pop();

		if (current->row == end->row && current->col == end->col)
		{
			while (current != start)
			{
				bfsTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(bfsTracedPath.begin(), bfsTracedPath.end());

			return;
		}


		for (Node* neighbor : GetNeighbors(current))
		{
			if (!neighbor->visited && !neighbor->blocked)
			{
				neighbor->visited = true;
				neighbor->parent = current;

				// getting the step number
				neighbor->step = current->step + 1;


				// display the step number
				if (!neighbor->startEnd)
				{
					neighbor->text = std::to_string(neighbor->step);
				}



				openSet.push(neighbor);
			}
		}
	}

	std::cout << "No path found from start to end." << std::endl;
}



std::vector<Node*> AiSnake::GetNeighbors (Node* node)
{
	std::vector<Node*> neightbors;

	auto isWithinGrid = [&](int row, int col) -> bool
	{
		return row >= 0 &&
			   col >= 0 &&
			   row < ROWS &&
			   col < COLS;
	};

	if (isWithinGrid(node->row - 1, node->col))
		neightbors.push_back(&grid[node->row - 1][node->col]);
	
	if (isWithinGrid(node->row + 1, node->col))
		neightbors.push_back(&grid[node->row + 1][node->col]);
		
	if (isWithinGrid(node->row, node->col - 1))
		neightbors.push_back(&grid[node->row][node->col - 1]);

	if (isWithinGrid(node->row, node->col + 1))
		neightbors.push_back(&grid[node->row][node->col + 1]);

	return neightbors;
}