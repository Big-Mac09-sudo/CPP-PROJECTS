module;  // Global Module Fragment

#include <iostream>
#include <string>
#include <cmath>

export module PixelArtist;

import Utility;
import UJImage;


using namespace std;


export class PixelArtist{
	
	protected:
	/// instance variables
	UJImage* _image;   // forming composition (life-cycle management) relationship
	
	
	int distance(int p_row, int p_col, int center_row, int center_col);
	
	
	bool triangleSign(int px, int py, int ax, int ay, int bx, int by, int cx, int cy);
	
	
	public:
	/// constructors
	PixelArtist();  // default constructor
	~PixelArtist();   // destructor
	
	string generateImage() const;
	
	void drawCircle(int center_row, int center_col, int radius);
	void drawSquare(int sideLenght);
	void drawTriangle();
	
	void illustrateShape(ShapeType eType); 
	
	int getR() const;
	int getC() const;
};

PixelArtist::PixelArtist()
{
	_image = new UJImage;   // creating the instance of UJImage
	
}

  
void PixelArtist::illustrateShape(ShapeType eType) 
{ 
    switch(eType) 
    { 
        case CIRCLE: 
        { 
            drawCircle(_image->getRows() / 2, _image->getCols() / 2, _image->getCols() / 4); 
            break; 
        } 
        case SQUARE: 
        { 
            drawSquare(_image->getRows() / 2); 
            break; 
        } 
        case TRIANGLE: 
        { 
            drawTriangle(); 
            break; 
        } 
    } 
}

int PixelArtist::distance(int p_row, int p_col, int center_row, int center_col)
{
	return sqrt(pow(p_row - center_row, 2) + pow(p_col - center_col, 2));
}

void PixelArtist::drawCircle(int center_row, int center_col, int radius)
{
	for(int r = 0, rows = _image->getRows(); r < rows; r++) {
		for(int c = 0, cols = _image->getCols(); c < cols; c++) {
			if(distance(r, c, center_row, center_col) <= radius) {
				_image->setPixel(r, c, {255, 0, 0}); //{UJImage::MAX_PIXEL_VALUE, UJImage::MIN_PIXEL_VALUE, UJImage::MIN_PIXEL_VALUE});
			}
		}
	}
}

void PixelArtist::drawSquare(int sideLenght)
{
	
	int rows = _image->getRows();
	int cols = _image->getCols();
	
	int startRow = (rows - sideLenght) / 2;
	int startCol = (cols - sideLenght) / 2;
	
	for(int r = startRow; r < startRow + sideLenght; r++) {
		for(int c = startCol; c < startCol + sideLenght; c++) {
			
				_image->setPixel(r, c, {0, 0, 255}); //{UJImage::MIN_PIXEL_VALUE, UJImage::MIN_PIXEL_VALUE, UJImage::MAX_PIXEL_VALUE});
			
		}
	}
	
}

bool PixelArtist::triangleSign(int px, int py, int ax, int ay, int bx, int by, int cx, int cy)
{
	int D1 = (px - ax)*(by - ay) - (bx - ax)*(py - ay);
	int D2 = (px - bx)*(cy - by) - (cx - bx)*(py - by);
	int D3 = (px - cx)*(ay - cy) - (ax - cx)*(py - cy);
	
	bool hasNegative = (D1 < 0 || D2 < 0 || D3 < 0);
    bool hasPosetive = (D1 > 0 || D2 > 0 || D3 > 0);

    return !(hasNegative && hasPosetive);
}

void PixelArtist::drawTriangle()
{
	int rows = _image->getRows();
	int cols = _image->getCols();
	
	/// top vertix
	int ax = cols / 2;
	int ay = rows / 3;
	
	/// bottom left vertix
	int bx = cols / 3;
	int by = rows / 2 + ay;
	
	/// bottom right vertix
	int cx = ax + bx;
	int cy = by;
	
	for(int r = 0; r < rows; r++) {
		for(int c = 0; c < cols; c++) {
			
			if(triangleSign(c, r, ax, ay, bx, by, cx, cy)) {
				_image->setPixel(r, c, {0, 255, 0}); //{UJImage::MIN_PIXEL_VALUE, UJImage::MAX_PIXEL_VALUE, UJImage::MIN_PIXEL_VALUE});
			}
			
		}
	}
}

int PixelArtist::getR() const
{
	return _image->getRows();
}

int PixelArtist::getC() const
{
	return _image->getCols();
}

string PixelArtist::generateImage() const
{
	return _image->toPPM();  // delegation (the _image delegate the function (toPPM) to this function)
}

PixelArtist::~PixelArtist()
{
	delete _image;
}