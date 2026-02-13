#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <opencv2/opencv.hpp>


using namespace cv;
using namespace std;

class Errors {
public:
    const std::string not_found = "Error: Image not found or could not be loaded";
    const std::string failure = "Error: Image could not be saved!";
    const std::string no_filter = "Error: That filter is not available";

};


Errors errors;


cv::Mat resizeImage(string path, string save_path, int new_w, int new_h) {

    cv::Mat img, resize_img;
    int w, h;

    img = cv::imread(path);
    if (img.empty()) {
        cerr << errors.not_found << endl;
        exit(0);
    }

    w = img.size().width;
    h = img.size().height;

    cv::resize(img, resize_img, cv::Size(new_w, new_h));
    bool success = cv::imwrite(save_path, resize_img);
    if (!success) {
        std::cerr << errors.failure << std::endl;
        exit(0);
    }
    
    return resize_img;
}



cv::Mat cropImage(string path,string save_path, int left_x, int left_y, int h, int w) {

    cv::Mat img = cv::imread(path);
    if (img.empty()) {
        cerr << errors.not_found << endl;
        exit(0);
    }
    cv::Rect roiRect(left_x, left_y, w, h);
    cv::Mat croppedImage = img(roiRect);
    bool success = cv::imwrite(save_path, croppedImage);
    if (!success) {
        std::cerr << errors.failure << std::endl;
        exit(0);
    }
    return croppedImage;
}


cv::Mat applyFilter(std::string path, std::string save_path, std::string filter) {
    cv::Mat img = cv::imread(path);
    cv::Mat new_img; 

    if (img.empty()) {
        cerr << errors.not_found << endl;
        exit(0);
    }

    if (filter == "bw") {

        cv::cvtColor(img, new_img, cv::COLOR_BGR2GRAY);
        cv::threshold(new_img, new_img, 128, 255, cv::THRESH_BINARY);
    } 
    else if (filter == "grayscale") {
        cv::cvtColor(img, new_img, cv::COLOR_BGR2GRAY);
    }
    else if (filter == "inversion") {
        new_img = cv::Scalar(255, 255, 255) - img;
    }
    else {
        cout << errors.no_filter;
    }

    bool success = cv::imwrite(save_path, new_img);
    if(!success){
        std::cerr << errors.failure << std::endl;
        exit(0);
    }

}

int main(){

}