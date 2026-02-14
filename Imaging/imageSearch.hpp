/*
 *
 * imageSearch.hpp
 *
 *  Created on: May 5, 2021
 *      Author: jbolt
 */
#ifndef IMAGING_IMAGESEARCH_HPP_
#define IMAGING_IMAGESEARCH_HPP_

#include <windows.h>
#include <stdexcept>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <opencv2/core.hpp>
#include "gameImage.hpp"
#include "screenImage.hpp"


using namespace cv;


class ImageSearch
{
	private:
		Mat result;
		int matchMethod = TM_SQDIFF_NORMED;
		ScreenImage screen = ScreenImage();

	public:

        ImageSearch(){};
		bool checkImage(GameImage img);
		bool compareChanges(RECT searchArea, int delay, double threshold);
		POINT findImage(GameImage img, bool clickCoords);

};



#endif /* IMAGING_IMAGESEARCH_HPP_ */
