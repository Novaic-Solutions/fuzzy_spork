/*
 * barteringImage.hpp
 *
 *  Created on: Feb 6, 2022
 *      Author: jbolt
 */
#ifndef LIFESKILLS_BARTERING_BARTERINGIMAGE_HPP_
#define LIFESKILLS_BARTERING_BARTERINGIMAGE_HPP_

#include <iostream>
#include <Windows.h>
#include <Imaging/gameImage.hpp>

using namespace std;


class BarterImage : public GameImage
{
	private:
		string itemGrade;
        string itemName;

	public:
        BarterImage (){};
        BarterImage (RECT searchArea, double thresh, string grade, string itemName);
        BarterImage (string imgName, double thresh, string grade,string itemName);
        BarterImage (RECT searchArea, string imgName, double thresh, string grade, string itemName);
		string getItemGrade();
        string getItemName();
        bool initialized = false;
};


#endif /* LIFESKILLS_BARTERING_BARTERINGIMAGE_HPP_ */
