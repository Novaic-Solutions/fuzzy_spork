#include <windows.h>
#include <Imaging/screenImage.hpp>

void ScreenImage::screenCapDimenstions()
{
    std::cout << "Screen Capture Dimensions:::" << std::endl;
    std::cout << "rows:   " << this->screenCapture.rows << std::endl;
    std::cout << "cols:    " << this->screenCapture.cols << std::endl;
}

//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888

Mat ScreenImage::getScreenCapture()
{
    return this->screenCapture;
}

//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//				Captures the screen and returns a compatible image for use with opencv
//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888

void ScreenImage::captureScreenMat(RECT windowsize){

    HWND hwnd = GetDesktopWindow();
    HDC hwindowDC,hwindowCompatibleDC;

    int srcheight,srcwidth;
    HBITMAP hbwindow;
    Mat src;
    Mat convertedSrc;
    BITMAPINFOHEADER  bi;

    hwindowDC = GetDC(hwnd);
    hwindowCompatibleDC = CreateCompatibleDC(hwindowDC);
    SetStretchBltMode(hwindowCompatibleDC,COLORONCOLOR);

    srcheight = windowsize.bottom;
    srcwidth = windowsize.right;

    src.create(srcheight,srcwidth,CV_8UC4);

    // create a bitmap
    hbwindow = CreateCompatibleBitmap( hwindowDC, srcwidth, srcheight);
    bi.biSize = sizeof(BITMAPINFOHEADER);    //http://msdn.microsoft.com/en-us/library/windows/window/dd183402%28v=vs.85%29.aspx
    bi.biWidth = srcwidth;
    bi.biHeight = -srcheight;  //this is the line that makes it draw upside down or not
    bi.biPlanes = 1;
    bi.biBitCount = 32;
    bi.biCompression = BI_RGB;
    bi.biSizeImage = 0;
    bi.biXPelsPerMeter = 0;
    bi.biYPelsPerMeter = 0;
    bi.biClrUsed = 0;
    bi.biClrImportant = 0;


    //std::cout << std::endl << "---------- ScreenCap -----------" << std::endl << "width: " << srcwidth << std::endl << "height: " << srcheight << std::endl;
    //std::cout << "cols: " << src.cols << std::endl << "rows: " << src.rows << std::endl;
    //std::cout << "top: " << windowsize.top << std::endl << "left: " << windowsize.left << std::endl << std::endl;


    // use the previously created device context with the bitmap
    SelectObject(hwindowCompatibleDC, hbwindow);

    // copy from the window device context to the bitmap device context
    StretchBlt( hwindowCompatibleDC, 0, 0, srcwidth, srcheight, hwindowDC, windowsize.left, windowsize.top, srcwidth, srcheight, SRCCOPY); //change SRCCOPY to NOTSRCCOPY for wacky colors !
    GetDIBits(hwindowCompatibleDC,hbwindow,0,srcheight,src.data,(BITMAPINFO *)&bi,DIB_RGB_COLORS);  //copy from hwindowCompatibleDC to hbwindow

    // avoid memory leak
    DeleteObject (hbwindow); DeleteDC(hwindowCompatibleDC); ReleaseDC(hwnd, hwindowDC);

    cvtColor(src, convertedSrc, COLOR_BGRA2BGR);
    this->screenCapture = convertedSrc;
    //imwrite("D://myimage.png", convertedSrc);
}
