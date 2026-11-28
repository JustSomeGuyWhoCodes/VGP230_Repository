#include "raylib.h"
#include <string>


enum MemoryTileStatus
{
	Hidden,
	Flipped,
	Matched
};




using namespace std;


class MemoryTile
{
public:

	// x, y, width, height
	Rectangle rect;
	int number = 13; // random number, will be changed
	MemoryTileStatus status = Hidden;

	// collumn, row, size (how big object is), grid size
	MemoryTile(float x, float y, float size, float num);

	// void Draw(); // old
	void Draw(bool imageMode, Texture2D image); // new, so we can pass in mode and texture for drawing



};