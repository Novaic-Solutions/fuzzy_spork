#include <Imaging/imageSearch.hpp>


//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//
// 				Used to check if the progress bar or overweight icon is showing.
//
//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
bool ImageSearch::checkImage(GameImage gameImg)
{
    //std::cout << "Check Image -- " << gameImg.getImageName().toStdString() << std::endl;
    //std::cout << gameImg.printAllInfo().toStdString() << std::endl << std::endl;

    bool Found;
    RECT searchArea = gameImg.getSearchArea();
    this->screen.captureScreenMat(searchArea);

    //----------------------------------------------------------------
    // Shows the section of the screen it is currently searching
    //----------------------------------------------------------------
    Mat img_display = this->screen.getScreenCapture();
    imwrite("D:\\myimage.png", img_display);
    Mat imgTemplate = gameImg.getCvObject();
    //cout << "Caaaaaaaaaaaaaap" << endl;
    //this->uiManager.setImageTemplate(img_display);
    //this->uiManager.setImageFound(imgTemplate);
    //
    // SOME PROBLEM WITH THE IMAGE LABEL SETTING SHIT.... CAUSING IT TO BARF OUT
    //this->ui_output->setImageTemplate(img_display);
    //this->ui_output->setImageFound(imgTemplate);

    //cout << "Doin some shit" << endl;

    int result_cols = img_display.cols - imgTemplate.cols +1;
    int result_rows = img_display.rows - imgTemplate.rows +1;
    double minVal;
    double maxVal;
    Point minLoc;
    Point maxLoc;

    //this->screen.getScreenCapture().copyTo(img_display);

    result.create(result_rows, result_cols, CV_32FC1);
    matchTemplate(img_display, imgTemplate, result, matchMethod);
    minMaxLoc( result, &minVal, &maxVal, &minLoc, &maxLoc, Mat() );

    std::cout << gameImg.getImageName().toStdString() << " minVal: " << minVal << std::endl;

    //cout << "Scren Mat:    rows:" << img_display.rows <<" cols:" << img_display.cols <<endl;
    //cout << "Template Mat: rows:" << imgTemplate.rows <<" cols:" << imgTemplate.cols <<endl;
    //cout << minVal <<endl;

    if (minVal < gameImg.getThreshold())
    {
        Found = true;
    }
    else
    {
        Found = false;
    }

    return Found;
}

//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//
//
//
//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
bool ImageSearch::compareChanges(RECT searchArea, int delay, double threshold)
{
    bool change = false;
    double minVal;
    double maxVal;
    Point minLoc;
    Point maxLoc;

    this->screen.captureScreenMat(searchArea);
    Mat firstCap = this->screen.getScreenCapture();
    //this->uiManager.setImageTemplate(firstCap);

    Sleep(delay);

    this->screen.captureScreenMat(searchArea);
    Mat secondCap = this->screen.getScreenCapture();
    //this->uiManager.setImageFound(secondCap);

    result.create(secondCap.rows, secondCap.cols, CV_32FC1);
    matchTemplate(firstCap, secondCap, result, matchMethod);

    //normalize( result, result, 0, 1, NORM_MINMAX, -1, Mat() );

    minMaxLoc( result, &minVal, &maxVal, &minLoc, &maxLoc, Mat() );

    //std::cout << "Compare --- rMin -> " << minVal << "   Thresh -> " << threshold <<endl<<endl;

    if(minVal < threshold)
    {
        change=true;
        //cout << "ITS LESS THAN, FUCK RETURN TRUE DAMMIT" << endl;
    }
    return change;
}

//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//
// 				Search for an image using a template and return a point in which to click.
//
//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
POINT ImageSearch::findImage(GameImage gameImg, bool clickCoords)
{
    //std::cout << "Find Image -- " << gameImg.getImageName().toStdString() << std::endl;
    //std::cout << gameImg.printAllInfo().toStdString() << std::endl << std::endl;

    RECT searchArea = gameImg.getSearchArea();
    //cout << "Search Area: " << searchArea.left << "," << searchArea.top << "," << searchArea.right << "," << searchArea.bottom << endl;

    this->screen.captureScreenMat(searchArea);

    Mat img_display = this->screen.getScreenCapture();
    Mat imgTemplate = gameImg.getCvObject();

    //cout << "Scren Mat:    rows:" << img_display.rows <<" cols:" << img_display.cols <<endl;
    //cout << "Template Mat: rows:" << imgTemplate.rows <<" cols:" << imgTemplate.cols <<endl;

    int result_cols = img_display.cols - imgTemplate.cols +1;
    int result_rows = img_display.rows - imgTemplate.rows +1;
    double minVal;
    double maxVal;
    Point minLoc;
    Point maxLoc;
    POINT clickPoint;
    clickPoint.x = 0;
    clickPoint.y = 0;

    //Sleep(4000);
    result.create(result_rows, result_cols, CV_32FC1);

    matchTemplate(img_display, imgTemplate, result, matchMethod);

    //normalize( result, result, 0, 1, NORM_MINMAX, -1, Mat() );

    minMaxLoc( result, &minVal, &maxVal, &minLoc, &maxLoc, Mat() );

    //std::cout << "ImageName: " << gameImg.getImageName().toStdString() << std::endl;
    //std::cout << "Min Val: " << minVal << std::endl;
    //std::cout << "Max Val: " << maxVal << std::endl;
    //std::cout << "Threshold: " << gameImg.getThreshold() << std::endl;

    //this->uiManager.addOutput( "Min Val ----> "+to_string(minVal));
    //this->ui_output->setImageTemplate(img_display);
    //this->ui_output->setImageFound(imgTemplate);
    if (minVal < gameImg.getThreshold())
    {
        if(clickCoords)
        {
            clickPoint.x = searchArea.left + minLoc.x + imgTemplate.cols/2;
            clickPoint.y = searchArea.top +  minLoc.y + imgTemplate.rows/2;
        }
        else
        {
            clickPoint.x = searchArea.left + minLoc.x;
            clickPoint.y = searchArea.top + minLoc.y;
        }
    }

    //this->uiManager.addOutput("Click Point ---  x: " +to_string(clickPoint.x)+" y: "+to_string(clickPoint.y));
    return clickPoint;
}
