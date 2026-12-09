module;  // Global Module Fragment

#include <cstdlib>
#include <iostream>
#include <string>
#include <sstream>

export module UJImage;

import Utility;

using namespace std;

export class UJImage{
	
	private:
	/// instance variables
	int _rows;
	int _cols;
	RGBpixel _color;
	Canvas _canvas;
	
	// class constants
	static constexpr int DEFAULT_ROWS = 1'000;
	static constexpr int DEFAULT_COLS = 1'000;
	static constexpr RGBpixel DEFAULT_COLOR = {255, 255, 255};
	static constexpr int MIN_PIXEL_VALUE = 0;
	static constexpr int MAX_PIXEL_VALUE = 255;
	
	// helper methods
	void allocMem(int rows, int cols, RGBpixel color);  // allocating memory frm the heap
	void dealloc();   // deletion of allocated memory
	
	void enforceRange(int value, int minValue, int maxValue);
	
	public:
	/// constructors
	UJImage();   // default constructor
	UJImage(int rows, int cols, RGBpixel color);  // parameterised constructor
	UJImage(const UJImage& OtherObj);   // copy conctructor
	~UJImage();   // destructor
	
	// setters / mutators
	void setPixel(int row, int col, RGBpixel color);
	
	
	// Accessers / getters
	int getRows() const;
	int getCols() const;
	const RGBpixel& getPixel(int row, int col) const;
	
	// main functionalities
	string toPPM() const;
	
};


// constructor chaining (chaining parameterised constructor to the default constructor)
UJImage::UJImage()
   : UJImage(DEFAULT_ROWS, DEFAULT_COLS, DEFAULT_COLOR)     /// delegation (in other terms)
{
	/// the contents of the parameterised constructor will be pasted here
}

void UJImage::allocMem(int rows, int cols, RGBpixel color)
{
	// ENSURE THE ROWS AND COLUMNS RECEIVED ARE VALID
	enforceRange(rows, 5, DEFAULT_ROWS);
	enforceRange(cols, 5, DEFAULT_COLS);
	
	_rows = rows;
	_cols = cols;
	
    _canvas = new ROW[_rows];  /// setting blocks for rows
	
	for(int r = 0; r < _rows; r++) {
		
		_canvas[r] = new RGBpixel[_cols];   /// setting blocks for columns of each row
		for(int c = 0; c < _cols; c++) {
			
			_canvas[r][c] = color;  /// finally setting the color.(this migt be default color)
		}
	}
}

UJImage::UJImage(int rows, int cols, RGBpixel color)
{
	_color = color;
	allocMem(rows, cols, color);
}

void UJImage::setPixel(int row, int col, RGBpixel color)
{
	_canvas[row][col] = color;
}

int UJImage::getRows() const
{
	return _rows;
}

int UJImage::getCols() const
{
   return _cols;	
}

const RGBpixel& UJImage::getPixel(int row, int col) const
{
	return _canvas[row][col];
}

UJImage::UJImage(const UJImage& OtherObj)
   : UJImage(OtherObj._rows, OtherObj._cols, OtherObj._color)
{
	// making a deep copy
	for(int r = 0; r < _rows; r++) {
		for(int c = 0; c < _cols; c++) {
			_canvas[r][c] = OtherObj._canvas[r][c];
		}
	}
}

void UJImage::enforceRange(int value, int minValue, int maxValue)
{
	if( value < minValue || value > maxValue) {
		cerr << "the value " << value << " must be between range of " << "[" << minValue << ", " << maxValue << "]" << endl;
		exit(ERROR_RANGE);
	}
	
}

string UJImage::toPPM() const
{
	stringstream sstoPPM;  /// creating a stream in order to insert bunch of characters
	
	// header
	sstoPPM << "P3" << endl
	        << _cols << " " << _rows << endl
			<< MAX_PIXEL_VALUE << endl;
			
	for(int r = 0; r < _rows; r++) {
		for(int c = 0; c < _cols; c++) {
			
			sstoPPM << _canvas[r][c].red << " "
			        << _canvas[r][c].green << " "
					<< _canvas[r][c].blue << " ";
		}
		sstoPPM << endl;
	}		
	
	return sstoPPM.str();  // we tag along the function str(), since this function must always return a single string
}

void UJImage::dealloc()
{
	if(_canvas != nullptr) {
		
		for(int r = 0; r < _rows; r++) {
			delete[] _canvas[r]; // deleting column blocks of each row
		}
		
		delete[] _canvas;  // deleting the block of rows themselves
		_canvas = nullptr; // setting the pointer to nothing(nothing), thus preventing dangling pointer
	}
}

UJImage::~UJImage()
{
	dealloc();
}