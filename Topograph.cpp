#include "Topograph.h"
#include <iostream>
#include <fstream>
#include <cctype>
#include <string>
#include <vector>
//Used to get pi for color
#define _USE_MATH_DEFINES
#include <math.h>

using namespace std;

//RGB limits
const double RGB_MAX = 255, RGB_MIN = 0;
//Unit Circle limits
const double UC_MAX = M_PI / 2, UC_MIN = 0;

//Constructor -- Accepts filename string
Topograph::Topograph(string filename) 
{
	width = 0, height = 0, min = 0, max = 0;

	//Open file
	ifstream data(filename);
	if (data) //If file opens
	{
		string inputLine;

		//Read first line
		getline(data, inputLine, '\n');

		//Step through line -- If character is alphabet then replace with space
		for (int inputChar1 = 0; inputChar1 < inputLine.size(); inputChar1++)
		{
			if (isalpha(inputLine.at(inputChar1)))
				inputLine.replace(inputChar1, 1, " ");
		}
		width = stoi(inputLine);

		cout << "Width: " << width << endl;

		//Repeat to get height/rows

		getline(data, inputLine, '\n');

		for (int inputChar2 = 0; inputChar2 < inputLine.size(); inputChar2++)
		{
			if (isalpha(inputLine.at(inputChar2)))
				inputLine.replace(inputChar2, 1, " ");
		}
		height = stoi(inputLine);

		cout << "Height: " << height << endl;

		//Resize vector
		v.resize(height);
		for (int i = 0; i < height; i++)
			v[i].resize(width, 0.0);


		//Continue file until value before topographic data
		bool findStart = false;
		while (!findStart)
		{
			getline(data, inputLine, '\n');
			if (inputLine.at(0) == 32)
				findStart = true;
		}

		//Populate vector
		for (int y = 0; y < height; y++)
		{
			for (int x = 0; x < width; x++)
			{
				getline(data >> ws, inputLine, ' ');
				v[y][x] = stod(inputLine);
				if (v[y][x] == -999999)
					v[y][x] = -3.0;

			}
		}

		//close file
		data.close();

		//Find and set min/max
		findMin();
		findMax();
		cout << "Min value: " << min << endl
			<< "Max value : " << max << endl;
	}
}

//Find minimum value within 2d vector
void Topograph::findMin()
{
	//Set to first value
	double foundMin = v[0][0];
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			//If value is less than foundMin then set foundMin to it
			if (v[y][x] < foundMin)
				foundMin = v[y][x];
		}
	}
	//set min
	min = foundMin;
}

//Find maximum value within 2d vector
void Topograph::findMax()
{
	double foundMax = v[0][0];
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			//If value is greater than foundMax then set foundMax to it
			if (v[y][x] > foundMax)
				foundMax = v[y][x];
		}
	}
	//set max
	max = foundMax;
}

//Find grey value of current spot
double Topograph::mapRange(double n, double fromLow, double fromHigh, double toLow, double toHigh)
{
	double greyValue = 0;
	//greyValue is equal to what percent 'n' is from the distance of *fromLow* and *fromHigh* multiplied by the distance between *toLow* and *toHigh*
	greyValue = ((n - fromLow) / (fromHigh - fromLow) * (toHigh - toLow) + toLow);

	return greyValue;
}

void Topograph::drawMap(Picture& pic)
{
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{

			//Find grey value to set pixel to
			int value = mapRange(v[y][x], min, max, RGB_MIN, RGB_MAX);
			pic.set(x, y, value, value, value);
		}
	}
}

void Topograph::drawMapColor(Picture& pic)
{
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{


			//Find colored value to set pixel to
			int red = sin(mapRange(v[y][x], min, max, UC_MIN, UC_MAX)) * 255;
			int green = sin(2 * (mapRange(v[y][x], min, max, UC_MIN, UC_MAX))) * 255;
			int blue = pow(cos(mapRange(v[y][x], min, max, UC_MIN, UC_MAX)), 3) * 255;
			pic.set(x, y, red, green, blue);
		}
	}
}

void Topograph::drawMapColorTrans(Picture& pic)
{
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{


			//Find colored value to set pixel to
			int red = sin(mapRange(v[y][x], min, max, UC_MIN, UC_MAX)) * 255;
			int green = sin(2 * (mapRange(v[y][x], min, max, UC_MIN, UC_MAX))) * 255;
			int blue = (pow(cos(mapRange(v[y][x], min, max, UC_MIN, UC_MAX)), 3)) / 2 * 255;
			pic.set(x, y, red, green, blue, 128);
		}
	}
}

void Topograph::overlay(Picture& basePic, Picture& overlayPic)
{
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			int overlayRed = ((overlayPic.red(x, y) * 0.5) + basePic.red(x, y) * 0.5);
			int overlayGreen = ((overlayPic.green(x, y) * 0.5) + basePic.green(x, y) * 0.5);
			int overlayBlue = ((overlayPic.blue(x, y) * 0.5) + basePic.blue(x, y) * 0.5);
			basePic.set(x, y, overlayRed, overlayGreen, overlayBlue);
		}
	}
}