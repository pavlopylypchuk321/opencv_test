#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/dnn.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <filesystem> // Requires C++17
using namespace cv;
int main(int argc, char** argv) {
    // --- 1. Input Validation ---
    //if (argc != 2) {
    //    std::cerr << "Usage: " << argv[0] << " <image_path>" << std::endl;
    //    return 1;
    //}
    //std::string imagePath = argv[1];
    std::string imagePath = "sample3.jpeg";
    //// Check if file exists (basic check)
    //if (!std::filesystem::exists(imagePath)) {
    //     std::cerr << "Error: Image file not found at " << imagePath << std::endl;
    //     return 1;
    //}

    // --- 2. Load Image ---
    cv::Mat image = cv::imread(imagePath, cv::IMREAD_COLOR);
    if (image.empty()) {
        std::cerr << "Error: Could not load image: " << imagePath << std::endl;
        std::cerr << "Ensure the file is a valid image format supported by OpenCV." << std::endl;
        return 1;
    }
    // Create a copy for drawing output shapes
    cv::Mat outputImage = image.clone();

    // --- 3. Edge Detection with HED (Holistically-Nested Edge Detection) ---
    cv::Mat edges;
    // Expected model files (download from BSDS pre-trained HED):
    // - models/deploy.prototxt
    // - models/hed_pretrained_bsds.caffemodel
    const std::string hedProto = "models/deploy.prototxt";
    const std::string hedModel = "models/hed_pretrained_bsds.caffemodel";
    if (!std::filesystem::exists(hedProto) || !std::filesystem::exists(hedModel)) {
        std::cerr << "Error: HED model files not found. Expected:\n  "
                  << hedProto << "\n  " << hedModel << std::endl;
        std::cerr << "Please download the HED Caffe model and prototxt and place them under a 'models' directory." << std::endl;
        return 1;
    }

    cv::dnn::Net hedNet = cv::dnn::readNetFromCaffe(hedProto, hedModel);
    hedNet.setPreferableBackend(cv::dnn::DNN_BACKEND_DEFAULT);
    hedNet.setPreferableTarget(cv::dnn::DNN_TARGET_CPU);

    // HED preprocessing: mean BGR subtraction, fixed 500x500 input
    cv::Mat blob = cv::dnn::blobFromImage(
        image,
        1.0,
        cv::Size(500, 500),
        cv::Scalar(104.00698793, 116.66876762, 122.67891434),
        false,
        false
    );
    hedNet.setInput(blob);
    cv::Mat hedOut = hedNet.forward(); // 1x1xHxW (H=W=500)

    // Convert network output to probability map, resize to original size
    const int hedH = hedOut.size[2];
    const int hedW = hedOut.size[3];
    cv::Mat hedProb(hedH, hedW, CV_32F, hedOut.ptr<float>(0));
    cv::Mat hedProbResized;
    cv::resize(hedProb, hedProbResized, image.size(), 0, 0, cv::INTER_LINEAR);

    // Save visualization without warning (convert float->8U)
    cv::Mat hedVis8U;
    hedProbResized.convertTo(hedVis8U, CV_8U, 255.0); // assumes hedProb in [0,1]
    cv::imwrite("hedMap3.png", hedVis8U);

    Mat mask(image.size(), CV_8UC1, Scalar(cv::GC_BGD));

    // Background/foreground models (internally used by GrabCut)
    Mat bgdModel, fgdModel;

    // Define rectangle around the object (adjust to your image)
    Rect rect(50, 50, image.cols - 100, image.rows - 100);

    // Run GrabCut
    grabCut(image, mask, rect, bgdModel, fgdModel, 5, GC_INIT_WITH_RECT);

    // Convert mask to binary foreground mask
    Mat foregroundMask = (mask == GC_FGD) | (mask == GC_PR_FGD);

    // Extract the foreground
    Mat foreground;
    image.copyTo(foreground, foregroundMask);
    cv::imwrite("foreground3.png", foreground);
    //// Build binary edges for contours
    //cv::Mat edges, kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
    //cv::threshold(hedVis8U, edges, 50, 255, cv::THRESH_BINARY);
    //cv::morphologyEx(edges, edges, cv::MORPH_CLOSE, kernel, cv::Point(-1, -1), 1);

    //// --- 4. Find Contours ---
    //std::vector<std::vector<cv::Point>> contours;
    //// Find external contours to get outermost shapes
    //cv::findContours(edges, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    //int triangleCount = 0;
    //int rectangleCount = 0;
    //// Define a minimum area to filter out noise (adjust as needed)
    //double minArea = 100.0;

    //// Define colors for bounding boxes
    //cv::Scalar triangleColor = cv::Scalar(0, 255, 0); // Green
    //cv::Scalar rectangleColor = cv::Scalar(255, 0, 0); // Blue

    //// --- 5. Process Contours ---
    //for (const auto& contour : contours) {
    //    // Calculate contour area
    //    double area = cv::contourArea(contour);
    //    // Filter small contours likely due to noise
    //    if (area < minArea) {
    //        continue;
    //    }

    //    // Approximate the contour shape
    //    std::vector<cv::Point> approx;
    //    double peri = cv::arcLength(contour, true);
    //    // The epsilon parameter controls approximation accuracy (adjust 0.01-0.05 * peri)
    //    cv::approxPolyDP(contour, approx, 0.03 * peri, true);

    //    // Get the number of vertices
    //    size_t vertices = approx.size();
    //    // Calculate the bounding box for the approximated polygon
    //    cv::Rect bbox = cv::boundingRect(approx);

    //    // Identify shapes based on vertex count
    //    if (vertices == 3) {
    //        triangleCount++;
    //        // Draw green bounding box on the output image
    //        cv::rectangle(outputImage, bbox, triangleColor, 2); // Thickness 2
    //    } else if (vertices == 4) {
    //        rectangleCount++;
    //        // Draw blue bounding box on the output image
    //        cv::rectangle(outputImage, bbox, rectangleColor, 2); // Thickness 2
    //        // Note: This detects any 4-sided polygon (rectangles, squares, rhombi, etc.)
    //    }
    //    // Add more checks here for other shapes if needed (e.g., vertices == 5 for pentagons)
    //}

    //// --- 6. Output Results ---
    //std::cout << "Detected Shapes:" << std::endl;
    //std::cout << "- Triangles: " << triangleCount << std::endl;
    //std::cout << "- Rectangles: " << rectangleCount << std::endl;

    //// --- 7. Save Output Image ---
    //// Extract original filename to create a meaningful output name
    //std::filesystem::path inputPathObj(imagePath);
    //auto parentPath = inputPathObj.parent_path();
    //std::string outputFilename =
    //    parentPath.empty() ? "output_" + inputPathObj.filename().string() :
    //    parentPath.string() + "/" + "output_" + inputPathObj.filename().string();

    //if (!cv::imwrite(outputFilename, outputImage)) {
    //    std::cerr << "Warning: Could not save output image to " << outputFilename << std::endl;
    //    // Continue execution to still provide console output
    //} else {
    //    std::cout << "Output image with bounding boxes saved as: " << outputFilename << std::endl;
    //}
    return 0;
}