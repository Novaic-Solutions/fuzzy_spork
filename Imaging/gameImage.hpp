/*
 * gameImage.hpp
 *
 *  Created on: Jul 16, 2021
 *      Author: jbolt
 */
#ifndef IMAGING_GAMEIMAGE_HPP_
#define IMAGING_GAMEIMAGE_HPP_

#include <string>
#include <iostream>
#include <QString>
#include <QList>
#include <QPixmap>
#include <windows.h>
#include <iostream>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <opencv2/core.hpp>


using namespace cv;


//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
class GameImage
{
	private:
        QString imageName;
        QString itemName;
        QString imagePath;
		double matchThreshold;
		RECT searchArea;
		RECT dimensions;
        bool initStatus;
		Mat cvObject;

		void setDimensions();
        void setName(QString imagePath);

	public:
        GameImage();
        GameImage(const GameImage &other);
        GameImage(RECT searchArea, double thresh);
        GameImage(QString imgName, double thresh);
        GameImage(RECT searchArea, QString imgName, double thresh);
        GameImage(RECT searchArea, QString imgName, QString itemName, double thresh);

		void setSearchArea(LONG left, LONG top, LONG right, LONG bottom);
		void setSearchArea(RECT searchArea);
        void setImageName(QString imgName);
		void setThreshold(double thresh);
        QString printDimensions();
        QString printAllInfo();
        QString cvObjectDimensions();

        QString getImageName();
        // could be problematic as this is also defined inside of the bartering image class
        QString getItemName();
		double getThreshold();
		RECT getSearchArea();
		RECT getDimensions();
		Mat getCvObject();
        QPixmap getPixelMap();
		POINT getCenterPoint();
        bool getInitStatus();

		static RECT createSearchArea(int left, int top, int right, int bottom);
};


#endif /* IMAGING_GAMEIMAGE_HPP_ */
