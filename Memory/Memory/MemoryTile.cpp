#include "MemoryTile.h"

#include <string>


MemoryTile::MemoryTile(float x, float y, float size, float num)
{
	// constructor
	rect = Rectangle{ x, y, size, size };
	this->number = num;
}

void MemoryTile::Draw(bool imageMode, Texture2D image) {
	int txtHeight = 40; // font size anyways
	string txt = "?";
	Color tileColor = ORANGE;
	
	switch (status)
	{
	case Hidden:
		break;
	case Flipped:
		tileColor = WHITE;
		txt = std::to_string(number);
		break;
	case Matched:
		tileColor = GREEN;
		txt = std::to_string(number);
		break;
			
	}
	DrawRectangleRounded(rect, 0.25, 12, tileColor);

	if (imageMode && status != Hidden) // image mode being true means use images and not numbers
	{
		Rectangle source = {
			0, 
			0, 
			(float)image.width,
			(float)image.height
		};


		float padding = 8.0f;

		Rectangle destination = {
			rect.x + padding,
			rect.y + padding,
			rect.width - padding * 2,
			rect.height - padding * 2
		};


		DrawTexturePro(image, //texture we're drawing 
			source, // which 
			destination, // uses this rectangle to use it's x and y post as well as width and height for drawing and resizing the image, added extra space for seeing green background
			Vector2{ 0, 0 }, // the origin, using 0,0 so the image's top left corner will align with with the tile's top left corner
			0, // rotation in degrees
			WHITE); // color, white means original without tinting
		// lets us resuze a texture when drawing it
	
		return; // return early so we dont draw the number on top of the image
	}



	int txtWidth = MeasureText(txt.c_str(), txtHeight);
	Vector2 txtOrigin
	{
		rect.x + rect.width / 2 - (float)txtWidth / 2,
		rect.y + rect.height / 2 - (float)txtHeight / 2
	};
	// above is like getting int txtx and int txt y and putting those in the below instead of textOrigin. x and .y
	DrawText(txt.c_str(), txtOrigin.x, txtOrigin.y, txtHeight, BLACK);
}