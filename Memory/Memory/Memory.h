#include <vector>
#include "raylib.h"
#include "MemoryTile.h"
#include <string>
using namespace std;

class Memory
{
public:

#define GAP 24 // arbitrary
#define WAIT_TIME 0.5


	vector<MemoryTile> tiles;
	vector<Texture2D> images;
	int widthHeight = 800;
	int gridSize = 4;
	int panelWidth = 280;

	MemoryTile* tile1 = nullptr;
	MemoryTile* tile2 = nullptr;

	bool compareMode = false;
	bool imageMode = false;
	float timeOfSecondLick = -1.0f; // this is when the second click landed

	void Main(); // the Raylib stuff
	void Start(); // where starting stuff goes
	void Update(); // frame by frame calculation

	void Reset();
	void Restart();
	void ChangeGridSize(int newSize);
	bool Button(Rectangle rect, string text);
	void LoadImages();
	void UnloadImages();
};