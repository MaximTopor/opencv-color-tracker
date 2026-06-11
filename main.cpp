#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main()
{
    VideoCapture cap(0, CAP_DSHOW);

    if (!cap.isOpened())
    {
        cout << "Unable to open camera" << endl;
        return 1;
    }

    while (true)
    {
        Mat frame;
        cap >> frame;

        if (frame.empty())
            break;

        Mat hsv;
        cvtColor(frame, hsv, COLOR_BGR2HSV);

        Mat mask;
        inRange(hsv,
                Scalar(0, 115, 50),
                Scalar(9, 255, 255),
                mask);

        Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(5, 5));
        morphologyEx(mask, mask, MORPH_OPEN, kernel);
        morphologyEx(mask, mask, MORPH_CLOSE, kernel);

        vector<vector<Point>> contours;
        findContours(mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

        Mat result = frame.clone();

        for (int i = 0; i < contours.size(); i++)
        {
            double area = contourArea(contours[i]);

            if (area > 1000 && area < 10000)
            {
                Rect box = boundingRect(contours[i]);
                rectangle(result, box, Scalar(0, 255, 0), 2);

                Point center(box.x + box.width / 2, box.y + box.height / 2);
                circle(result, center, 5, Scalar(255, 0, 0), -1);

                putText(result,
                        "Object",
                        Point(box.x, box.y - 10),
                        FONT_HERSHEY_SIMPLEX,
                        0.7,
                        Scalar(0, 255, 0),
                        2);
            }
        }

        imshow("Original", frame);
        imshow("Mask", mask);
        imshow("Result", result);

        if (waitKey(1) == 27)
            break;
    }

    return 0;
}